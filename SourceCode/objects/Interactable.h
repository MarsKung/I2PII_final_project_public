#ifndef INTERACTABLE_H_INCLUDED
#define INTERACTABLE_H_INCLUDED

#include <string>
#include "../Object.h"
#include "../characters/Hero.h"

// 可以按 E 互動的東西。shape 是可以互動的範圍
class Interactable : public Object
{
public:
	Interactable(const Point &pos, double range);
	bool is_near(const Hero &hero) const { return shape->overlap(*hero.shape); }
	virtual bool is_usable() const { return true; }     // 現在可不可以互動
	virtual std::string get_prompt() const = 0;         // 靠近時顯示的提示
	void draw_prompt() const;
	// 主角在旁邊、可以互動、而且剛按下 E
	bool is_triggered(const Hero &hero) const;
	Point get_position() const { return Point(get_x(), get_y()); }
protected:
	double get_x() const { return shape->center_x(); }
	double get_y() const { return shape->center_y(); }
};

#endif
