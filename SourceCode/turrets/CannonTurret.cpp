#include "CannonTurret.h"

namespace CannonTurretSetting {
	constexpr double range = 240;
	constexpr double duration = 15;
	constexpr double interval = 1.5;
	constexpr int damage = 20;
}

CannonTurret::CannonTurret(const Point &pos, int level) :
	Turret(TurretType::CANNON, pos, level, CannonTurretSetting::range, CannonTurretSetting::duration) {}

void
CannonTurret::attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
	std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) {
	if(cooldown > 0) return;
	if(shoot_nearest(ProjectileType::SHELL, get_damage(CannonTurretSetting::damage), enemies, projectiles, map))
		cooldown = CannonTurretSetting::interval;
}
