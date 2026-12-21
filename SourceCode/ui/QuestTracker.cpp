#include "QuestTracker.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

namespace QuestTrackerSetting {
	constexpr double width = 220, top = 48, line_height = 24;
}

// 只顯示接了但還沒領獎勵的任務
void
QuestTracker::draw() {
	double y = QuestTrackerSetting::top;
	if(hero.wolf_quest.is_started() && !hero.wolf_quest.is_rewarded()) {
		draw_quest(hero.wolf_quest, y);
		y += QuestTrackerSetting::line_height;
	}
	if(hero.mimic_quest.is_started() && !hero.mimic_quest.is_rewarded()) {
		draw_quest(hero.mimic_quest, y);
	}
}

void
QuestTracker::draw_quest(const Quest &quest, double y) {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	double right = DataCenter::get_instance()->window_width - 12;
	double left = right - QuestTrackerSetting::width;
	al_draw_filled_rectangle(left, y, right, y + QuestTrackerSetting::line_height - 2, al_map_rgba(0, 0, 0, 160));

	// 完成之後還是顯示數量，只是變成綠色（獎勵要等回村莊找村長才拿得到）
	ALLEGRO_COLOR color = quest.is_done() ? al_map_rgb(140, 230, 140) : al_map_rgb(240, 240, 240);
	al_draw_textf(font, color, left + 8, y + 2, 0,
		"任務 %s %d / %d", quest.get_enemy_name().c_str(), quest.get_progress(), quest.get_goal());
}
