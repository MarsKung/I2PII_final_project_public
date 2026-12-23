#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <allegro5/allegro.h>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "characters/Hero.h"
#include "scenes/Scene.h"
#include "ui/Button.h"
#include "ui/Snowfall.h"

// 整個遊戲的主體：建立視窗、跑主迴圈、切換狀態和場景
class Game
{
public:
	Game();
	~Game();
	void execute();
	bool update(); // 回傳 false 表示要關掉遊戲
	void draw();
	void draw_frame(); // 畫一個 frame 到現在的目標上，不翻頁（draw 會先呼叫它再翻頁）
private:
	enum class State {
		MENU,    // -> STORY, ABOUT, SETTINGS, 離開
		STORY,   // 開場劇情 -> PLAYING
		ABOUT,   // 第一頁：操作說明 -> ABOUT_2, MENU
		ABOUT_2, // 第二頁：遊戲簡介、製作人員、素材來源 -> ABOUT, CREDITS, MENU
		CREDITS, // 音樂來源 -> ABOUT_2
		SETTINGS, // -> MENU 或 PAUSE（從哪裡來就回哪裡）
		PLAYING, // -> PAUSE, CLEAR, LOSE, WIN
		PAUSE,   // -> PLAYING, SETTINGS, MENU
		CLEAR,   // -> PLAYING
		LOSE,    // -> PLAYING, MENU
		WIN      // -> MENU
	};
	void create_buttons();
	void handle_event(const ALLEGRO_EVENT &event);
	void update_playing();
	void update_cheats();
	void update_story();
	void show_message(const std::string &text);
	// 關卡順序：0 村莊、1 森林、2 村莊、3 洞窟、4 村莊、5 魔王房
	void change_stage(int next);         // 先淡出，全黑之後才呼叫 enter_stage
	void enter_stage(int next);
	void create_scene();
	void new_game();                     // 從頭開始
	void finish_fade();                  // 畫面全黑了，真的換場景
	void on_button(const std::string &text);
	void restart_stage();                // 這一區重來，主角回到剛進來的狀態
private:
	void draw_menu();
	void draw_about(int page); // page 是 0 或 1
	void draw_credits();
	void draw_settings();
	void draw_story();
	void update_music();
	void draw_popup(const char *title, const std::vector<std::string> &lines);
	std::vector<std::string> get_ending_lines() const;
	void draw_cheats();
	void draw_background(const char *path); // 主選單、劇情的背景圖，放大到蓋滿整個畫面
	void draw_snow(double snow_bottom); // 聖誕節版本：下雪
	// 視窗可以縮放：遊戲的高度固定是 640，寬度照視窗的比例變（最少 960），再等比例放大到視窗
	void update_view_size(); // 一開始和視窗大小改變時呼叫，算出 DataCenter 的 window_width
	void get_viewport(double &scale, double &left, double &top) const;
	double get_start_scale() const; // 一開始的視窗要開幾倍大
private:
	static constexpr int STAGE_COUNT = 6;
	static constexpr int STORY_PAGES = 2;
	static constexpr int BOSS_STAGE = 5;
	State state;
	bool running;
	int stage;
	std::unique_ptr<Hero> hero;
	std::unique_ptr<Hero> saved_hero; // 進入這一關時的主角，重來的時候用
	std::unique_ptr<Scene> scene;     // 裡面會用到 hero，所以要寫在 hero 後面（會先被刪掉）
	std::map<State, std::vector<Button>> buttons; // 每個狀態各自有哪些按鈕
	Snowfall snow;          // 聖誕節版本：下雪

	// 換場景時先淡出，全黑之後再做 fade_action
	enum class FadeAction { NONE, NEW_GAME, NEXT_STAGE, RESTART_STAGE };
	double fade;            // 0 是正常，1 是全黑
	FadeAction fade_action; // NONE 表示沒有在換場景
	int next_stage;         // NEXT_STAGE 要去哪一關

	// Demo 用的功能
	bool god_mode;
	int speed; // 一次更新幾個 frame
	State settings_back; // Settings 按 Back 要回到哪裡
	int story_page;      // 開場劇情的第幾頁
	double play_time; // 這一輪玩了幾秒，結局畫面用
	std::string message;  // 左上角的提示文字
	double message_timer; // 再顯示幾秒

	ALLEGRO_DISPLAY *display;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;
};

#endif
