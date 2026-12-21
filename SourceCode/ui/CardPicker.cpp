#include "CardPicker.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

namespace CardSetting {
	constexpr double width = 220, height = 200, gap = 30;
	constexpr double top = 220;
	constexpr double wait_time = 0.4;
}

CardPicker::CardPicker() :
	cards(UpgradeCard::draw_three()), picked(-1), wait_timer(CardSetting::wait_time) {}

Rectangle
CardPicker::get_area(int i) const {
	double total = cards.size() * CardSetting::width + (cards.size() - 1) * CardSetting::gap;
	double left = (DataCenter::get_instance()->window_width - total) / 2 + i * (CardSetting::width + CardSetting::gap);
	return Rectangle(left, CardSetting::top, left + CardSetting::width, CardSetting::top + CardSetting::height);
}

void
CardPicker::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(wait_timer > 0) {
		wait_timer -= 1.0 / DC->FPS;
		return;
	}
	if(!DC->mouse_pressed[1]) return;
	for(size_t i = 0; i < cards.size(); ++i) {
		if(get_area(i).overlap(DC->mouse)) picked = i;
	}
	if(picked != -1) DC->mouse_state[1] = false; // 不然選完會馬上射出一發
}

const UpgradeCard*
CardPicker::get_picked() const {
	return picked == -1 ? nullptr : cards[picked].get();
}

void
CardPicker::draw() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);

	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 170));
	al_draw_text(FC->noto_sans[FontSize::LARGE], white, DC->window_width / 2.0, 110, ALLEGRO_ALIGN_CENTRE, "升級！選一張卡片");
	for(size_t i = 0; i < cards.size(); ++i) {
		Rectangle r = get_area(i);
		bool hovered = r.overlap(DC->mouse);
		al_draw_filled_rectangle(r.x1, r.y1, r.x2, r.y2, hovered ? al_map_rgb(200, 100, 40) : al_map_rgb(70, 50, 45));
		al_draw_rectangle(r.x1, r.y1, r.x2, r.y2, al_map_rgb(255, 190, 110), 2);
		al_draw_text(FC->noto_sans[FontSize::MEDIUM], white, r.center_x(), r.y1 + 50, ALLEGRO_ALIGN_CENTRE, cards[i]->get_name().c_str());
		al_draw_text(FC->noto_sans[FontSize::SMALL], white, r.center_x(), r.y1 + 115, ALLEGRO_ALIGN_CENTRE, cards[i]->get_description().c_str());
	}
}
