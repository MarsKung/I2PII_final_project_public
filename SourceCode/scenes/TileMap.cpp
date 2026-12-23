#include "TileMap.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <allegro5/allegro_primitives.h>
#include "../Utils.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../shapes/Rectangle.h"
#include "../systems/Shadow.h"

namespace MapSnowSetting {
	constexpr int patch_rate = 8; // 大約每 8 格空地有一格有一小堆雪
}

// 每一格固定的「亂數」（0～999）：同一格每次算出來都一樣，積雪的位置才不會每個 frame 亂跳
static int cell_random(int col, int row) {
	return std::abs(col * 7919 + row * 104729 + col * row * 31) % 1000;
}

// 障礙物頂上的積雪：中間一塊扁扁的，旁邊兩個小圓，看起來鼓鼓的
static void draw_snow_cap(double x, double y, ALLEGRO_COLOR snow) {
	al_draw_filled_ellipse(x + 20, y + 4, 12, 4, snow);
	al_draw_filled_circle(x + 13, y + 5, 3.5, snow);
	al_draw_filled_circle(x + 27, y + 5, 3, snow);
}

TileMap::TileMap(const StageConfig &config) :
	ground_image(config.ground_image), wall_image(config.wall_image) {
	const char *path = config.map_path.c_str();
	std::ifstream fin(path);
	GAME_ASSERT(fin.is_open(), "cannot open map: %s.", path);

	std::string line;
	while(fin >> line) {
		GAME_ASSERT(grid.empty() || line.size() == grid[0].size(), "map rows have different length: %s.", path);
		grid.push_back(line);
	}
	GAME_ASSERT(!grid.empty(), "map is empty: %s.", path);
}

bool
TileMap::is_wall(int col, int row) const {
	if(col < 0 || col >= get_cols() || row < 0 || row >= get_rows()) return true;
	return grid[row][col] == '#';
}

bool
TileMap::is_lava(const Point &p) const {
	int col = get_col(p), row = get_row(p);
	return !is_wall(col, row) && grid[row][col] == 'L';
}

Point
TileMap::get_cell_center(int col, int row) const {
	return Point((col + 0.5) * TILE_SIZE, (row + 0.5) * TILE_SIZE);
}

std::vector<Point>
TileMap::find_all(char symbol) const {
	std::vector<Point> result;
	for(int row = 0; row < get_rows(); ++row) {
		for(int col = 0; col < get_cols(); ++col) {
			if(grid[row][col] == symbol) result.push_back(get_cell_center(col, row));
		}
	}
	return result;
}

Point
TileMap::find(char symbol) const {
	std::vector<Point> result = find_all(symbol);
	GAME_ASSERT(!result.empty(), "cannot find %c in the map.", symbol);
	return result[0];
}

// 只檢查中心點旁邊 3x3 格就夠了，因為會移動的東西半徑都比一格小
bool
TileMap::is_blocked(const Shape &s) const {
	Point center(s.center_x(), s.center_y());
	int c = get_col(center), r = get_row(center);
	for(int row = r - 1; row <= r + 1; ++row) {
		for(int col = c - 1; col <= c + 1; ++col) {
			if(!is_wall(col, row)) continue;
			int x = col * TILE_SIZE, y = row * TILE_SIZE;
			if(Rectangle(x, y, x + TILE_SIZE, y + TILE_SIZE).overlap(s)) return true;
		}
	}
	return false;
}

// 沿著直線每隔 5 px 檢查一次
bool
TileMap::can_shoot(const Point &from, const Point &to) const {
	int steps = static_cast<int>(std::ceil(Point::dist(from, to) / 5));
	for(int i = 0; i <= steps; ++i) {
		double t = steps == 0 ? 0 : static_cast<double>(i) / steps;
		Circle c(from.x + (to.x - from.x) * t, from.y + (to.y - from.y) * t, 6.0);
		if(is_blocked(c)) return false;
	}
	return true;
}

// 先把地板一塊一塊鋪滿，再畫岩漿和障礙物
void
TileMap::draw(double view_left, double view_right) const {
	ImageCenter *IC = ImageCenter::get_instance();
	ALLEGRO_BITMAP *ground = IC->get(ground_image);
	ALLEGRO_BITMAP *wall = IC->get(wall_image);
	ALLEGRO_BITMAP *lava = IC->get("./assets/image/tile_lava.png");
	// 地板從鏡頭看得到的最左邊鋪到最右邊（地圖外面也鋪）
	int ground_w = static_cast<int>(image_width(ground)), ground_h = static_cast<int>(image_height(ground));
	int first_x = std::min(0, static_cast<int>(std::floor(view_left / ground_w)) * ground_w);
	int last_x = std::max(get_width(), static_cast<int>(std::ceil(view_right)));
	for(int y = 0; y < get_height(); y += ground_h) {
		for(int x = first_x; x < last_x; x += ground_w) draw_image(ground, x, y);
	}
	for(int row = 0; row < get_rows(); ++row) {
		for(int col = 0; col < get_cols(); ++col) {
			int x = col * TILE_SIZE, y = row * TILE_SIZE;
			if(grid[row][col] == 'L') draw_image(lava, x, y);
			// 聖誕節版本：有些空地上有一小堆雪，位置和大小每一格固定
			int r = cell_random(col, row);
			if(grid[row][col] != '#' && grid[row][col] != 'L' && r % MapSnowSetting::patch_rate == 0) {
				float a = 0.45f; // 半透明，預設的混色方式要先把 RGB 乘上透明度
				al_draw_filled_ellipse(x + 10 + r % 20, y + 12 + r % 16, 8 + r % 6, 3 + r % 3, al_map_rgba_f(0.95f * a, 0.97f * a, a, a));
			}
			// 障礙物的影子往右下偏一點，像光從左上照過來
			if(grid[row][col] == '#') draw_shadow(x + TILE_SIZE / 2 + 5, y + TILE_SIZE - 3, TILE_SIZE + 6, 0.45f);
		}
	}
	// 影子全部畫完才畫障礙物，旁邊格子的影子才不會蓋到障礙物上
	for(int row = 0; row < get_rows(); ++row) {
		for(int col = 0; col < get_cols(); ++col) {
			if(grid[row][col] != '#') continue;
			draw_image(wall, col * TILE_SIZE, row * TILE_SIZE);
			// 聖誕節版本：上面那格不是障礙物才積雪，連在一起的房子只有最上面一排有雪
			if(row == 0 || grid[row - 1][col] != '#') draw_snow_cap(col * TILE_SIZE, row * TILE_SIZE, al_map_rgb(240, 245, 255));
		}
	}
	// 地圖外面：每一格都畫牆，暗一點，看起來是房間外面
	int first_col = static_cast<int>(std::floor(view_left / TILE_SIZE));
	int last_col = static_cast<int>(std::floor(view_right / TILE_SIZE));
	for(int col = first_col; col <= last_col; ++col) {
		if(col >= 0 && col < get_cols()) continue;
		for(int row = 0; row < get_rows(); ++row)
			draw_tinted_image(wall, al_map_rgb(130, 130, 130), col * TILE_SIZE, row * TILE_SIZE);
		draw_snow_cap(col * TILE_SIZE, 0, al_map_rgb(150, 155, 165)); // 最上面一排積雪，也暗一點
	}
}
