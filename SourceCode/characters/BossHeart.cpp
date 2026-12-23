#include "BossHeart.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"

namespace BossSetting {
	// 血量、半徑、速度、碰撞傷害、經驗、金幣
	constexpr EnemyStats stats = {2000, 34, 55, 20, 0, 0};
	constexpr double angry_speed = 90;
	constexpr double ring_interval = 2.5;       // 第一階段幾秒丟一圈鍵盤
	constexpr double angry_ring_interval = 1.8; // 第二階段
	constexpr int ring_count = 8;
	constexpr int keyboard_damage = 12;
	constexpr double summon_interval = 15;
	constexpr int summon_count = 4;
	constexpr double drop_interval = 3.5;
	constexpr int drop_count = 3;       // 一次砸幾台電腦，其中一台一定瞄準主角腳下
	constexpr double drop_spread = 160; // 其他電腦離主角多遠
	// 每 0.15 秒最多扣 35 血：散射火種一次射很多發，加起來也只算一次，才不會秒殺魔王
	constexpr double damage_window = 0.15;
	constexpr int max_damage_per_window = 35;
}

BossHeart::BossHeart(const Point &pos) :
	Enemy("灰燼之心", "boss", pos, BossSetting::stats),
	ring_timer(BossSetting::ring_interval), summon_timer(BossSetting::summon_interval),
	drop_timer(BossSetting::drop_interval), ring_angle(0), summons(0), damage_in_window(0), window_timer(0) {}

void
BossHeart::update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	window_timer -= dt;
	if(window_timer <= 0) {
		damage_in_window = 0;
		window_timer = BossSetting::damage_window;
	}
	update_timers();
	if(is_angry()) {
		speed = BossSetting::angry_speed;
		name = "灰燼之心（狂暴）";
	}
	walk_to(hero, map);

	ring_timer -= dt;
	if(ring_timer <= 0) {
		shoot_ring(get_position(), projectiles);
		ring_timer = is_angry() ? BossSetting::angry_ring_interval : BossSetting::ring_interval;
	}
	summon_timer -= dt;
	if(summon_timer <= 0) {
		summons += BossSetting::summon_count;
		summon_timer = BossSetting::summon_interval;
	}
	if(!is_angry()) return;
	drop_timer -= dt;
	if(drop_timer <= 0) {
		Point target = hero.get_position();
		computer_drops.push_back(target);
		for(int i = 1; i < BossSetting::drop_count; ++i) {
			double angle = (rand() % 360) * ALLEGRO_PI / 180;
			computer_drops.push_back(Point(target.x + std::cos(angle) * BossSetting::drop_spread,
				target.y + std::sin(angle) * BossSetting::drop_spread));
		}
		drop_timer = BossSetting::drop_interval;
	}
}

// 魔王房裡沒有障礙物，不用 BFS，直接朝主角走就好
void
BossHeart::walk_to(const Hero &hero, const TileMap &map) {
	if(shape->overlap(*hero.shape)) return;
	Point me = get_position(), target = hero.get_position();
	double d = Point::dist(me, target);
	double step = std::min(d, speed / DataCenter::get_instance()->FPS);
	face(target.x - me.x, target.y - me.y);
	move((target.x - me.x) / d * step, (target.y - me.y) / d * step, map);
}

void
BossHeart::shoot_ring(const Point &me, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	for(int i = 0; i < BossSetting::ring_count; ++i) {
		double angle = ring_angle + 2 * ALLEGRO_PI * i / BossSetting::ring_count;
		projectiles.push_back(std::make_unique<Projectile>(
			ProjectileType::BOSS_KEYBOARD, me, std::cos(angle), std::sin(angle), BossSetting::keyboard_damage));
	}
	ring_angle += ALLEGRO_PI / BossSetting::ring_count; // 轉半個空隙（兩發之間是 2π / ring_count）
}

// 這一小段時間打到的傷害加起來最多 max_damage_per_window，超過的部分不算
void
BossHeart::take_damage(int damage) {
	int allowed = std::max(0, BossSetting::max_damage_per_window - damage_in_window);
	int actual = std::min(damage, allowed);
	if(actual <= 0) return;
	damage_in_window += actual;
	Enemy::take_damage(actual);
}

int
BossHeart::take_summons() {
	int count = summons;
	summons = 0;
	return count;
}

std::vector<Point>
BossHeart::take_computer_drops() {
	std::vector<Point> result = computer_drops;
	computer_drops.clear();
	return result;
}

ALLEGRO_BITMAP*
BossHeart::get_image() const {
	return ImageCenter::get_instance()->get(is_angry() ? "./assets/image/boss_2.png" : "./assets/image/boss_1.png");
}
