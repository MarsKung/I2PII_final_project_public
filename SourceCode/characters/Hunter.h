#ifndef HUNTER_H_INCLUDED
#define HUNTER_H_INCLUDED

#include "Enemy.h"

// 骨甲獵人：和主角保持距離，每隔一段時間射一箭
class Hunter : public Enemy
{
public:
	Hunter(const Point &pos);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
private:
	double shoot_timer; // 再幾秒可以射箭
};

#endif
