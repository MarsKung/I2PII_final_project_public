#ifndef ARROWTURRET_H_INCLUDED
#define ARROWTURRET_H_INCLUDED

#include "Turret.h"

// 弓箭塔：射得快，一次打一隻
class ArrowTurret : public Turret
{
public:
	ArrowTurret(const Point &pos, int level);
protected:
	void attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
		std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) override;
};

#endif
