#ifndef HUD_H_INCLUDED
#define HUD_H_INCLUDED

#include <string>
#include "Bar.h"
#include "Hotbar.h"
#include "QuestTracker.h"
#include "UIElement.h"
#include "../characters/Hero.h"

// 畫面最下面的資訊列
class Hud : public UIElement
{
public:
	static constexpr double HEIGHT = 80;
	Hud(const Hero &hero);
	void set_text(const std::string &title, const std::string &info); // 右邊的兩行字
	void set_hotbar_enabled(bool enabled) { hotbar.set_enabled(enabled); }
	void draw() override;
private:
	void draw_dash(double top, double shift); // 砲台快捷欄右邊的衝刺冷卻，shift 是畫面變寬時往右移多少
	const Hero &hero;
	Bar hp_bar, energy_bar, exp_bar;
	Hotbar hotbar;
	QuestTracker quest_tracker;
	std::string title, info;
};

#endif
