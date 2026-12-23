#include "ShopPanel.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/AudioCenter.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

namespace ShopPanelSetting {
	constexpr double width = 660;
	constexpr double top = 96, row_height = 46, gap = 8;
}

// 面板放在畫面正中間（畫面寬 960 時是 150）
double
ShopPanel::get_left() const {
	return (DataCenter::get_instance()->window_width - ShopPanelSetting::width) / 2;
}

Rectangle
ShopPanel::get_row(int i) const {
	double y = ShopPanelSetting::top + i * (ShopPanelSetting::row_height + ShopPanelSetting::gap);
	return Rectangle(get_left(), y, get_left() + ShopPanelSetting::width, y + ShopPanelSetting::row_height);
}

void
ShopPanel::update() {
	DataCenter *DC = DataCenter::get_instance();
	int count = shop.get_items().size();
	if(DC->key_pressed[ALLEGRO_KEY_E]) closed = true;
	if(!DC->mouse_pressed[1]) return;
	for(int i = 0; i < count; ++i) {
		// 買得到才有聲音
		if(get_row(i).overlap(DC->mouse) && shop.buy(i, hero)) AudioCenter::get_instance()->play_sound("pickup");
	}
	if(get_row(count).overlap(DC->mouse)) closed = true;
}

void
ShopPanel::draw() {
	DataCenter *DC = DataCenter::get_instance();
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::MEDIUM];
	ALLEGRO_COLOR white = al_map_rgb(255, 255, 255), gray = al_map_rgb(135, 135, 135);
	const std::vector<ShopItem> &items = shop.get_items();
	int count = items.size();

	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 190));
	draw_text(font, white, get_left(), 48, 0, "商店");
	draw_textf(
		font, al_map_rgb(250, 210, 80), get_left() + ShopPanelSetting::width, 48, ALLEGRO_ALIGN_RIGHT,
		"金幣 %d　藥水 %d", hero.get_gold(), hero.get_potions());

	for(int i = 0; i <= count; ++i) {
		Rectangle r = get_row(i);
		bool enabled = i == count || shop.can_buy(i, hero);
		bool hovered = enabled && r.overlap(DC->mouse);
		ALLEGRO_COLOR back = !enabled ? al_map_rgb(50, 50, 50) : hovered ? al_map_rgb(200, 100, 40) : al_map_rgb(90, 60, 50);
		ALLEGRO_COLOR color = enabled ? white : gray;
		double y = r.y1 + 7;
		al_draw_filled_rectangle(r.x1, r.y1, r.x2, r.y2, back);
		if(i == count) {
			draw_text(font, color, r.center_x(), y, ALLEGRO_ALIGN_CENTRE, "離開");
			continue;
		}
		draw_text(font, color, r.x1 + 16, y, 0, items[i].name.c_str());
		draw_text(font, color, r.x1 + 180, y, 0, items[i].description.c_str());
		if(shop.is_owned(i, hero)) draw_text(font, color, r.x2 - 16, y, ALLEGRO_ALIGN_RIGHT, "不用買");
		else draw_textf(font, color, r.x2 - 16, y, ALLEGRO_ALIGN_RIGHT, "%d 金", items[i].price);
	}
}
