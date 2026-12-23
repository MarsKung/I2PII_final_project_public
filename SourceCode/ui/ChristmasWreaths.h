#ifndef CHRISTMASWREATHS_H_INCLUDED
#define CHRISTMASWREATHS_H_INCLUDED

#include "../scenes/TileMap.h"

// 聖誕節版本：場地外圈的牆上，每隔一段掛一個聖誕花圈（圖是 Gemini 畫的），會輕輕左右擺。
// 用地圖座標畫，所以會跟著鏡頭動，要在 camera.begin_draw() 和 end_draw() 中間呼叫
class ChristmasWreaths
{
public:
	void draw(const TileMap &map) const;
private:
	void draw_row(double from, double to, double fixed, bool horizontal, double time) const; // 畫一整排
};

#endif
