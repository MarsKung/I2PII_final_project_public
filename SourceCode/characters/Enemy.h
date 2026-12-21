#ifndef ENEMY_H_INCLUDED
#define ENEMY_H_INCLUDED

#include <memory>
#include <string>
#include <vector>
#include "Character.h"
#include "Hero.h"
#include "../combat/Projectile.h"

// 每種敵人的數值
struct EnemyStats {
	int max_hp;
	double radius, speed;
	int touch_damage; // 碰到主角造成的傷害
	int exp, gold;    // 打倒後掉多少
};

// 敵人的抽象類別，每種敵人自己寫 update 決定怎麼行動
class Enemy : public Character
{
public:
	static std::unique_ptr<Enemy> create(const std::string &type, const Point &pos); // type 是設定檔裡的名稱
public:
	Enemy(const std::string &name, const std::string &sprite, const Point &pos, const EnemyStats &stats);
	virtual void update(const Hero &hero, const TileMap &map, std::vector<std::unique_ptr<Projectile>> &projectiles) = 0;
	virtual std::vector<std::unique_ptr<Enemy>> split(const TileMap &map) const; // 死掉時分裂出來的敵人，預設沒有
	virtual bool is_gone() const { return false; }          // 沒被打倒就自己消失
	virtual bool always_drops_item() const { return false; } // 一定會掉藥水或水晶
	virtual bool is_hidden() const { return false; }         // 偽裝中，小地圖上不顯示
	void slow_down(); // 待在毒霧裡時每個 frame 都會被呼叫
	const EnemyStats &get_stats() const { return stats; }
protected:
	void chase(const Hero &hero, const TileMap &map); // 沿著 BFS 找到的路追主角
	void flee(const Hero &hero, const TileMap &map);  // 往離主角最遠的方向跑
	void update_timers(); // 每個 frame 呼叫一次
private:
	double get_step() const; // 這個 frame 可以走多遠
private:
	EnemyStats stats;
	std::vector<Point> path; // 接下來要經過的格子
	double path_timer;       // 再幾秒重新找路
	double flee_x, flee_y;   // 逃跑的方向
	double flee_timer;       // 再幾秒重新選方向
	double slow_timer;       // 大於 0 時走得比較慢
};

#endif
