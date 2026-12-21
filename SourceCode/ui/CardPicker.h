#ifndef CARDPICKER_H_INCLUDED
#define CARDPICKER_H_INCLUDED

#include <memory>
#include <vector>
#include "UIElement.h"
#include "../shapes/Rectangle.h"
#include "../systems/UpgradeCard.h"

// 升級時跳出來的三張卡片
class CardPicker : public UIElement
{
public:
	CardPicker();
	void update() override;
	void draw() override;
	const UpgradeCard *get_picked() const; // 還沒選的時候是 nullptr
private:
	Rectangle get_area(int i) const; // 第 i 張卡片的位置
private:
	std::vector<std::unique_ptr<UpgradeCard>> cards;
	int picked;        // 選了第幾張，-1 表示還沒選
	double wait_timer; // 剛跳出來時先不能點，避免打怪打到一半誤選
};

#endif
