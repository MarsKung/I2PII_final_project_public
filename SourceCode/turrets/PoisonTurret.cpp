#include "PoisonTurret.h"
#include <allegro5/allegro_primitives.h>

namespace PoisonTurretSetting {
	constexpr double range = 120;
	constexpr double duration = 12;
	constexpr double interval = 1;
	constexpr int damage = 6;
}

PoisonTurret::PoisonTurret(const Point &pos, int level) :
	Turret(TurretType::POISON, pos, level, PoisonTurretSetting::range, PoisonTurretSetting::duration) {}

// 毒霧不會被障礙物擋住，所以用不到 projectiles 和 map
void
PoisonTurret::attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
	std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) {
	bool do_damage = cooldown <= 0;
	for(auto &enemy : enemies) {
		if(enemy->is_dead() || !shape->overlap(*enemy->shape)) continue;
		enemy->slow_down();
		if(do_damage) enemy->take_damage(get_damage(PoisonTurretSetting::damage));
	}
	if(do_damage) cooldown = PoisonTurretSetting::interval;
}

void
PoisonTurret::draw() {
	al_draw_filled_circle(shape->center_x(), shape->center_y(), range, al_map_rgba(25, 60, 20, 70));
	Turret::draw();
}
