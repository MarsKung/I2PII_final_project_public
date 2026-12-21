#ifndef POISONTURRET_H_INCLUDED
#define POISONTURRET_H_INCLUDED

#include "Turret.h"

// 毒霧塔：範圍內的敵人每秒扣血，而且走得比較慢
class PoisonTurret : public Turret
{
public:
	PoisonTurret(const Point &pos, int level);
	void draw() override;
protected:
	void attack(const std::vector<std::unique_ptr<Enemy>> &enemies,
		std::vector<std::unique_ptr<Projectile>> &projectiles, const TileMap &map) override;
};

#endif
