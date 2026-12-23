#ifndef WOLF_H_INCLUDED
#define WOLF_H_INCLUDED

#include "Enemy.h"

// 作弊怪（原本是灰燼狼，類別名稱和圖片還是 wolf）：跑得快，一路追著主角。
// 魔王叫出來的作弊學生也是這個類別，只是名字和圖不一樣
class Wolf : public Enemy
{
public:
	Wolf(const Point &pos);
	Wolf(const Point &pos, const std::string &name, const std::string &sprite);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
};

#endif
