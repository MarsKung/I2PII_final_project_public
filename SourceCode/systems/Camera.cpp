#include "Camera.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro.h>

Camera::Camera(double view_width, double view_height) :
	x(0), y(0), view_width(view_width), view_height(view_height), shake_timer(0), shake_strength(1), zoom(1), zoom_focus(0, 0) {}

void
Camera::update_shake() {
	if(shake_timer > 0) shake_timer -= 1.0 / 60;
}

void
Camera::follow(const Point &target, double map_width, double map_height) {
	// 限制在地圖範圍內，走到邊緣時鏡頭就會停住
	x = std::max(0.0, std::min(target.x - view_width / 2, map_width - view_width));
	y = std::max(0.0, std::min(target.y - view_height / 2, map_height - view_height));
	// 地圖比畫面小的時候（例如寬螢幕上的村莊），把地圖放在畫面正中間，x 會是負的
	if(map_width < view_width) x = (map_width - view_width) / 2;
	if(map_height < view_height) y = (map_height - view_height) / 2;
}

Point
Camera::to_world(const Point &screen) const {
	return Point(screen.x + x, screen.y + y);
}

bool
Camera::is_visible(const Point &world, double margin) const {
	return world.x >= x - margin && world.x <= x + view_width + margin
		&& world.y >= y - margin && world.y <= y + view_height + margin;
}

// 把整個畫面往左上平移，這樣每個物件的 draw 都不用自己減鏡頭的位置
void
Camera::begin_draw() const {
	ALLEGRO_TRANSFORM t;
	al_identity_transform(&t);
	// 晃動：用 sin 和 cos 讓畫面左右上下來回移動幾 px
	int shake_x = 0, shake_y = 0;
	if(shake_timer > 0) {
		// 大晃的最後 0.4 秒慢慢變小，不會突然停住
		double power = 1 + (shake_strength - 1) * std::min(1.0, shake_timer / 0.4);
		shake_x = static_cast<int>(std::sin(shake_timer * 90) * 5 * power);
		shake_y = static_cast<int>(std::cos(shake_timer * 70) * 4 * power);
	}
	// 取整數，不然格子之間會出現細縫
	al_translate_transform(&t, -static_cast<int>(x) + shake_x, -static_cast<int>(y) + shake_y);
	if(zoom != 1) {
		// 先把 focus 移到原點，放大，再移回去，這樣 focus 的位置不會動
		double fx = zoom_focus.x - static_cast<int>(x), fy = zoom_focus.y - static_cast<int>(y);
		al_translate_transform(&t, -fx, -fy);
		al_scale_transform(&t, zoom, zoom);
		al_translate_transform(&t, fx, fy);
	}
	// 疊在原本的 transform 後面：先平移鏡頭，再照視窗大小放大
	screen_transform = *al_get_current_transform();
	al_compose_transform(&t, &screen_transform);
	al_use_transform(&t);
}

void
Camera::end_draw() const {
	al_use_transform(&screen_transform);
}
