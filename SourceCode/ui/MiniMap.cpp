#include "MiniMap.h"
#include <allegro5/allegro_primitives.h>
#include "Hud.h"
#include "../data/DataCenter.h"

namespace MiniMapSetting {
	constexpr int cell = 3;      // 地圖上的一格在小地圖上是幾 px
	constexpr double margin = 10; // 離畫面右邊和資訊列多遠
	constexpr float covered_alpha = 0.2f; // 擋住主角時變多透明
	constexpr float fade_speed = 0.15f;   // 每個 frame 往目標透明度靠近多少
}

MiniMap::MiniMap(const TileMap &map, const Hero &hero, const std::vector<std::unique_ptr<Enemy>> &enemies,
	const std::vector<std::unique_ptr<Chest>> &chests, const Portal &portal, const Camera &camera) :
	map(map), hero(hero), enemies(enemies), chests(chests), portal(portal), camera(camera), background(nullptr),
	left(0), top(0), alpha(1) {}

MiniMap::~MiniMap() {
	// 關遊戲時 Allegro 可能已經先清掉了，不能再清一次
	if(background && al_is_system_installed()) al_destroy_bitmap(background);
}

double
MiniMap::to_x(double world_x) const {
	return left + world_x / TileMap::TILE_SIZE * MiniMapSetting::cell;
}

double
MiniMap::to_y(double world_y) const {
	return top + world_y / TileMap::TILE_SIZE * MiniMapSetting::cell;
}

void
MiniMap::draw_background() {
	const int c = MiniMapSetting::cell;
	background = al_create_bitmap(map.get_cols() * c, map.get_rows() * c);
	ALLEGRO_BITMAP *old_target = al_get_target_bitmap();
	al_set_target_bitmap(background);
	al_clear_to_color(al_map_rgba(0, 0, 0, 0));
	for(int row = 0; row < map.get_rows(); ++row) {
		for(int col = 0; col < map.get_cols(); ++col) {
			ALLEGRO_COLOR color = al_map_rgb(55, 55, 50); // 空地
			if(map.is_wall(col, row)) color = al_map_rgb(140, 150, 130);
			else if(map.is_lava(map.get_cell_center(col, row))) color = al_map_rgb(230, 100, 30);
			al_draw_filled_rectangle(col * c, row * c, (col + 1) * c, (row + 1) * c, color);
		}
	}
	al_set_target_bitmap(old_target);
}

// 主角的圖大約是左右 20 px、往上 50 px，和小地圖的範圍（多算一點邊）重疊就算擋住
bool
MiniMap::is_covering_hero() const {
	Point me = hero.get_position();
	double x = me.x - camera.get_x(), y = me.y - camera.get_y(); // 主角在螢幕上的位置
	double right = to_x(map.get_width()) + 6, bottom = to_y(map.get_height()) + 6;
	return x + 20 > left - 6 && x - 20 < right && y + 16 > top - 6 && y - 50 < bottom;
}

// 預設的混色方式要先把 RGB 乘上透明度，所以四個數字都乘
ALLEGRO_COLOR
MiniMap::fade(ALLEGRO_COLOR c) const {
	return al_map_rgba_f(c.r * alpha, c.g * alpha, c.b * alpha, c.a * alpha);
}

void
MiniMap::draw() {
	if(!background) draw_background();
	// 貼在畫面右下角。畫面寬度會跟著視窗變，所以每次都重算
	DataCenter *DC = DataCenter::get_instance();
	left = DC->window_width - map.get_cols() * MiniMapSetting::cell - MiniMapSetting::margin;
	top = DC->window_height - Hud::HEIGHT - map.get_rows() * MiniMapSetting::cell - MiniMapSetting::margin;
	float target = is_covering_hero() ? MiniMapSetting::covered_alpha : 1.0f;
	alpha += (target - alpha) * MiniMapSetting::fade_speed;
	double right = to_x(map.get_width()), bottom = to_y(map.get_height());

	// 底下墊一層黑色的框，再把地圖畫成半透明，才不會完全擋住後面的遊戲畫面
	al_draw_filled_rectangle(left - 3, top - 3, right + 3, bottom + 3, fade(al_map_rgba(0, 0, 0, 170)));
	al_draw_tinted_bitmap(background, fade(al_map_rgba_f(0.85f, 0.85f, 0.85f, 0.85f)), left, top, 0);
	al_draw_rectangle(left - 3, top - 3, right + 3, bottom + 3, fade(al_map_rgb(200, 170, 120)), 1);

	// 鏡頭現在看到的範圍
	al_draw_rectangle(to_x(camera.get_x()), to_y(camera.get_y()),
		to_x(camera.get_x() + camera.get_view_width()), to_y(camera.get_y() + camera.get_view_height()),
		fade(al_map_rgba(200, 200, 200, 200)), 1);

	for(auto &chest : chests) {
		if(!chest->is_usable()) continue; // 開過的不顯示
		Point p = chest->get_position();
		al_draw_filled_rectangle(to_x(p.x) - 2, to_y(p.y) - 2, to_x(p.x) + 2, to_y(p.y) + 2, fade(al_map_rgb(250, 210, 60)));
	}

	// 傳送門：關著的時候暗紫色，打開之後變亮而且會閃
	Point door = portal.get_position();
	bool blink = static_cast<int>(al_get_time() * 4) % 2 == 0;
	ALLEGRO_COLOR door_color = !portal.is_open() ? al_map_rgb(110, 80, 140)
		: blink ? al_map_rgb(230, 170, 255) : al_map_rgb(160, 100, 220);
	al_draw_filled_circle(to_x(door.x), to_y(door.y), portal.is_open() ? 4 : 3, fade(door_color));

	// 敵人：還沒被發現的寶箱怪看起來就是寶箱，不畫出來，免得洩漏位置
	for(auto &enemy : enemies) {
		if(enemy->is_dead() || enemy->is_hidden()) continue;
		Point p = enemy->get_position();
		al_draw_filled_circle(to_x(p.x), to_y(p.y), 1.6, fade(al_map_rgb(255, 60, 50)));
	}

	// 主角最後畫，才不會被蓋住
	Point me = hero.get_position();
	al_draw_filled_circle(to_x(me.x), to_y(me.y), 3, fade(al_map_rgb(0, 0, 0)));
	al_draw_filled_circle(to_x(me.x), to_y(me.y), 2.2, fade(blink ? al_map_rgb(120, 240, 255) : al_map_rgb(255, 255, 255)));
}
