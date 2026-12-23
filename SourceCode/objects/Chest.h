#ifndef CHEST_H_INCLUDED
#define CHEST_H_INCLUDED

#include "Interactable.h"

// 寶箱，打開可以拿到金幣
class Chest : public Interactable
{
public:
	Chest(const Point &pos);
	void draw() override { draw_chest(get_x(), get_y(), opened); }
	bool is_usable() const override { return !opened; }
	std::string get_prompt() const override { return "按 E 打開聖誕襪"; }
	int open(Hero &hero); // 回傳拿到多少金幣
	static void draw_chest(double x, double y, bool opened); // 寶箱怪也用這個畫，才會長得一樣
private:
	bool opened;
};

#endif
