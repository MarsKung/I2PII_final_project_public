#include "ChristmasWreaths.h"
#include <cmath>
#include <allegro5/allegro.h>
#include "../data/ImageCenter.h"

namespace WreathSetting {
	constexpr double spacing = 160; // 兩個花圈之間多遠（4 格）
	constexpr double margin = 60;   // 離角落至少多遠，才不會掛在轉角上
	constexpr double swing = 0.06;  // 左右擺動的角度（弧度）
}

void
ChristmasWreaths::draw(const TileMap &map) const {
	double width = map.get_width(), height = map.get_height();
	double half = TileMap::TILE_SIZE / 2.0; // 掛在外圈那排牆的正中間
	double time = al_get_time();
	draw_row(0, width, half, true, time);          // 上面
	draw_row(0, width, height - half, true, time); // 下面
	draw_row(0, height, half, false, time);        // 左邊
	draw_row(0, height, width - half, false, time); // 右邊
}

// 一排從 from 到 to，盡量放滿，而且左右（上下）對稱。
// horizontal 是 true 的話是橫的一排，fixed 是這排的 y；否則是直的一排，fixed 是這排的 x
void
ChristmasWreaths::draw_row(double from, double to, double fixed, bool horizontal, double time) const {
	using namespace WreathSetting;
	ALLEGRO_BITMAP *wreath = ImageCenter::get_instance()->get("./assets/image/wreath.png");
	int count = static_cast<int>((to - from - margin * 2) / spacing) + 1;
	double center = (from + to) / 2;
	for(int i = 0; i < count; ++i) {
		double along = center + (i - (count - 1) / 2.0) * spacing;
		double x = horizontal ? along : fixed, y = horizontal ? fixed : along;
		double angle = swing * std::sin(time * 1.5 + along * 0.03); // 每個擺的節奏不一樣
		draw_rotated_image(wreath, al_map_rgb(255, 255, 255), x, y, 1, 1, angle);
	}
}
