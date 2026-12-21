#include "Bar.h"
#include <algorithm>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/FontCenter.h"

Bar::Bar(const std::string &label, double x, double y, double width, double height, ALLEGRO_COLOR color) :
	label(label), x(x), y(y), width(width), height(height), color(color), value(0), max_value(1) {}

void
Bar::set_value(int value, int max_value) {
	this->value = value;
	this->max_value = max_value;
}

void
Bar::draw() {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	double filled = width * std::min(value, max_value) / max_value;
	al_draw_filled_rectangle(x, y, x + width, y + height, al_map_rgb(45, 40, 40));
	al_draw_filled_rectangle(x, y, x + filled, y + height, color);
	al_draw_rectangle(x, y, x + width, y + height, al_map_rgb(200, 200, 200), 1);
	al_draw_textf(
		font, al_map_rgb(255, 255, 255),
		x + width / 2, y + (height - al_get_font_line_height(font)) / 2,
		ALLEGRO_ALIGN_CENTRE, "%s %d / %d", label.c_str(), value, max_value);
}
