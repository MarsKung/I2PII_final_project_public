#ifndef BOSSHEART_H_INCLUDED
#define BOSSHEART_H_INCLUDED

#include <vector>
#include "Enemy.h"

// 魔王「灰燼之心」。血量低於一半進入第二階段：外型改變、變快、會從天上砸電腦
class BossHeart : public Enemy
{
public:
	BossHeart(const Point &pos);
	void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) override;
	void take_damage(int damage) override; // 一小段時間內受到的傷害有上限
	bool is_angry() const { return hp * 2 < max_hp; } // 第二階段
	// 叫狼和砸電腦要加到場景裡，所以由 BossScene 每個 frame 來拿
	int take_summons();
	std::vector<Point> take_computer_drops();
protected:
	ALLEGRO_BITMAP *get_image() const override; // 兩個階段用不同的圖
private:
	void walk_to(const Hero &hero, const TileMap &map);
	void shoot_ring(const Point &me, std::vector<std::unique_ptr<Projectile>> &projectiles);
private:
	double ring_timer, summon_timer, drop_timer;
	double ring_angle;              // 每次丟考卷時轉一點角度，空隙才不會都在同一個地方
	int summons;                    // 還沒叫出來的狼
	int damage_in_window;           // 這一小段時間已經扣了多少血
	double window_timer;            // 再幾秒重新計算
	std::vector<Point> computer_drops; // 還沒砸下去的電腦落點
};

#endif
