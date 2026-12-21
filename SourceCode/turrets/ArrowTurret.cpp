#include "ArrowTurret.h"

namespace ArrowTurretSetting {
	constexpr double range = 260;
	constexpr double duration = 15;
	constexpr double interval = 0.5;
	constexpr int damage = 8;
}

ArrowTurret::ArrowTurret(const Point &pos, int level) :
	Turret(TurretType::ARROW, pos, level, ArrowTurretSetting::range, ArrowTurretSetting::duration) {}

void
ArrowTurret::attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
	std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) {
	if(cooldown > 0) return;
	if(shoot_nearest(ProjectileType::ARROW, get_damage(ArrowTurretSetting::damage), enemies, projectiles, map))
		cooldown = ArrowTurretSetting::interval;
}
