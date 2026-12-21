#include "Pickup.h"
#include <allegro5/allegro_primitives.h>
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
	}
}

std::string
Pickup::get_message() const {
	if(type == PickupType::POTION) return "藥水 +1";
	if(type == PickupType::CRYSTAL) return "能量 +" + std::to_string(value);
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
	}
}
