#ifndef TURRET_H_INCLUDED
#define TURRET_H_INCLUDED

#include <memory>
#include <string>
#include <vector>
#include <allegro5/color.h>
#include "../Object.h"
#include "../characters/Enemy.h"
#include "../combat/Projectile.h"
#include "../scenes/TileMap.h"
#include "TurretType.h"

// 砲台的抽象類別，時間到會自己消失
class Turret : public Object
{
public:
	static std::unique_ptr<Turret> create(TurretType type, const Point &pos, int level);
	static int get_cost(TurretType type);
	static std::string get_name(TurretType type);
	static std::string get_image_path(TurretType type);
public:
	// base_range、base_duration 是 Lv1 的數值，Lv2 會再乘上倍率
	Turret(TurretType type, const Point &pos, int level, double base_range, double base_duration);
	// 每個 frame 呼叫一次：扣掉剩餘時間，然後攻擊
	void update(const std::vector<std::unique_ptr<Enemy>> &enemies,
		std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map);
	void draw() override;
	bool is_expired() const { return time_left <= 0; }
	Point get_position() const { return Point(shape->center_x(), shape->center_y()); }
protected:
	int get_damage(int base) const; // 算上等級之後的傷害
	virtual void attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
		std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) = 0;
	// 弓箭塔和火砲塔共用：朝最近的敵人射一發，有射才回傳 true
	bool shoot_nearest(ProjectileType bullet, int damage, const std::vector<std::unique_ptr<Enemy>> &enemies,
		std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map);
protected:
	double cooldown; // 再幾秒可以攻擊
	double range;    // 攻擊範圍的半徑
private:
	TurretType type;
	int level;
	double duration, time_left;
};

#endif
