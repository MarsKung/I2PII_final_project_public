#ifndef EQUIPMENT_H_INCLUDED
#define EQUIPMENT_H_INCLUDED

enum class Armor { NONE, LEATHER, IRON };
enum class Weapon { WOOD_STAFF, FIRE_STAFF };

// 主角身上的裝備
class Equipment
{
public:
	Equipment() : armor(Armor::NONE), weapon(Weapon::WOOD_STAFF) {}
	double get_damage_reduction() const; // 受到的傷害減少多少，0.1 就是 10%
	double get_attack_bonus() const;     // 普通攻擊增加多少
public:
	Armor armor;
	Weapon weapon;
};

#endif
