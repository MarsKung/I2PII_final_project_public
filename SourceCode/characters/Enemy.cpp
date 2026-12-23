#include "Enemy.h"
#include <algorithm>
#include <cmath>
#include "Hunter.h"
#include "Mimic.h"
#include "Slime.h"
#include "Wolf.h"
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../shapes/Circle.h"
#include "../systems/Pathfinder.h"

namespace EnemySetting {
	constexpr double path_interval = 0.5; // 每隔幾秒重新找一次路
	constexpr double reach_distance = 3;  // 離格子中心多近算走到
	constexpr double flee_interval = 0.25;
	constexpr double flee_look = 30;      // 逃跑時往前看多遠有沒有障礙物
	constexpr double slow_time = 0.1;     // 離開毒霧後多久恢復
	constexpr double slow_rate = 0.7;     // 減慢 30%
}

std::unique_ptr<Enemy>
Enemy::create(const std::string &type, const Point &pos) {
	if(type == "wolf") return std::make_unique<Wolf>(pos);
	if(type == "student") return std::make_unique<Wolf>(pos, "作弊學生", "student"); // 魔王叫出來的，行為和作弊怪一樣
	if(type == "hunter") return std::make_unique<Hunter>(pos);
	if(type == "slime") return std::make_unique<Slime>(pos);
	if(type == "mimic") return std::make_unique<Mimic>(pos);
	GAME_ASSERT(false, "unknown enemy: %s.", type.c_str());
	return nullptr;
}

Enemy::Enemy(const std::string &name, const std::string &sprite, const Point &pos, const EnemyStats &stats) :
	Character(name, sprite, pos, stats.radius, stats.max_hp, stats.speed), stats(stats),
	path_timer(0), flee_x(0), flee_y(0), flee_timer(0), slow_timer(0) {}

std::vector<std::unique_ptr<Enemy>>
Enemy::split(const TileMap &map) const {
	return {};
}

void
Enemy::slow_down() {
	slow_timer = EnemySetting::slow_time;
}

void
Enemy::update_timers() {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	path_timer -= dt;
	flee_timer -= dt;
	slow_timer -= dt;
	update_animation();
}

double
Enemy::get_step() const {
	double now_speed = slow_timer > 0 ? speed * EnemySetting::slow_rate : speed;
	return now_speed / DataCenter::get_instance()->FPS;
}

void
Enemy::chase(const Hero &hero, const TileMap &map) {
	if(shape->overlap(*hero.shape)) return; // 已經碰到主角就不用再靠近

	Point me = get_position();
	if(path_timer <= 0) {
		path = Pathfinder::find_path(map, me, hero.get_position());
		path_timer = EnemySetting::path_interval;
	}
	if(!path.empty() && Point::dist(me, path.front()) < EnemySetting::reach_distance)
		path.erase(path.begin());

	// 和主角在同一格時才直接朝主角走，太早走直線的話比較胖的敵人會卡在牆角
	Point target = path.empty() ? hero.get_position() : path.front();
	double d = Point::dist(me, target);
	if(d == 0) return;
	double step = std::min(d, get_step());
	face(target.x - me.x, target.y - me.y);
	move((target.x - me.x) / d * step, (target.y - me.y) / d * step, map);
}

// 八個方向都試試看，選沒有障礙物而且離主角最遠的
void
Enemy::flee(const Hero &hero, const TileMap &map) {
	if(flee_timer <= 0) {
		flee_timer = EnemySetting::flee_interval;
		flee_x = flee_y = 0;
		Point me = get_position();
		double farthest = 0;
		for(int dx = -1; dx <= 1; ++dx) {
			for(int dy = -1; dy <= 1; ++dy) {
				if(dx == 0 && dy == 0) continue;
				double length = std::sqrt(dx * dx + dy * dy);
				Circle next(me.x + dx / length * EnemySetting::flee_look, me.y + dy / length * EnemySetting::flee_look, radius);
				if(map.is_blocked(next)) continue;
				double d = Point::dist(Point(next.x, next.y), hero.get_position());
				if(d <= farthest) continue;
				farthest = d;
				flee_x = dx / length;
				flee_y = dy / length;
			}
		}
	}
	face(flee_x, flee_y);
	move(flee_x * get_step(), flee_y * get_step(), map);
}
