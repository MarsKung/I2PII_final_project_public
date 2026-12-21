#ifndef BUTTON_H_INCLUDED
#define BUTTON_H_INCLUDED

#include <string>
#include "UIElement.h"
#include "../shapes/Rectangle.h"

// (x, y) 是按鈕中心。按下去要做什麼由 Game::on_button 決定
class Button : public UIElement
{
public:
	Button(const std::string &text, double x, double y, double width = 220);
	void update() override;
	void draw() override;
	bool is_clicked() const { return clicked; }
	const std::string &get_text() const { return text; }
private:
	bool is_hovered() const;
private:
	std::string text;
	Rectangle area;
	bool clicked;
	bool was_hovered; // 上一個 frame 滑鼠在不在上面，剛移上去時放音效
};

#endif
