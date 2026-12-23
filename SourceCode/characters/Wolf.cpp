#include "Wolf.h"

namespace WolfSetting {
	// 血量、半徑、速度、碰撞傷害、經驗、金幣
	constexpr EnemyStats stats = {30, 13, 130, 10, 2, 1};
}

Wolf::Wolf(const Point &pos) : Enemy("作弊怪", "wolf", pos, WolfSetting::stats) {}

void
Wolf::update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	update_timers();
	chase(hero, map);
}

