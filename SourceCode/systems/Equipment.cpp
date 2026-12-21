#include "Equipment.h"

double
Equipment::get_damage_reduction() const {
	switch(armor) {
		case Armor::NONE: return 0;
		case Armor::LEATHER: return 0.1;
		case Armor::IRON: return 0.2;
	}
	return 0;
}

double
Equipment::get_attack_bonus() const {
	return weapon == Weapon::FIRE_STAFF ? 0.3 : 0;
}
