#include "Turret.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "ArrowTurret.h"
#include "CannonTurret.h"
#include "PoisonTurret.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../systems/Shadow.h"

namespace TurretSetting {
	constexpr int arrow_cost = 20, cannon_cost = 35, poison_cost = 30; // 消耗的能量
	// Lv2 的倍率
	constexpr double damage_rate = 1.5;
	constexpr double range_rate = 1.2;
	constexpr double duration_rate = 1.3;
}

std::unique_ptr<Turret>
Turret::create(TurretType type, const Point &pos, int level) {
	switch(type) {
		case TurretType::ARROW: return std::make_unique<ArrowTurret>(pos, level);
		case TurretType::CANNON: return std::make_unique<CannonTurret>(pos, level);
		case TurretType::POISON: return std::make_unique<PoisonTurret>(pos, level);
	}
	return nullptr;
}

int
Turret::get_cost(TurretType type) {
	switch(type) {
		case TurretType::ARROW: return TurretSetting::arrow_cost;
		case TurretType::CANNON: return TurretSetting::cannon_cost;
		case TurretType::POISON: return TurretSetting::poison_cost;
	}
	return 0;
}

std::string
Turret::get_name(TurretType type) {
	switch(type) {
		case TurretType::ARROW: return "弓箭塔";
		case TurretType::CANNON: return "火砲塔";
		case TurretType::POISON: return "毒霧塔";
	}
	return "";
}

std::string
Turret::get_image_path(TurretType type) {
	switch(type) {
		case TurretType::ARROW: return "./assets/image/turret_arrow.png";
		case TurretType::CANNON: return "./assets/image/turret_cannon.png";
		case TurretType::POISON: return "./assets/image/turret_poison.png";
	}
	return "";
}

// 砲台的 shape 是攻擊範圍，敵人和它重疊就表示在射程內
Turret::Turret(TurretType type, const Point &pos, int level, double base_range, double base_duration) :
	cooldown(0), range(base_range), type(type), level(level), duration(base_duration) {
	if(level >= 2) {
		range *= TurretSetting::range_rate;
		duration *= TurretSetting::duration_rate;
	}
	time_left = duration;
	shape = std::make_unique<Circle>(pos.x, pos.y, range);
}

void
Turret::update(const std::vector<std::unique_ptr<Enemy>> &enemies,
	std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	time_left -= dt;
	cooldown -= dt;
	attack(enemies, projectiles, map);
}

int
Turret::get_damage(int base) const {
	return level >= 2 ? static_cast<int>(base * TurretSetting::damage_rate) : base;
}

bool
Turret::shoot_nearest(ProjectileType bullet, int damage, const std::vector<std::unique_ptr<Enemy>> &enemies,
	std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) {
	Point me = get_position(), target(0, 0);
	double nearest = -1; // -1 表示還沒找到
	for(auto &enemy : enemies) {
		if(enemy->is_dead() || !shape->overlap(*enemy->shape)) continue;
		Point pos = enemy->get_position();
		double d = Point::dist(me, pos);
		if(nearest >= 0 && d >= nearest) continue;
		if(!map.can_shoot(me, pos)) continue; // 被障礙物擋住的不打
		nearest = d;
		target = pos;
	}
	if(nearest < 0) return false;

	// 敵人剛好站在砲台正上方時沒有方向，就往右射
	double dir_x = nearest > 0 ? (target.x - me.x) / nearest : 1;
	double dir_y = nearest > 0 ? (target.y - me.y) / nearest : 0;
	projectiles.push_back(std::make_unique<Projectile>(bullet, me, dir_x, dir_y, damage));
	return true;
}

void
Turret::draw() {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	double x = shape->center_x(), y = shape->center_y();
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(get_image_path(type));
	double w = al_get_bitmap_width(image), h = al_get_bitmap_height(image);
	draw_shadow(x, y + 14, w * 0.9);
	al_draw_bitmap(image, x - w / 2, y + 16 - h, 0); // 底部對齊放下去的位置
	if(level >= 2) al_draw_text(font, al_map_rgb(255, 230, 120), x, y + 22, ALLEGRO_ALIGN_CENTRE, "Lv2");

	// 剩餘時間
	al_draw_filled_rectangle(x - 15, y + 18, x + 15, y + 22, al_map_rgb(40, 40, 40));
	al_draw_filled_rectangle(x - 15, y + 18, x - 15 + 30 * time_left / duration, y + 22, al_map_rgb(240, 210, 90));
}
