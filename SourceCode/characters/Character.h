#ifndef CHARACTER_H_INCLUDED
#define CHARACTER_H_INCLUDED

#include <string>
#include <allegro5/allegro.h>
#include "../Object.h"
#include "../scenes/TileMap.h"
#include "../shapes/Point.h"

enum class Facing { DOWN, UP, LEFT, RIGHT };

// 主角和敵人共同的部分：血量、速度、移動、受傷、畫圖
class Character : public Object
{
public:
	// sprite 是圖片的名字，例如 "hero" 會用 hero_down.png、hero_up.png、hero_left.png
	Character(const std::string &name, const std::string &sprite, const Point &pos, double radius, int max_hp, double speed);
	Character(const Character &other); // shape 是 unique_ptr 不能直接複製，所以要自己寫
	void draw() override;
	void move(double dx, double dy, const TileMap &map); // 移動 (dx, dy)，撞到障礙物會停
	virtual void take_damage(int damage);
	bool is_dead() const { return hp <= 0; }
	int get_hp() const { return hp; }
	int get_max_hp() const { return max_hp; }
	const std::string &get_name() const { return name; }
	Point get_position() const { return Point(shape->center_x(), shape->center_y()); }
	int take_pending_damage(); // 上次呼叫之後總共掉了多少血，拿來顯示傷害數字
protected:
	virtual ALLEGRO_BITMAP *get_image() const;  // 現在要畫哪一張圖
	virtual ALLEGRO_COLOR get_tint() const;     // 圖片要染成什麼顏色，白色就是原本的顏色
	virtual double get_angle() const { return 0; } // 圖片要轉幾度（弧度），主角倒下時會轉
	void draw_sprite(double x, double y, ALLEGRO_COLOR tint); // 在 (x, y) 畫角色的圖，不畫血條
	void face(double dx, double dy);             // 轉向 (dx, dy) 的方向
	void set_position(const Point &pos);
	void update_animation(); // 每個 frame 呼叫一次
protected:
	std::string name;
	std::string sprite;
	double radius;
	int hp, max_hp;
	double speed;        // 每秒移動幾 px
	double flash_timer;  // 大於 0 時閃紅色，表示剛受傷
	Facing facing;
	double walk_timer;   // 大於 0 表示正在走路，要播走路動畫
	double walk_time;    // 走了多久，用來算上下跳的高度
	double sprite_scale; // 圖片要放大幾倍
	int pending_damage;  // 還沒顯示成數字的傷害
};

#endif
