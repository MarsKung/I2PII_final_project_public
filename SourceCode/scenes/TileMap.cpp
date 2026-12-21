#include "TileMap.h"
#include <cmath>
#include <fstream>
#include <allegro5/allegro_primitives.h>
#include "../Utils.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../shapes/Rectangle.h"
#include "../systems/Shadow.h"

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
TileMap::draw() const {
	ImageCenter *IC = ImageCenter::get_instance();
	ALLEGRO_BITMAP *ground = IC->get(ground_image);
	ALLEGRO_BITMAP *wall = IC->get(wall_image);
	ALLEGRO_BITMAP *lava = IC->get("./assets/image/tile_lava.png");
	int ground_w = al_get_bitmap_width(ground), ground_h = al_get_bitmap_height(ground);
	for(int y = 0; y < get_height(); y += ground_h) {
		for(int x = 0; x < get_width(); x += ground_w) al_draw_bitmap(ground, x, y, 0);
	}
	for(int row = 0; row < get_rows(); ++row) {
		for(int col = 0; col < get_cols(); ++col) {
			int x = col * TILE_SIZE, y = row * TILE_SIZE;
			if(grid[row][col] == 'L') al_draw_bitmap(lava, x, y, 0);
			// 障礙物的影子往右下偏一點，像光從左上照過來
			if(grid[row][col] == '#') draw_shadow(x + TILE_SIZE / 2 + 5, y + TILE_SIZE - 3, TILE_SIZE + 6, 0.45f);
		}
	}
	// 影子全部畫完才畫障礙物，旁邊格子的影子才不會蓋到障礙物上
	for(int row = 0; row < get_rows(); ++row) {
		for(int col = 0; col < get_cols(); ++col) {
			if(grid[row][col] == '#') al_draw_bitmap(wall, col * TILE_SIZE, row * TILE_SIZE, 0);
		}
	}
}
