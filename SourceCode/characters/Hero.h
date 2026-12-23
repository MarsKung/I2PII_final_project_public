#ifndef HERO_H_INCLUDED
#define HERO_H_INCLUDED

#include <memory>
#include <vector>
#include "Character.h"
#include "../combat/Projectile.h"
#include "../systems/Camera.h"
#include "../systems/Equipment.h"
#include "../systems/Quest.h"
#include "../turrets/TurretType.h"

// 玩家操控的守望者。換場景時還是同一個 Hero，所以等級和金幣會留著
class Hero : public Character
{
public:
	Hero();
	void enter(const Point &pos);    // 進入新場景時放到起點
	void update(const TileMap &map); // 走路、衝刺、喝藥水，在村莊也可以用
	void attack(const Camera &camera, std::vector<std::unique_ptr<Projectile>> &projectiles); // 只有戰鬥區會呼叫
	void take_damage(int damage) override; // 無敵時不會受傷，裝備可以減傷
	void burn(int damage);                 // 岩漿的傷害，不看無敵時間也不減傷
	void set_god_mode(bool on) { god_mode = on; } // Demo 用，完全不會受傷
	void slow_down(double seconds) { slow_timer = seconds; } // 踩到考卷
	bool is_slowed() const { return slow_timer > 0; }
public:
	// 衝刺，資訊列顯示冷卻時間用
	double get_dash_cooldown() const { return dash_cooldown; } // 0 表示可以衝刺
	static double get_dash_cooldown_time();                    // 冷卻總共幾秒
	// 能量
	int get_energy() const { return static_cast<int>(energy); }
	int get_max_energy() const;
	void add_energy(double value);
	bool use_energy(int cost); // 不夠的話回傳 false，也不會扣
	// 經驗和等級
	int get_level() const { return level; }
	int get_exp() const { return exp; }
	int get_total_exp() const { return total_exp; }
	int get_exp_needed() const; // 升到下一級需要的經驗
	void add_exp(int value);
	bool can_level_up() const { return exp >= get_exp_needed(); }
	void level_up();
	// 金幣和道具
	int get_gold() const { return gold; }
	void add_gold(int value) { gold += value; total_gold += value; }
	void add_cheat_gold(int value) { gold += value; } // 不算在結局的統計裡
	bool use_gold(int cost); // 不夠的話回傳 false，也不會扣
	int get_potions() const { return potions; }
	// 結局畫面用的統計
	int get_total_gold() const { return total_gold; }
	int get_total_kills() const { return total_kills; }
	void add_kill() { ++total_kills; }
	void add_potion() { ++potions; }
	// 升級卡片的效果。rate 是增加的比例，0.2 就是 20%
	void upgrade_damage(double rate);
	void upgrade_speed(double rate);
	void upgrade_energy_regen(double rate);
	void upgrade_shots(int count) { extra_shots += count; }
	void upgrade_max_hp(int value);
	// 砲台等級
	int get_turret_level(TurretType type) const { return turret_level[static_cast<int>(type)]; }
	void upgrade_turret(TurretType type) { ++turret_level[static_cast<int>(type)]; }
public:
	Equipment equipment;
	// 村長給的兩個任務
	Quest wolf_quest;
	Quest mimic_quest;
protected:
	ALLEGRO_COLOR get_tint() const override;
	double get_angle() const override;
public:
	void draw() override; // 衝刺時多畫殘影
private:
	void walk(const TileMap &map);
	void dash(const TileMap &map);
	void drink_potion();
private:
	double attack_cooldown;
	double dash_cooldown;
	double dash_timer;       // 大於 0 表示正在衝刺
	double invincible_timer; // 大於 0 表示無敵
	double dash_x, dash_y;   // 衝刺方向，長度是 1
	double attack_timer;     // 大於 0 時畫攻擊的火光
	double slow_timer;       // 大於 0 時走得比較慢（踩到考卷）
	double aim_x, aim_y;     // 上一次射擊的方向
	bool god_mode;

	double energy;
	double energy_regen;     // 每秒回復多少能量
	double attack_damage;
	int extra_shots;         // 普通攻擊多射幾發
	int level, exp, total_exp;
	int gold, potions;
	int total_gold, total_kills;
	int turret_level[3];     // 照 TurretType 的順序
};

#endif
