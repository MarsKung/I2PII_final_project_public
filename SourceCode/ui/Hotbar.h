#ifndef HOTBAR_H_INCLUDED
#define HOTBAR_H_INCLUDED

#include "UIElement.h"
#include "../characters/Hero.h"

// 畫面下方的砲台快捷欄，現在不能放的會變灰
class Hotbar : public UIElement
{
public:
	Hotbar(double x, double y, const Hero &hero) : x(x), y(y), hero(hero), enabled(true) {}
	void set_enabled(bool enabled) { this->enabled = enabled; }
	void draw() override;
private:
	double x, y; // 左上角
	const Hero &hero;
	bool enabled; // 在村莊或場上已經有三座時是 false
};

#endif
