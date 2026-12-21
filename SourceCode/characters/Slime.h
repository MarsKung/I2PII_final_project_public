#ifndef SLIME_H_INCLUDED
#define SLIME_H_INCLUDED

#include "Enemy.h"

// 熔岩史萊姆：走得慢、血很多，死掉會分裂成兩隻小的，小的不會再分裂
class Slime : public Enemy
{
public:
	Slime(const Point &pos, bool small = false);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
	std::vector<std::unique_ptr<Enemy>> split(const TileMap &map) const override;
private:
	bool small;
};

#endif
