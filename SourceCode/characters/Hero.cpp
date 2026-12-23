#include "Hero.h"
#include <algorithm>
#include <cmath>
#include "../data/AudioCenter.h"
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"

namespace HeroSetting {
	constexpr int max_hp = 100;
	constexpr double radius = 14;
	constexpr double speed = 190;
	constexpr double attack_cooldown = 0.4;
	constexpr double attack_damage = 13;
	constexpr double shot_angle = 0.2; // 多射的時候每發差幾弧度（大約 11 度）
	constexpr double dash_distance = 120;
	constexpr double dash_time = 0.15;
	constexpr double dash_invincible = 0.3;
	constexpr double dash_cooldown = 3;
	constexpr double hurt_invincible = 0.6; // 受傷後短暫無敵，不然被圍住會瞬間死掉
	constexpr int potion_heal = 40;
	constexpr double paper_slow_rate = 0.5; // 踩到考卷時速度剩一半
	constexpr double attack_anim_time = 0.12; // 射擊時火光亮多久
	constexpr int wolf_quest_goal = 30;
	constexpr int mimic_quest_goal = 2;
	constexpr int max_energy = 100;
	constexpr double energy_regen = 3;
	constexpr int first_level_exp = 6; // 升到 2 級需要的經驗
	constexpr int more_exp = 8;        // 之後每級多需要多少
}

// 位置等進到場景時才由 enter 決定
Hero::Hero() :
	Character("主角", "hero", Point(0, 0), HeroSetting::radius, HeroSetting::max_hp, HeroSetting::speed),
	wolf_quest("作弊怪", HeroSetting::wolf_quest_goal), mimic_quest("寶箱怪", HeroSetting::mimic_quest_goal),
	attack_cooldown(0), dash_cooldown(0), dash_timer(0), invincible_timer(0), dash_x(0), dash_y(0), attack_timer(0), slow_timer(0), aim_x(0), aim_y(1), god_mode(false),
	energy(HeroSetting::max_energy), energy_regen(HeroSetting::energy_regen),
	attack_damage(HeroSetting::attack_damage), extra_shots(0), level(1), exp(0), total_exp(0),
	gold(0), potions(0), total_gold(0), total_kills(0), turret_level{1, 1, 1} {}

void
Hero::enter(const Point &pos) {
	set_position(pos);
	attack_cooldown = dash_cooldown = dash_timer = invincible_timer = 0;
	energy = HeroSetting::max_energy;
}

void
Hero::update(const TileMap &map) {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	attack_cooldown = std::max(0.0, attack_cooldown - dt);
	dash_cooldown = std::max(0.0, dash_cooldown - dt);
	invincible_timer = std::max(0.0, invincible_timer - dt);
	attack_timer = std::max(0.0, attack_timer - dt);
	slow_timer = std::max(0.0, slow_timer - dt);
	add_energy(energy_regen * dt);
	update_animation();

	if(dash_timer > 0) dash(map);
	else walk(map);
	if(DataCenter::get_instance()->key_pressed[ALLEGRO_KEY_Q]) drink_potion();
}

void
Hero::drink_potion() {
	if(potions == 0 || hp == max_hp) return;
	--potions;
	hp = std::min(max_hp, hp + HeroSetting::potion_heal);
}

void
Hero::walk(const TileMap &map) {
	DataCenter *DC = DataCenter::get_instance();
	double dx = DC->key_state[ALLEGRO_KEY_D] - DC->key_state[ALLEGRO_KEY_A];
	double dy = DC->key_state[ALLEGRO_KEY_S] - DC->key_state[ALLEGRO_KEY_W];
	double length = std::sqrt(dx * dx + dy * dy);
	if(length == 0) return;
	// 除以長度，斜著走才不會比較快
	dx /= length;
	dy /= length;
	face(dx, dy);

	if(DC->mouse_pressed[2] && dash_cooldown <= 0) {
		dash_x = dx;
		dash_y = dy;
		dash_timer = HeroSetting::dash_time;
		dash_cooldown = HeroSetting::dash_cooldown;
		invincible_timer = std::max(invincible_timer, HeroSetting::dash_invincible);
		dash(map);
	} else {
		double now_speed = slow_timer > 0 ? speed * HeroSetting::paper_slow_rate : speed;
		move(dx * now_speed / DC->FPS, dy * now_speed / DC->FPS, map);
	}
}

void
Hero::dash(const TileMap &map) {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	double t = std::min(dt, dash_timer); // 最後一個 frame 只走剩下的時間，總距離才會剛好
	double dash_speed = HeroSetting::dash_distance / HeroSetting::dash_time;
	move(dash_x * dash_speed * t, dash_y * dash_speed * t, map);
	dash_timer -= t;
}

// 按住左鍵會一直射，每次間隔 attack_cooldown 秒
void
Hero::attack(const Camera &camera, std::vector<std::unique_ptr<Projectile>> &projectiles) {
	DataCenter *DC = DataCenter::get_instance();
	bool want_attack = DC->mouse_state[1] || DC->mouse_pressed[1];
	if(!want_attack || attack_cooldown > 0) return;

	Point pos = get_position();
	Point target = camera.to_world(DC->mouse);
	if(Point::dist(target, pos) == 0) return;
	face(target.x - pos.x, target.y - pos.y); // 射擊的時候面向游標
	double angle = std::atan2(target.y - pos.y, target.x - pos.x);
	int damage = static_cast<int>(std::round(attack_damage * (1 + equipment.get_attack_bonus())));
	// 換了火晶杖，火焰彈的顏色也會不一樣
	ProjectileType type = equipment.weapon == Weapon::FIRE_STAFF ? ProjectileType::STRONG_FIRE : ProjectileType::FIRE;

	// 中間那發對準游標，其他的往兩邊排成扇形
	int shots = 1 + extra_shots;
	for(int i = 0; i < shots; ++i) {
		double a = angle + (i - (shots - 1) / 2.0) * HeroSetting::shot_angle;
		projectiles.push_back(std::make_unique<Projectile>(type, pos, std::cos(a), std::sin(a), damage));
	}
	attack_cooldown = HeroSetting::attack_cooldown;
	attack_timer = HeroSetting::attack_anim_time;
	aim_x = std::cos(angle);
	aim_y = std::sin(angle);
	AudioCenter::get_instance()->play_sound("shoot");
}

void
Hero::take_damage(int damage) {
	if(god_mode || invincible_timer > 0) return;
	double rate = 1 - equipment.get_damage_reduction();
	Character::take_damage(static_cast<int>(std::round(damage * rate)));
	AudioCenter::get_instance()->play_sound("hurt");
	invincible_timer = HeroSetting::hurt_invincible;
}

void
Hero::burn(int damage) {
	if(!god_mode) Character::take_damage(damage);
}

double
Hero::get_dash_cooldown_time() {
	return HeroSetting::dash_cooldown;
}

int
Hero::get_max_energy() const {
	return HeroSetting::max_energy;
}

void
Hero::add_energy(double value) {
	energy = std::min<double>(HeroSetting::max_energy, energy + value);
}

bool
Hero::use_energy(int cost) {
	if(energy < cost) return false;
	energy -= cost;
	return true;
}

bool
Hero::use_gold(int cost) {
	if(gold < cost) return false;
	gold -= cost;
	return true;
}

void
Hero::add_exp(int value) {
	exp += value;
	total_exp += value;
}

int
Hero::get_exp_needed() const {
	return HeroSetting::first_level_exp + (level - 1) * HeroSetting::more_exp;
}

void
Hero::level_up() {
	exp -= get_exp_needed();
	++level;
}

// 每次都加「原本數值」的一部分，所以拿兩張 20% 就是 40%
void
Hero::upgrade_damage(double rate) {
	attack_damage += HeroSetting::attack_damage * rate;
}

void
Hero::upgrade_speed(double rate) {
	speed += HeroSetting::speed * rate;
}

void
Hero::upgrade_energy_regen(double rate) {
	energy_regen += HeroSetting::energy_regen * rate;
}

void
Hero::upgrade_max_hp(int value) {
	max_hp += value;
	hp += value;
}

// 衝刺的時候，身後畫兩個越來越淡的殘影
void
Hero::draw() {
	if(dash_timer > 0) {
		Point pos = get_position();
		for(int i = 2; i >= 1; --i) {
			float alpha = 0.45f / i;
			draw_sprite(pos.x - dash_x * 20 * i, pos.y - dash_y * 20 * i, al_map_rgba_f(0.5f * alpha, 0.8f * alpha, alpha, alpha));
		}
	}
	Character::draw();
	// 攻擊動畫：射擊的方向閃一團火光，越來越小
	if(attack_timer > 0) {
		Point pos = get_position();
		float a = attack_timer / HeroSetting::attack_anim_time;
		double x = pos.x + aim_x * 20, y = pos.y - 14 + aim_y * 20;
		al_draw_filled_circle(x, y, 10 * a, al_map_rgba_f(a, 0.55f * a, 0.15f * a, a));
		al_draw_filled_circle(x, y, 5 * a, al_map_rgba_f(a, 0.95f * a, 0.6f * a, a));
	}
}

// 倒下的時候躺平
double
Hero::get_angle() const {
	return is_dead() ? ALLEGRO_PI / 2 : 0;
}

ALLEGRO_COLOR
Hero::get_tint() const {
	if(is_dead()) return al_map_rgb(90, 90, 90);            // 倒下變灰
	if(dash_timer > 0) return al_map_rgba(150, 220, 255, 160); // 衝刺時變淡藍色
	if(slow_timer > 0) return al_map_rgb(190, 190, 160); // 被考卷絆住時灰灰的
	return Character::get_tint();
}
