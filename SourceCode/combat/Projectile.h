#ifndef PROJECTILE_H_INCLUDED
#define PROJECTILE_H_INCLUDED

#include <allegro5/color.h>
#include "../Object.h"
#include "../scenes/TileMap.h"

enum class ProjectileType {
	FIRE,        // 主角的火焰彈
	STRONG_FIRE, // 換了火晶杖之後的火焰彈
	ARROW,       // 弓箭塔的箭
	SHELL,       // 火砲塔的砲彈，打到敵人會爆炸，打到障礙物只會消失
	ENEMY_ARROW, // 骨甲獵人的箭，只會打到主角
	BOSS_KEYBOARD // 魔王丟的鍵盤，只會打到主角
};

// 會飛的東西，打到目標或障礙物就消失
class Projectile : public Object
{
public:
	Projectile(ProjectileType type, const Point &pos, double dir_x, double dir_y, int damage); // (dir_x, dir_y) 的長度是 1
	void update(const TileMap &map);
	void draw() override;
	void destroy() { alive = false; }
	bool is_alive() const { return alive; }
	bool is_from_enemy() const { return type == ProjectileType::ENEMY_ARROW || type == ProjectileType::BOSS_KEYBOARD; }
	int get_damage() const { return damage; }
	double get_splash_radius() const; // 爆炸範圍，0 表示只打一隻
	Point get_position() const { return Point(shape->center_x(), shape->center_y()); }
private:
	void draw_trail(ALLEGRO_COLOR color);
	void draw_code(bool strong); // 主角的子彈畫成一小段程式碼
	ProjectileType type;
	double dir_x, dir_y, speed;
	int damage;
	bool alive;
	int token;   // 主角的子彈要顯示哪一段程式碼
	double spin; // 鍵盤轉到哪個角度
};

#endif
