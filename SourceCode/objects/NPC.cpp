#include "NPC.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <cmath>
#include "../data/FontCenter.h"
#include "../data/ImageCenter.h"
#include "../systems/Shadow.h"

NPC::NPC(const std::string &name, const std::string &image, const Point &pos) :
	Interactable(pos, 45), name(name), image(image) {}

void
NPC::draw() {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	ALLEGRO_BITMAP *bitmap = ImageCenter::get_instance()->get("./assets/image/npc_" + image + ".png");
	double w = al_get_bitmap_width(bitmap), h = al_get_bitmap_height(bitmap);
	draw_shadow(get_x(), get_y() + 14, 34);
	al_draw_bitmap(bitmap, get_x() - w / 2, get_y() + 16 - h, 0);
	al_draw_text(font, al_map_rgb(255, 255, 255), get_x(), get_y() + 14 - h - 20, ALLEGRO_ALIGN_CENTRE, name.c_str());
}

void
NPC::draw_quest_mark() const {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::MEDIUM];
	double t = al_get_time();
	double x = get_x(), y = get_y() - 80 + 4 * std::sin(t * 4); // 上下跳
	float glow = 0.5f + 0.5f * std::sin(t * 6);                  // 一亮一暗
	float a = 0.25f + 0.25f * glow; // 半透明光圈（顏色要先乘上透明度）
	al_draw_filled_circle(x, y, 16 + 4 * glow, al_map_rgba_f(a, 0.8f * a, 0.2f * a, a));
	al_draw_filled_circle(x, y, 13, al_map_rgb(255, 205, 60));
	al_draw_circle(x, y, 13, al_map_rgb(120, 60, 10), 2);
	al_draw_text(font, al_map_rgb(90, 40, 0), x, y - 14, ALLEGRO_ALIGN_CENTRE, "!");
}
