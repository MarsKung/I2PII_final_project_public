#include "Slime.h"

namespace SlimeSetting {
	// 血量、半徑、速度、碰撞傷害、經驗、金幣
	constexpr EnemyStats big_stats = {80, 17, 70, 14, 5, 3};
	constexpr EnemyStats small_stats = {25, 11, 95, 8, 1, 1};
	constexpr double split_distance = 14; // 分裂後往左右各移動多少
}

Slime::Slime(const Point &pos, bool small) :
	Enemy(small ? "小史萊姆" : "熔岩史萊姆", "slime", pos, small ? SlimeSetting::small_stats : SlimeSetting::big_stats), small(small) {
	if(small) sprite_scale = 0.6; // 小史萊姆用同一張圖縮小
}

void
Slime::update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	update_timers();
	chase(hero, map);
}

std::vector<std::unique_ptr<Enemy>>
Slime::split(const TileMap &map) const {
	std::vector<std::unique_ptr<Enemy>> children;
	if(small) return children;
	for(int side : {-1, 1}) {
		auto child = std::make_unique<Slime>(get_position(), true);
		child->move(side * SlimeSetting::split_distance, 0, map); // 用 move 才不會分裂到牆壁裡面
		children.push_back(std::move(child));
	}
	return children;
}
