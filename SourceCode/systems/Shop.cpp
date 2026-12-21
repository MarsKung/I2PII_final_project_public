#include "Shop.h"

namespace ShopSetting {
	constexpr int potion_price = 20;
	constexpr int leather_price = 80;
	constexpr int iron_price = 200;
	constexpr int fire_staff_price = 150;
	constexpr int turret_price = 100;
}

// 順序要和 Shop::Item 一樣
Shop::Shop() {
	items.push_back({"小紅藥水", "按 Q 使用，回復 40 生命", ShopSetting::potion_price});
	items.push_back({"皮甲", "受到的傷害減少 10%", ShopSetting::leather_price});
	items.push_back({"鐵甲", "取代皮甲，受到的傷害減少 20%", ShopSetting::iron_price});
	items.push_back({"火晶杖", "普通攻擊傷害增加 30%", ShopSetting::fire_staff_price});
	items.push_back({"弓箭塔 Lv2", "傷害、範圍、時間都提高", ShopSetting::turret_price});
	items.push_back({"火砲塔 Lv2", "傷害、範圍、時間都提高", ShopSetting::turret_price});
	items.push_back({"毒霧塔 Lv2", "傷害、範圍、時間都提高", ShopSetting::turret_price});
}

bool
Shop::is_owned(int i, const Hero &hero) const {
	switch(i) {
		case LEATHER: return hero.equipment.armor != Armor::NONE;
		case IRON: return hero.equipment.armor == Armor::IRON;
		case FIRE_STAFF: return hero.equipment.weapon == Weapon::FIRE_STAFF;
		case ARROW_LV2: return hero.get_turret_level(TurretType::ARROW) >= 2;
		case CANNON_LV2: return hero.get_turret_level(TurretType::CANNON) >= 2;
		case POISON_LV2: return hero.get_turret_level(TurretType::POISON) >= 2;
	}
	return false; // 藥水可以一直買
}

bool
Shop::can_buy(int i, const Hero &hero) const {
	return !is_owned(i, hero) && hero.get_gold() >= items[i].price;
}

bool
Shop::buy(int i, Hero &hero) const {
	if(!can_buy(i, hero)) return false;
	hero.use_gold(items[i].price);
	switch(i) {
		case POTION: hero.add_potion(); break;
		case LEATHER: hero.equipment.armor = Armor::LEATHER; break;
		case IRON: hero.equipment.armor = Armor::IRON; break;
		case FIRE_STAFF: hero.equipment.weapon = Weapon::FIRE_STAFF; break;
		case ARROW_LV2: hero.upgrade_turret(TurretType::ARROW); break;
		case CANNON_LV2: hero.upgrade_turret(TurretType::CANNON); break;
		case POISON_LV2: hero.upgrade_turret(TurretType::POISON); break;
	}
	return true;
}
