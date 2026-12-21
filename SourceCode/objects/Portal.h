#ifndef PORTAL_H_INCLUDED
#define PORTAL_H_INCLUDED

#include "Interactable.h"

// 傳送門，打開之後按 E 可以去下一個場景
class Portal : public Interactable
{
public:
	Portal(const Point &pos);
	void draw() override;
	bool is_usable() const override { return opened; }
	std::string get_prompt() const override { return "按 E 進入傳送門"; }
	void open() { opened = true; }
	bool is_open() const { return opened; }
private:
	bool opened;
};

#endif
