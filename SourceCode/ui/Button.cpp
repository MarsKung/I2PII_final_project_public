#include "Button.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/AudioCenter.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

namespace ButtonSetting {
	constexpr double height = 50;
	constexpr double hover_grow = 6; // 滑鼠移上去時每邊變大多少
}

Button::Button(const std::string &text, double x, double y, double width) :
	text(text),
	area(x - width / 2, y - ButtonSetting::height / 2, x + width / 2, y + ButtonSetting::height / 2),
	clicked(false), was_hovered(false) {}

bool
Button::is_hovered() const {
	return area.overlap(DataCenter::get_instance()->mouse);
}

void
Button::update() {
	bool hovered = is_hovered();
	if(hovered && !was_hovered) AudioCenter::get_instance()->play_sound("hover");
	was_hovered = hovered;
	clicked = is_hovered() && DataCenter::get_instance()->mouse_pressed[1];
}

void
Button::draw() {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::MEDIUM];
	bool hovered = is_hovered();
	double grow = hovered ? ButtonSetting::hover_grow : 0;
	ALLEGRO_COLOR color = hovered ? al_map_rgb(200, 100, 40) : al_map_rgb(90, 60, 50);

	al_draw_filled_rectangle(area.x1 - grow, area.y1 - grow, area.x2 + grow, area.y2 + grow, color);
	al_draw_text(
		font, al_map_rgb(255, 255, 255),
		area.center_x(), area.center_y() - al_get_font_line_height(font) / 2.0,
		ALLEGRO_ALIGN_CENTRE, text.c_str());
}
