#ifndef BOSSHEART_H_INCLUDED
#define BOSSHEART_H_INCLUDED

#include <vector>
#include "Enemy.h"

// 魔王「灰燼之心」。血量低於一半進入第二階段：外型改變、變快、多了火圈
class BossHeart : public Enemy
{
public:
	BossHeart(const Point &pos);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
	bool is_angry() const { return hp * 2 < max_hp; } // 第二階段
	// 叫狼和火圈要加到場景裡，所以由 BossScene 每個 frame 來拿
	int take_summons();
	std::vector<Point> take_fire_zones();
protected:
	ALLEGRO_BITMAP *get_image() const override; // 兩個階段用不同的圖
private:
	void walk_to(const Hero &hero, const TileMap &map);
	void shoot_ring(const Point &me, std::vector<std::unique_ptr<Projectile>> &projectiles);
private:
	double ring_timer, summon_timer, zone_timer;
	double ring_angle;              // 每次射火球時轉一點角度，空隙才不會都在同一個地方
	int summons;                    // 還沒叫出來的狼
	std::vector<Point> fire_zones;  // 還沒放出去的火圈
};

#endif
