#ifndef MIMIC_H_INCLUDED
#define MIMIC_H_INCLUDED

#include "Enemy.h"

// 寶箱怪：一開始看起來和寶箱一樣，被發現後會逃跑，10 秒後消失
class Mimic : public Enemy
{
public:
	Mimic(const Point &pos);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
	void draw() override;
	void take_damage(int damage) override;
	bool is_gone() const override { return time_left <= 0; }
	bool always_drops_item() const override { return true; }
	bool is_hidden() const override { return !found; }
private:
	bool found;       // 被主角發現了沒
	double time_left; // 發現之後再幾秒消失
};

#endif
