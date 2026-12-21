#ifndef WOLF_H_INCLUDED
#define WOLF_H_INCLUDED

#include "Enemy.h"

// 灰燼狼：跑得快，一路追著主角
class Wolf : public Enemy
{
public:
	Wolf(const Point &pos);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
};

#endif
