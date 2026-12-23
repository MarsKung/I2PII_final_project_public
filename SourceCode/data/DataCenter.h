#ifndef DATACENTER_H_INCLUDED
#define DATACENTER_H_INCLUDED

#include <allegro5/keycodes.h>
#include "../shapes/Point.h"

// 放大家都會用到的資料：視窗大小、FPS、鍵盤和滑鼠的狀態
class DataCenter
{
public:
	static DataCenter *get_instance() {
		static DataCenter DC;
		return &DC;
	}
	static constexpr int MOUSE_BUTTON_MAX = 8;
public:
	double FPS;
	// 遊戲畫面的大小（不是視窗的大小）。高度固定 640；寬度照視窗比例變，最少 960（Game::update_view_size）
	int window_width, window_height;
	static constexpr int min_window_width = 960;

	bool key_state[ALLEGRO_KEY_MAX];    // 現在有沒有按著
	bool key_pressed[ALLEGRO_KEY_MAX];  // 這個 frame 才剛按下去（一直按著不算）
	Point mouse;
	bool mouse_state[MOUSE_BUTTON_MAX]; // 1 是左鍵，2 是右鍵
	bool mouse_pressed[MOUSE_BUTTON_MAX];
public:
	void clear_pressed(); // 每個 frame 最後呼叫
	void clear_input();   // 全部當作沒按
private:
	DataCenter();
};

#endif
