#ifndef SHOPPANEL_H_INCLUDED
#define SHOPPANEL_H_INCLUDED

#include "UIElement.h"
#include "../characters/Hero.h"
#include "../shapes/Rectangle.h"
#include "../systems/Shop.h"

// 商店的畫面，點一下就買，買不起的會變灰
class ShopPanel : public UIElement
{
public:
	ShopPanel(Hero &hero) : hero(hero), closed(false) {}
	void update() override;
	void draw() override;
	bool is_closed() const { return closed; }
private:
	Rectangle get_row(int i) const; // 第 i 個商品的位置，最後一個是離開
	double get_left() const;        // 面板的左邊
private:
	Hero &hero;
	Shop shop;
	bool closed;
};

#endif
