#include "Chest.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/ImageCenter.h"
#include "../systems/Shadow.h"

namespace ChestSetting {
	constexpr int gold = 20;
}

Chest::Chest(const Point &pos) : Interactable(pos, 34), opened(false) {}

int
Chest::open(Hero &hero) {
	opened = true;
	hero.add_gold(ChestSetting::gold);
	return ChestSetting::gold;
}

void
Chest::draw_chest(double x, double y, bool opened) {
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(opened ? "./assets/image/chest_open.png" : "./assets/image/chest_closed.png");
	double w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
	draw_shadow(x, y + 12, w + 4);
	al_draw_bitmap(image, x - w / 2, y + 14 - h, 0);
}
