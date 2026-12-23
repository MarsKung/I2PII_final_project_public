#ifndef SNOWFALL_H_INCLUDED
#define SNOWFALL_H_INCLUDED

#include <vector>
#include "UIElement.h"

// 聖誕節版本：整個畫面在下雪。
// 雪花的位置在一塊「畫面大小、上下左右循環」的範圍裡，畫的時候扣掉鏡頭的位置再取餘數，
// 所以鏡頭移動時雪會往反方向退，看起來是固定在地圖上，不會跟著角色跑
class Snowfall : public UIElement
{
public:
	Snowfall();
	void update() override;
	void draw() override;
	void set_bottom(double bottom) { this->bottom = bottom; } // 雪只畫到這裡（遊戲中不蓋到下面的資訊列）
	void set_offset(double x, double y) { offset_x = x; offset_y = y; } // 鏡頭的位置，主選單是 (0, 0)
private:
	struct Flake {
		double x, y;
		double speed;  // 每秒往下掉幾 px
		double size;   // 半徑
		double phase;  // 左右擺動的起點，每片不一樣才不會一起擺
	};
	void reset(Flake &flake, bool anywhere); // 重新放一片雪花，anywhere 是 false 的話放在畫面最上面
	std::vector<Flake> flakes;
	double time;   // 給左右擺動用
	double bottom;
	double offset_x, offset_y;
};

#endif
