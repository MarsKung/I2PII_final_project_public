#ifndef SHOP_H_INCLUDED
#define SHOP_H_INCLUDED

#include <string>
#include <vector>
#include "../characters/Hero.h"

struct ShopItem {
	std::string name, description;
	int price;
};

// 商店賣的東西和買東西的規則，畫面在 ShopPanel
class Shop
{
public:
	// 商品的編號，和 items 的順序一樣
	enum Item { POTION, LEATHER, IRON, FIRE_STAFF, ARROW_LV2, CANNON_LV2, POISON_LV2, ITEM_COUNT };
	Shop();
	const std::vector<ShopItem> &get_items() const { return items; }
	bool is_owned(int i, const Hero &hero) const; // 已經有了（或有更好的）就不能再買
	bool can_buy(int i, const Hero &hero) const;
	bool buy(int i, Hero &hero) const; // 有買成功才回傳 true
private:
	std::vector<ShopItem> items;
};

#endif
