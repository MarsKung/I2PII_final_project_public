#include "Pickup.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/FontCenter.h"
#include "../shapes/Circle.h"

namespace PickupSetting {
	constexpr double pick_radius = 22; // 比畫出來的大，比較好撿
}

Pickup::Pickup(PickupType type, const Point &pos, int value) : type(type), value(value) {
	shape = std::make_unique<Circle>(pos.x, pos.y, PickupSetting::pick_radius);
}

void
Pickup::apply(Hero &hero) const {
	switch(type) {
		case PickupType::EXP: hero.add_exp(value); break;
		case PickupType::GOLD: hero.add_gold(value); break;
		case PickupType::POTION: hero.add_potion(); break;
		case PickupType::CRYSTAL: hero.add_energy(value); break;
		case PickupType::PAPER: hero.slow_down(value); break; // value 是減速幾秒
	}
}

std::string
Pickup::get_message() const {
	if(type == PickupType::POTION) return "藥水 +1";
	if(type == PickupType::CRYSTAL) return "能量 +" + std::to_string(value);
	if(type == PickupType::PAPER) return "踩到考卷！減速";
	return "";
}

void
Pickup::draw() {
	double x = shape->center_x(), y = shape->center_y();
	switch(type) {
		case PickupType::EXP:
			al_draw_filled_circle(x, y, 5, al_map_rgb(120, 230, 120));
			break;
		case PickupType::GOLD:
			al_draw_filled_circle(x, y, 6, al_map_rgb(250, 200, 50));
			al_draw_circle(x, y, 6, al_map_rgb(160, 110, 20), 1);
			break;
		case PickupType::POTION:
			al_draw_filled_rectangle(x - 3, y - 10, x + 3, y - 4, al_map_rgb(220, 220, 220));
			al_draw_filled_circle(x, y + 2, 7, al_map_rgb(230, 50, 60));
			break;
		case PickupType::CRYSTAL:
			al_draw_filled_triangle(x, y - 10, x - 7, y, x + 7, y, al_map_rgb(110, 190, 255));
			al_draw_filled_triangle(x, y + 10, x - 7, y, x + 7, y, al_map_rgb(60, 130, 220));
			break;
		case PickupType::PAPER:
			// 一張白色的考卷，上面有幾行字，右上角是紅色的分數
			al_draw_filled_rectangle(x - 11, y - 13, x + 11, y + 13, al_map_rgb(240, 240, 232));
			al_draw_rectangle(x - 11, y - 13, x + 11, y + 13, al_map_rgb(150, 150, 150), 1);
			for(int i = 0; i < 4; ++i) al_draw_line(x - 8, y - 4 + i * 5, x + 8, y - 4 + i * 5, al_map_rgb(150, 150, 170), 1);
			al_draw_text(FontCenter::get_instance()->noto_sans[FontSize::SMALL], al_map_rgb(220, 40, 40), x + 10, y - 16, ALLEGRO_ALIGN_RIGHT, "59");
			break;
	}
}
