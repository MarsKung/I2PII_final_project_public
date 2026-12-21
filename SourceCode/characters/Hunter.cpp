#include "Hunter.h"
#include "../data/DataCenter.h"

namespace HunterSetting {
	// 血量、半徑、速度、碰撞傷害、經驗、金幣
	constexpr EnemyStats stats = {50, 14, 90, 8, 4, 3};
	constexpr double shoot_interval = 2;
	constexpr int arrow_damage = 8;
	constexpr double far_distance = 280;  // 比這個遠就靠近
	constexpr double near_distance = 160; // 比這個近就後退
}

Hunter::Hunter(const Point &pos) :
	Enemy("骨甲獵人", "hunter", pos, HunterSetting::stats), shoot_timer(HunterSetting::shoot_interval) {}

void
Hunter::update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	update_timers();
	shoot_timer -= 1.0 / DataCenter::get_instance()->FPS;

	Point me = get_position(), target = hero.get_position();
	double d = Point::dist(me, target);
	bool can_hit = d <= HunterSetting::far_distance && map.can_shoot(me, target);
	if(!can_hit) {
		chase(hero, map); // 太遠或被擋住，先走到射得到的地方
		return;
	}
	if(d < HunterSetting::near_distance) flee(hero, map);
	if(shoot_timer <= 0 && d > 0) {
		face(target.x - me.x, target.y - me.y);
		projectiles.push_back(std::make_unique<Projectile>(
			ProjectileType::ENEMY_ARROW, me, (target.x - me.x) / d, (target.y - me.y) / d, HunterSetting::arrow_damage));
		shoot_timer = HunterSetting::shoot_interval;
	}
}

