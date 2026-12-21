#include "Mimic.h"
#include "../data/DataCenter.h"
#include "../objects/Chest.h"

namespace MimicSetting {
	// 血量、半徑、速度、碰撞傷害、經驗、金幣
	constexpr EnemyStats stats = {60, 14, 165, 0, 0, 30};
	constexpr double found_distance = 170;
	constexpr double escape_time = 10;
}

Mimic::Mimic(const Point &pos) :
	Enemy("寶箱怪", "mimic", pos, MimicSetting::stats), found(false), time_left(MimicSetting::escape_time) {}

void
Mimic::update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	update_timers();
	if(!found) {
		found = Point::dist(get_position(), hero.get_position()) < MimicSetting::found_distance;
		return;
	}
	time_left -= 1.0 / DataCenter::get_instance()->FPS;
	flee(hero, map);
}

// 從遠處打中牠也算發現
void
Mimic::take_damage(int damage) {
	found = true;
	Enemy::take_damage(damage);
}

void
Mimic::draw() {
	if(found) Enemy::draw();
	else Chest::draw_chest(shape->center_x(), shape->center_y(), false); // 還沒被發現時畫成寶箱
}

