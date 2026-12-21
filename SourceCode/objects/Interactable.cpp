#include "Interactable.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../shapes/Circle.h"

Interactable::Interactable(const Point &pos, double range) {
	shape = std::make_unique<Circle>(pos.x, pos.y, range);
}

bool
Interactable::is_triggered(const Hero &hero) const {
	return DataCenter::get_instance()->key_pressed[ALLEGRO_KEY_E] && is_usable() && is_near(hero);
}

void
Interactable::draw_prompt() const {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	std::string text = get_prompt();
	double half = al_get_text_width(font, text.c_str()) / 2.0 + 8, y = get_y() - 78;
	al_draw_filled_rectangle(get_x() - half, y, get_x() + half, y + 24, al_map_rgba(0, 0, 0, 200));
	al_draw_text(font, al_map_rgb(255, 235, 150), get_x(), y + 2, ALLEGRO_ALIGN_CENTRE, text.c_str());
}
