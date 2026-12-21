#ifndef UIELEMENT_H_INCLUDED
#define UIELEMENT_H_INCLUDED

// 介面元件的抽象類別
class UIElement
{
public:
	virtual ~UIElement() {}
	virtual void update() {}
	virtual void draw() = 0;
};

#endif
