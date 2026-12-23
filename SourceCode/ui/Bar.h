#ifndef BAR_H_INCLUDED
#define BAR_H_INCLUDED

#include <string>
#include <allegro5/color.h>
#include "UIElement.h"

// 血條、能量條和經驗條
class Bar : public UIElement
{
public:
	Bar(const std::string &label, double x, double y, double width, double height, ALLEGRO_COLOR color);
	void set_value(int value, int max_value);
	void set_x(double x) { this->x = x; }
	double get_width() const { return width; }
	void draw() override;
private:
	std::string label;
	double x, y, width, height;
	ALLEGRO_COLOR color;
	int value, max_value;
};

#endif
