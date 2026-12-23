#ifndef CAMERA_H_INCLUDED
#define CAMERA_H_INCLUDED

#include <allegro5/allegro.h>
#include "../shapes/Point.h"

// 鏡頭。(x, y) 是畫面左上角對應到地圖上的位置
class Camera
{
public:
	Camera(double view_width, double view_height);
	void follow(const Point &target, double map_width, double map_height); // 讓 target 在畫面中間
	// 畫面寬度會跟著視窗變，所以每個 frame 都要更新
	void set_view_size(double width, double height) {
		view_width = width;
		view_height = height;
	}
	Point to_world(const Point &screen) const; // 螢幕座標 -> 地圖座標
	bool is_visible(const Point &world, double margin) const; // 有沒有在畫面裡（往外多算 margin）
	void begin_draw() const; // 這之後畫的東西用地圖座標
	void end_draw() const;   // 這之後畫的東西用螢幕座標
	// 晃 seconds 秒，strength 是幾倍的幅度。正在大晃時，小晃不會把它縮短
	void shake(double seconds, double strength = 1) {
		if(seconds > shake_timer) {
			shake_timer = seconds;
			shake_strength = strength;
		}
	}
	// 以 focus（地圖座標）為中心放大 zoom 倍，1 是正常。魔王變身時鏡頭推近用
	void set_zoom(double zoom, const Point &focus) {
		this->zoom = zoom;
		zoom_focus = focus;
	}
	void update_shake();     // 每個 frame 呼叫一次
	// 小地圖要畫出鏡頭看到的範圍
	double get_x() const { return x; }
	double get_y() const { return y; }
	double get_view_width() const { return view_width; }
	double get_view_height() const { return view_height; }
private:
	double x, y;
	double view_width, view_height;
	double shake_timer; // 大於 0 時畫面會晃
	double shake_strength;
	double zoom;
	Point zoom_focus;
	mutable ALLEGRO_TRANSFORM screen_transform; // begin_draw 之前的 transform（整個畫面的放大），end_draw 換回來
};

#endif
