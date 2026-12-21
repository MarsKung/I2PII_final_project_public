#ifndef CANNONTURRET_H_INCLUDED
#define CANNONTURRET_H_INCLUDED

#include "Turret.h"

// 火砲塔：射得慢，砲彈會爆炸，可以一次打一群
class CannonTurret : public Turret
{
public:
	CannonTurret(const Point &pos, int level);
protected:
	void attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
		std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) override;
};

#endif
