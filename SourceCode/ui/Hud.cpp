#include "Hud.h"
#include <cmath>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

namespace HudSetting {
	constexpr double hotbar_x = 372; // 畫面寬 960 時快捷列的左邊
	constexpr double dash_x = 650;   // 畫面寬 960 時衝刺格的左邊
}

Hud::Hud(const Hero &hero) :
	hero(hero),
	hp_bar("HP", 12, 567, 220, 20, al_map_rgb(200, 55, 55)),
	energy_bar("能量", 12, 590, 220, 20, al_map_rgb(50, 110, 200)),
	exp_bar("經驗", 12, 613, 220, 20, al_map_rgb(60, 140, 70)),
	hotbar(HudSetting::hotbar_x, 570, hero),
	quest_tracker(hero) {}

void
Hud::set_text(const std::string &title, const std::string &info) {
	this->title = title;
	this->info = info;
}

void
Hud::draw() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *medium = FC->noto_sans[FontSize::MEDIUM], *small = FC->noto_sans[FontSize::SMALL];
	ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
	double top = DC->window_height - HEIGHT, right = DC->window_width - 16;

	al_draw_filled_rectangle(0, top, DC->window_width, DC->window_height, al_map_rgb(22, 24, 22));
	// 聖誕節版本：資訊列的上緣積了一層雪，用兩個 sin 加起來做出高高低低的樣子
	for(double x = 0; x < DC->window_width; x += 4) {
		double h = 4 + 2 * std::sin(x * 0.05) + 1.5 * std::sin(x * 0.17 + 1);
		al_draw_filled_rectangle(x, top - h, x + 4, top + 3, al_map_rgb(235, 240, 250));
	}
	hp_bar.set_value(hero.get_hp(), hero.get_max_hp());
	energy_bar.set_value(hero.get_energy(), hero.get_max_energy());
	exp_bar.set_value(hero.get_exp(), hero.get_exp_needed());
	hp_bar.draw();
	energy_bar.draw();
	exp_bar.draw();

	draw_textf(medium, white, 246, top + 2, 0, "Lv %d", hero.get_level());
	draw_textf(small, al_map_rgb(250, 210, 80), 246, top + 33, 0, "金幣 %d", hero.get_gold());
	draw_textf(small, al_map_rgb(255, 140, 140), 246, top + 54, 0, "藥水 %d（Q）", hero.get_potions());
	// 左邊的血條和右邊的文字貼著畫面兩邊；中間的快捷列和衝刺格，畫面變寬時往右移，維持在中間
	double shift = (DC->window_width - DataCenter::min_window_width) / 2.0;
	hotbar.set_x(HudSetting::hotbar_x + shift);
	hotbar.draw();
	draw_dash(top, shift);
	draw_text(medium, white, right, top + 6, ALLEGRO_ALIGN_RIGHT, title.c_str());
	draw_text(medium, white, right, top + 40, ALLEGRO_ALIGN_RIGHT, info.c_str());
	quest_tracker.draw();
}

// 衝刺的格子：可以用的時候和砲台一樣是棕色；冷卻中變灰色，
// 從下面慢慢填滿金色，滿了就可以再衝刺，中間寫還剩幾秒
void
Hud::draw_dash(double top, double shift) {
	ALLEGRO_FONT *small = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	double left = HudSetting::dash_x + shift, y = top + 10, w = 84, h = 60;
	double cooldown = hero.get_dash_cooldown();
	bool ready = cooldown <= 0;

	al_draw_filled_rectangle(left, y, left + w, y + h, ready ? al_map_rgb(120, 75, 45) : al_map_rgb(60, 60, 60));
	if(!ready) {
		double rate = 1 - cooldown / Hero::get_dash_cooldown_time(); // 冷卻了多少
		al_draw_filled_rectangle(left, y + h * (1 - rate), left + w, y + h, al_map_rgba(110, 90, 30, 200));
	}
	al_draw_rectangle(left, y, left + w, y + h, ready ? al_map_rgb(200, 200, 200) : al_map_rgb(140, 140, 140), 1);
	draw_text(small, ready ? al_map_rgb(255, 255, 255) : al_map_rgb(170, 170, 170), left + w / 2, y + 8,
		ALLEGRO_ALIGN_CENTRE, "右鍵 衝刺");
	if(ready) draw_text(small, al_map_rgb(140, 230, 140), left + w / 2, y + 32, ALLEGRO_ALIGN_CENTRE, "可以用");
	else draw_textf(small, al_map_rgb(255, 220, 120), left + w / 2, y + 32, ALLEGRO_ALIGN_CENTRE, "冷卻 %.1f 秒", cooldown);
}
