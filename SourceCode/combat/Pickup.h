#ifndef PICKUP_H_INCLUDED
#define PICKUP_H_INCLUDED

#include <string>
#include "../Object.h"
#include "../characters/Hero.h"

// PAPER 是期末週特別版的考卷，踩到會減速，不是好東西
enum class PickupType { EXP, GOLD, POTION, CRYSTAL, PAPER };

// 掉在地上的東西，主角碰到就撿起來
class Pickup : public Object
{
public:
	Pickup(PickupType type, const Point &pos, int value);
	void draw() override;
	void apply(Hero &hero) const; // 撿到之後的效果
	std::string get_message() const; // 撿到時要跳的字，空的表示不用跳
	bool is_paper() const { return type == PickupType::PAPER; }
private:
	void draw_centered(const char *path, double x, double y); // 把圖畫在 (x, y) 正中間
	PickupType type;
	int value; // 經驗值、金幣數量或回復的能量，藥水用不到
};

#endif
