#include "Portal.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/ImageCenter.h"

Portal::Portal(const Point &pos) : Interactable(pos, 50), opened(false) {}

void
Portal::draw() {
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get("./assets/image/portal.png");
	double w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
	// 關閉的時候畫暗一點
	ALLEGRO_COLOR tint = opened ? al_map_rgb(255, 255, 255) : al_map_rgb(90, 90, 90);
	al_draw_tinted_bitmap(image, tint, get_x() - w / 2, get_y() + 20 - h, 0);
}
