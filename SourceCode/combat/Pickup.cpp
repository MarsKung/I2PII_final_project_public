#include "Pickup.h"
#include "../data/ImageCenter.h"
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
		case PickupType::EXP: draw_centered("./assets/image/pickup_exp.png", x, y); break;
		case PickupType::GOLD: draw_centered("./assets/image/pickup_gold.png", x, y); break;
		case PickupType::POTION: draw_centered("./assets/image/pickup_potion.png", x, y); break;
		case PickupType::CRYSTAL: draw_centered("./assets/image/pickup_crystal.png", x, y); break;
		case PickupType::PAPER: draw_centered("./assets/image/exam_paper.png", x, y); break;
	}
}

// 掉落物的圖都是 Gemini 畫的，圖的中心放在 (x, y)
void
Pickup::draw_centered(const char *path, double x, double y) {
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(path);
	draw_image(image, x - image_width(image) / 2, y - image_height(image) / 2);
}
