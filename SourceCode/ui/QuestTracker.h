#ifndef QUESTTRACKER_H_INCLUDED
#define QUESTTRACKER_H_INCLUDED

#include "UIElement.h"
#include "../characters/Hero.h"

// 畫面右上角的任務進度
class QuestTracker : public UIElement
{
public:
	QuestTracker(const Hero &hero) : hero(hero) {}
	void draw() override;
private:
	void draw_quest(const Quest &quest, double y);
private:
	const Hero &hero;
};

#endif
