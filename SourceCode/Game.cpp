#include "Game.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/AudioCenter.h"
#include "data/FontCenter.h"
#include "data/ImageCenter.h"
#include "scenes/BattleScene.h"
#include "scenes/BossScene.h"
#include "scenes/VillageScene.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>

#ifdef _WIN32
// Windows 的函式（在 user32 裡，g++ 預設就會連結）。只要這一個，所以不 include 整個 windows.h
extern "C" __declspec(dllimport) int __stdcall SetProcessDPIAware(void);
#endif

namespace GameSetting {
	constexpr double fade_time = 0.4; // 淡出和淡入各要幾秒
	constexpr int fast_speed = 3;
	constexpr int cheat_gold = 500;
	constexpr double message_time = 2; // 提示文字顯示幾秒
}

Game::Game() :
	state(State::MENU), running(true), stage(0), fade(0), fade_action(FadeAction::NONE), next_stage(0), god_mode(false), speed(1), settings_back(State::MENU), story_page(0), play_time(0), message_timer(0) {
	DataCenter *DC = DataCenter::get_instance();
	srand(time(nullptr));

#ifdef _WIN32
	// 告訴 Windows 我們自己會處理高解析度螢幕。
	// 沒有這行的話，螢幕縮放設成 200% 時 Windows 會把整個視窗硬拉大兩倍，畫面和字都會糊
	SetProcessDPIAware();
#endif
	GAME_ASSERT(al_init(), "failed to initialize allegro.");
	GAME_ASSERT(al_init_primitives_addon(), "failed to initialize primitives addon.");
	GAME_ASSERT(al_init_font_addon(), "failed to initialize font addon.");
	GAME_ASSERT(al_init_ttf_addon(), "failed to initialize ttf addon.");
	GAME_ASSERT(al_init_image_addon(), "failed to initialize image addon.");
	GAME_ASSERT(al_install_keyboard(), "failed to install keyboard.");
	GAME_ASSERT(al_install_mouse(), "failed to install mouse.");

	// 預設的視窗不能拉大、最大化按鈕也是灰的，要加上 ALLEGRO_RESIZABLE
	al_set_new_display_flags(ALLEGRO_WINDOWED | ALLEGRO_RESIZABLE);
	// 反鋸齒：圓形、斜線的邊緣比較平滑（顯示卡不支援就算了）
	al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
	al_set_new_display_option(ALLEGRO_SAMPLES, 4, ALLEGRO_SUGGEST);
	double scale = get_start_scale();
	display = al_create_display(static_cast<int>(DC->window_width * scale), static_cast<int>(DC->window_height * scale));
	GAME_ASSERT(display != nullptr, "failed to create display.");
	timer = al_create_timer(1.0 / DC->FPS);
	GAME_ASSERT(timer != nullptr, "failed to create timer.");
	event_queue = al_create_event_queue();
	GAME_ASSERT(event_queue != nullptr, "failed to create event queue.");

	al_set_window_title(display, "餘燼守望者");
	al_register_event_source(event_queue, al_get_display_event_source(display));
	al_register_event_source(event_queue, al_get_keyboard_event_source());
	al_register_event_source(event_queue, al_get_mouse_event_source());
	al_register_event_source(event_queue, al_get_timer_event_source(timer));

	update_view_size(); // 算出畫面寬度，順便建立按鈕
	double left, top;
	get_viewport(scale, left, top);
	FontCenter::get_instance()->init(scale);
	AudioCenter::get_instance()->init();
	al_start_timer(timer);
}

Game::~Game() {
	al_destroy_timer(timer);
	al_destroy_event_queue(event_queue);
	al_destroy_display(display);
}

void
Game::create_buttons() {
	DataCenter *DC = DataCenter::get_instance();
	double x = DC->window_width / 2.0;

	buttons[State::MENU].emplace_back("Start", x, 300);
	buttons[State::MENU].emplace_back("About", x, 365);
	buttons[State::MENU].emplace_back("Settings", x, 430);
	buttons[State::MENU].emplace_back("Exit", x, 495);

	// 音量的按鈕，每按一次加減 10%
	buttons[State::SETTINGS].emplace_back("音樂 -", x - 100, 280, 140);
	buttons[State::SETTINGS].emplace_back("音樂 +", x + 100, 280, 140);
	buttons[State::SETTINGS].emplace_back("音效 -", x - 100, 420, 140);
	buttons[State::SETTINGS].emplace_back("音效 +", x + 100, 420, 140);
	buttons[State::SETTINGS].emplace_back("Back", x, 540);

	buttons[State::ABOUT].emplace_back("下一頁", x - 130, 580);
	buttons[State::ABOUT].emplace_back("Back to Menu", x + 130, 580);

	buttons[State::ABOUT_2].emplace_back("上一頁", x - 250, 580, 200);
	buttons[State::ABOUT_2].emplace_back("音樂來源", x, 580, 200);
	buttons[State::ABOUT_2].emplace_back("Back to Menu", x + 250, 580, 200);

	buttons[State::CREDITS].emplace_back("Back to About", x, 590);

	buttons[State::PAUSE].emplace_back("Resume", x, 300);
	buttons[State::PAUSE].emplace_back("Restart", x, 365);
	buttons[State::PAUSE].emplace_back("Settings", x, 430);
	buttons[State::PAUSE].emplace_back("Back to Menu", x, 495);

	buttons[State::CLEAR].emplace_back("回到村莊", x, 420);

	buttons[State::LOSE].emplace_back("Restart", x, 400);
	buttons[State::LOSE].emplace_back("Back to Menu", x, 470);

	buttons[State::WIN].emplace_back("Back to Menu", x, 470);
}

// 按下按鈕之後要做的事
void
Game::on_button(const std::string &text) {
	AudioCenter *AC = AudioCenter::get_instance();
	AC->play_sound("click");
	if(text == "Start") {
		state = State::STORY;
		story_page = 0;
	}
	else if(text == "About" || text == "上一頁") state = State::ABOUT;
	else if(text == "下一頁" || text == "Back to About") state = State::ABOUT_2;
	else if(text == "音樂來源") state = State::CREDITS;
	else if(text == "Exit") running = false;
	else if(text == "Back to Menu") state = State::MENU;
	else if(text == "Resume") state = State::PLAYING;
	else if(text == "Settings") {
		settings_back = state;
		state = State::SETTINGS;
	}
	else if(text == "Back") state = settings_back;
	else if(text == "音樂 -") AC->set_music_volume(AC->get_music_volume() - 0.1);
	else if(text == "音樂 +") AC->set_music_volume(AC->get_music_volume() + 0.1);
	else if(text == "音效 -") AC->set_sound_volume(AC->get_sound_volume() - 0.1);
	else if(text == "音效 +") AC->set_sound_volume(AC->get_sound_volume() + 0.1);
	else if(text == "回到村莊") change_stage(stage + 1);
	else if(text == "Restart") {
		// 暫停選單的 Restart 是這一區重來，Game Over 的 Restart 是從頭開始
		if(state == State::PAUSE) restart_stage();
		else new_game();
	}
}

// 下面三個都是先開始淡出，等畫面全黑才在 finish_fade 真的換場景
void
Game::new_game() {
	fade_action = FadeAction::NEW_GAME;
}

void
Game::change_stage(int next) {
	fade_action = FadeAction::NEXT_STAGE;
	next_stage = next;
}

void
Game::restart_stage() {
	fade_action = FadeAction::RESTART_STAGE;
}

void
Game::finish_fade() {
	switch(fade_action) {
		case FadeAction::NEW_GAME:
			scene = nullptr; // scene 裡面有舊的 hero，要先刪掉
			hero = std::make_unique<Hero>();
			play_time = 0;
			enter_stage(0);
			break;
		case FadeAction::NEXT_STAGE:
			enter_stage(next_stage);
			break;
		case FadeAction::RESTART_STAGE:
			scene = nullptr;
			hero = std::make_unique<Hero>(*saved_hero); // 用進來這一關時存的主角
			create_scene();
			break;
		case FadeAction::NONE:
			break;
	}
	fade_action = FadeAction::NONE;
}

void
Game::enter_stage(int next) {
	stage = next;
	saved_hero = std::make_unique<Hero>(*hero);
	create_scene();
}

void
Game::create_scene() {
	hero->set_god_mode(god_mode);
	switch(stage) {
		case 1: scene = std::make_unique<BattleScene>("./assets/stage/forest.txt", *hero); break;
		case 3: scene = std::make_unique<BattleScene>("./assets/stage/cave.txt", *hero); break;
		case BOSS_STAGE: scene = std::make_unique<BossScene>(*hero); break;
		default: scene = std::make_unique<VillageScene>(*hero, stage / 2); break; // 0、2、4 都是村莊
	}
	state = State::PLAYING;
}

void
Game::execute() {
	while(running) {
		ALLEGRO_EVENT event;
		al_wait_for_event(event_queue, &event);
		handle_event(event);
		if(event.type == ALLEGRO_EVENT_TIMER) {
			for(int i = 0; i < speed && running; ++i) running = update();
			// 事件都處理完才畫，電腦比較慢時事件才不會越積越多
			if(al_is_event_queue_empty(event_queue)) draw();
		}
	}
}

// 把鍵盤滑鼠的狀態記到 DataCenter，其他類別再去讀
void
Game::handle_event(const ALLEGRO_EVENT &event) {
	DataCenter *DC = DataCenter::get_instance();
	switch(event.type) {
		case ALLEGRO_EVENT_DISPLAY_CLOSE:
			running = false;
			break;
		case ALLEGRO_EVENT_DISPLAY_RESIZE:
		{
			al_acknowledge_resize(display); // 告訴 Allegro 視窗大小變了，不然畫面不會跟著變
			update_view_size();
			double scale, left, top;
			get_viewport(scale, left, top);
			FontCenter::get_instance()->set_scale(scale); // 字型照新的大小重新載入
			break;
		}
		case ALLEGRO_EVENT_DISPLAY_SWITCH_OUT:
			// 切到別的視窗時收不到放開按鍵的事件，所以直接清掉
			DC->clear_input();
			break;
		case ALLEGRO_EVENT_KEY_DOWN:
			DC->key_state[event.keyboard.keycode] = true;
			DC->key_pressed[event.keyboard.keycode] = true;
			break;
		case ALLEGRO_EVENT_KEY_UP:
			DC->key_state[event.keyboard.keycode] = false;
			break;
		case ALLEGRO_EVENT_MOUSE_AXES: {
			// 視窗放大後，滑鼠的位置要換回遊戲畫面（window_width × 640）裡的座標，按鈕和瞄準才會對
			double scale, left, top;
			get_viewport(scale, left, top);
			DC->mouse = Point((event.mouse.x - left) / scale, (event.mouse.y - top) / scale);
			break;
		}
		case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
			if(event.mouse.button < DataCenter::MOUSE_BUTTON_MAX) {
				DC->mouse_state[event.mouse.button] = true;
				DC->mouse_pressed[event.mouse.button] = true;
			}
			break;
		case ALLEGRO_EVENT_MOUSE_BUTTON_UP:
			if(event.mouse.button < DataCenter::MOUSE_BUTTON_MAX)
				DC->mouse_state[event.mouse.button] = false;
			break;
	}
}

bool
Game::update() {
	DataCenter *DC = DataCenter::get_instance();
	double fade_step = 1.0 / DC->FPS / GameSetting::fade_time;
	snow.update(); // 聖誕節版本：一直在下雪

	if(fade_action != FadeAction::NONE) {
		// 淡出中，其他東西都先停住
		fade += fade_step;
		if(fade >= 1) {
			fade = 1;
			finish_fade();
		}
	} else {
		fade = std::max(0.0, fade - fade_step);
		update_cheats();
		if(state == State::STORY) {
			update_story();
		} else if(state == State::PLAYING) {
			update_playing();
		} else if(state == State::PAUSE && (DC->key_pressed[ALLEGRO_KEY_P] || DC->key_pressed[ALLEGRO_KEY_ESCAPE])) {
			state = State::PLAYING;
		} else {
			for(Button &button : buttons[state]) {
				button.update();
				if(button.is_clicked()) {
					on_button(button.get_text()); // 這裡會改變 state，所以要馬上離開迴圈
					DC->mouse_state[1] = false; // 不然主角一進場就會射出一發
					break;
				}
			}
		}
	}

	update_music();
	DC->clear_pressed();
	return running;
}

// 按 E、Enter 或左鍵換下一頁，空白鍵直接跳過，最後一頁看完就開始遊戲
void
Game::update_story() {
	DataCenter *DC = DataCenter::get_instance();
	if(DC->key_pressed[ALLEGRO_KEY_SPACE]) {
		new_game();
		return;
	}
	if(DC->key_pressed[ALLEGRO_KEY_E] || DC->key_pressed[ALLEGRO_KEY_ENTER] || DC->mouse_pressed[1]) {
		++story_page;
		if(story_page >= STORY_PAGES) new_game();
	}
}

void
Game::update_playing() {
	DataCenter *DC = DataCenter::get_instance();
	if(DC->key_pressed[ALLEGRO_KEY_P] || DC->key_pressed[ALLEGRO_KEY_ESCAPE]) {
		state = State::PAUSE;
		return;
	}
	scene->update();
	play_time += 1.0 / DC->FPS;
	if(scene->is_lost()) {
		state = State::LOSE;
	} else if(scene->is_finished()) {
		// 魔王房是最後一關，戰鬥區要先看結算，村莊直接去下一關
		if(stage == BOSS_STAGE) state = State::WIN;
		else if(scene->get_result().empty()) change_stage(stage + 1);
		else state = State::CLEAR;
	}
}

// Demo 時間很短，所以準備這些功能。
// 有些筆電的 F1～F5 會變成調音量之類的快捷鍵，所以 7、8、9、0、6 也可以用
void
Game::update_cheats() {
	DataCenter *DC = DataCenter::get_instance();
	message_timer -= 1.0 / DC->FPS;
	if(DC->key_pressed[ALLEGRO_KEY_F1] || DC->key_pressed[ALLEGRO_KEY_7]) {
		god_mode = !god_mode;
		if(hero) hero->set_god_mode(god_mode);
	}
	if(DC->key_pressed[ALLEGRO_KEY_F2] || DC->key_pressed[ALLEGRO_KEY_8])
		speed = speed == 1 ? GameSetting::fast_speed : 1;

	// 跳關和加金幣只有在玩的時候可以用，倒下之後也不行，不然會帶著 0 滴血進到下一關
	if(state != State::PLAYING || hero->is_dead()) return;
	if(DC->key_pressed[ALLEGRO_KEY_F3] || DC->key_pressed[ALLEGRO_KEY_9]) {
		if(stage + 1 < STAGE_COUNT) change_stage(stage + 1);
		else show_message("已經是最後一關了");
	}
	if(DC->key_pressed[ALLEGRO_KEY_F5] || DC->key_pressed[ALLEGRO_KEY_6]) {
		if(scene->skip_time()) show_message("剩餘時間改成 10 秒");
		else show_message("這裡沒有時間限制");
	}
	if(DC->key_pressed[ALLEGRO_KEY_F4] || DC->key_pressed[ALLEGRO_KEY_0]) {
		// 只有村莊可以加，這樣戰鬥區的結算才是真的打到的數量
		bool in_village = stage % 2 == 0;
		if(in_village) {
			hero->add_cheat_gold(GameSetting::cheat_gold);
			show_message("金幣 +" + std::to_string(GameSetting::cheat_gold));
		} else {
			show_message("只有在村莊可以加金幣");
		}
	}
}

void
Game::show_message(const std::string &text) {
	message = text;
	message_timer = GameSetting::message_time;
}

void
Game::draw() {
	al_set_target_backbuffer(display);
	draw_frame();
	al_flip_display();
}

// 把這一個 frame 畫到現在的目標上（平常是視窗的 backbuffer），大小照視窗算
void
Game::draw_frame() {
	DataCenter *DC = DataCenter::get_instance();
	double scale, left, top;
	get_viewport(scale, left, top);
	int display_w = al_get_display_width(display), display_h = al_get_display_height(display);

	// 比例和視窗不合的地方塗黑（視窗比 3:2 還窄的時候上下會有）
	al_set_clipping_rectangle(0, 0, display_w, display_h);
	al_clear_to_color(al_map_rgb(0, 0, 0));
	// 之後只畫在遊戲區域；所有東西用 window_width × 640 的座標畫，transform 會把它放大到視窗的大小。
	// 直接用螢幕的解析度畫，不是畫好小張再拉大，所以圖和字都是清楚的
	al_set_clipping_rectangle(std::lround(left), std::lround(top),
		std::lround(DC->window_width * scale), std::lround(DC->window_height * scale));
	ALLEGRO_TRANSFORM screen_transform;
	al_identity_transform(&screen_transform);
	al_scale_transform(&screen_transform, scale, scale);
	al_translate_transform(&screen_transform, left, top);
	al_use_transform(&screen_transform);
	al_clear_to_color(al_map_rgb(24, 20, 28));
	switch(state) {
		case State::MENU: draw_menu(); break;
		case State::ABOUT: draw_about(0); break;
		case State::ABOUT_2: draw_about(1); break;
		case State::CREDITS: draw_credits(); break;
		case State::SETTINGS: draw_settings(); break;
		case State::STORY: draw_story(); break;
		case State::PLAYING:
			scene->draw();
			draw_snow(DC->window_height - Hud::HEIGHT); // 選單要蓋在雪上面，所以夾在中間畫
			scene->draw_menu();
			break;
		case State::PAUSE: draw_popup("PAUSE", {}); break;
		case State::CLEAR: draw_popup("過關！", scene->get_result()); break;
		case State::LOSE: draw_popup("GAME OVER", scene->get_result()); break;
		case State::WIN: draw_popup("灰燼之心被打倒了！", get_ending_lines()); break;
	}
	if(state != State::PLAYING) draw_snow(DC->window_height);
	for(Button &button : buttons[state]) button.draw();
	draw_cheats();
	if(fade > 0)
		al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, static_cast<int>(255 * fade)));
}

// 一開始的視窗開多大：照螢幕縮放（200% 就開兩倍大），但不能超出螢幕
double
Game::get_start_scale() const {
	DataCenter *DC = DataCenter::get_instance();
	double scale = al_get_monitor_dpi(0) / 96.0;
	ALLEGRO_MONITOR_INFO info;
	if(al_get_monitor_info(0, &info)) {
		// 留一些空間給工作列和視窗的標題列
		double fit = std::min((info.x2 - info.x1) * 0.9 / DC->window_width, (info.y2 - info.y1) * 0.85 / DC->window_height);
		scale = std::min(scale, fit);
	}
	return std::max(1.0, scale);
}

// 遊戲的高度固定是 640，寬度照視窗的比例算：16:9 的螢幕是 1138，16:10 是 1024，這樣左右就不會有黑邊。
// 比 3:2 還窄的視窗寬度維持 960，改成上下留黑邊。
// 按鈕的位置是建立時算好的，寬度變了就重新建立一次
void
Game::update_view_size() {
	DataCenter *DC = DataCenter::get_instance();
	double w = al_get_display_width(display), h = al_get_display_height(display);
	int width = DataCenter::min_window_width;
	if(h > 0) width = std::max(width, static_cast<int>(std::ceil(w / h * DC->window_height)));
	if(width == DC->window_width && !buttons.empty()) return;
	DC->window_width = width;
	buttons.clear();
	create_buttons();
}

// 聖誕節版本：下雪，只下到 snow_bottom（遊戲中不蓋到資訊列）。
// 畫面上有遊戲場景的時候（遊戲中、暫停、結算），扣掉鏡頭的位置，雪才會固定在地圖上
void
Game::draw_snow(double snow_bottom) {
	bool on_scene = state == State::PLAYING || state == State::PAUSE || state == State::CLEAR
		|| state == State::LOSE || state == State::WIN || (state == State::SETTINGS && settings_back == State::PAUSE);
	if(scene && on_scene) snow.set_offset(scene->get_camera().get_x(), scene->get_camera().get_y());
	else snow.set_offset(0, 0);
	snow.set_bottom(snow_bottom);
	snow.draw();
}

// 背景圖是 16:9 的，等比例放大到蓋滿整個畫面，超出畫面的部分本來就看不到
void
Game::draw_background(const char *path) {
	DataCenter *DC = DataCenter::get_instance();
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(path);
	double w = image_width(image), h = image_height(image);
	double scale = std::max(DC->window_width / w, DC->window_height / h);
	double draw_w = w * scale, draw_h = h * scale;
	al_draw_scaled_bitmap(image, 0, 0, al_get_bitmap_width(image), al_get_bitmap_height(image),
		(DC->window_width - draw_w) / 2, (DC->window_height - draw_h) / 2, draw_w, draw_h, 0);
}

// 算出遊戲畫面要放大幾倍、放在視窗的哪裡
void
Game::get_viewport(double &scale, double &left, double &top) const {
	DataCenter *DC = DataCenter::get_instance();
	double w = al_get_display_width(display), h = al_get_display_height(display);
	scale = std::min(w / DC->window_width, h / DC->window_height);
	if(scale <= 0) scale = 1; // 視窗被縮到最小時避免除以 0
	left = (w - DC->window_width * scale) / 2;
	top = (h - DC->window_height * scale) / 2;
}

void
Game::draw_menu() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	double x = DC->window_width / 2.0;
	draw_background("./assets/image/title_bg.png");
	// 先畫一層黑色的字當影子，標題比較清楚
	draw_text(FC->noto_sans[FontSize::TITLE], al_map_rgb(20, 10, 10), x + 4, 134, ALLEGRO_ALIGN_CENTRE, "餘燼守望者");
	draw_text(FC->noto_sans[FontSize::TITLE], al_map_rgb(255, 150, 60), x, 130, ALLEGRO_ALIGN_CENTRE, "餘燼守望者");
	// 中文輸入法會把 WASD 吃掉
	draw_text(
		FC->noto_sans[FontSize::MEDIUM], al_map_rgb(180, 180, 180),
		DC->window_width / 2.0, 560, ALLEGRO_ALIGN_CENTRE, "開始前請先切換成英文輸入法");
}

void
Game::draw_about(int page) {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	double x = DC->window_width / 2.0;
	// 第一頁是操作說明，第二頁是遊戲簡介和製作人員，空字串是空一行
	const std::vector<std::string> pages[2] = {
		{
			"WASD：移動",
			"滑鼠左鍵：朝游標射火焰彈（按住可以連射）",
			"滑鼠右鍵：往移動方向衝刺（要按著 WASD，冷卻 3 秒）",
			"1、2、3：放弓箭塔、火砲塔、毒霧塔",
			"Q：喝小紅藥水",
			"E：說話、開寶箱、進傳送門",
			"P 或 Esc：暫停",
			"",
			"開始前請先切換成英文輸入法"
		},
		{
			"火山噴發後，森林裡的動物都變成了怪物。",
			"在森林和洞窟各撐過三分鐘，找出背後的原因。",
			"撿綠色的經驗球可以升級，撿藍色的水晶可以回復能量。",
			"",
			"製作：林湘貿、龔振宇",
			"字型：Noto Sans TC（SIL Open Font License 1.1）",
			"圖片及音效：Google Gemini 生成",
			"音樂：公眾領域的管弦樂錄音及 Kevin MacLeod（按「音樂來源」看詳細資料）"
		}
	};
	const char *titles[2] = {"操作說明", "遊戲簡介"};
	draw_text(FC->noto_sans[FontSize::LARGE], al_map_rgb(255, 255, 255), x, 40, ALLEGRO_ALIGN_CENTRE, titles[page]);
	double y = 130;
	for(const std::string &line : pages[page]) {
		draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgb(230, 230, 230), x, y, ALLEGRO_ALIGN_CENTRE, line.c_str());
		y += 42;
	}
	draw_textf(FC->noto_sans[FontSize::SMALL], al_map_rgb(160, 160, 160), x, 530, ALLEGRO_ALIGN_CENTRE, "%d / 2", page + 1);
}

// 五首背景音樂的曲名、作曲家、演奏者、授權和來源（完整的網址寫在 CREDITS.md）
// 魔王房和結局的 Jingle Bells 是 CC BY 3.0，一定要標示 Kevin MacLeod，不能拿掉
void
Game::draw_credits() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	struct Track {
		const char *title, *detail, *url;
	};
	const Track tracks[] = {
		{"主選單：貝多芬《第五號交響曲》第四樂章",
			"演奏：Skidmore College Orchestra（Musopen）　授權：公眾領域",
			"https://commons.wikimedia.org/?curid=2993961"},
		{"村莊：葛利格《皮爾金》〈晨歌〉",
			"演奏：捷克國家交響樂團（Musopen Symphony Orchestra）　授權：公眾領域",
			"https://commons.wikimedia.org/?curid=22076989"},
		{"戰鬥：葛利格《皮爾金》〈山魔王的宮殿〉",
			"演奏：捷克國家交響樂團（Musopen Symphony Orchestra）　授權：公眾領域",
			"https://commons.wikimedia.org/?curid=22076988"},
		{"魔王：Jingle Bells (Calm)",
			"編曲及演奏：Kevin MacLeod（incompetech.com）　授權：CC BY 3.0",
			"https://commons.wikimedia.org/?curid=433370"},
		{"結局：Jingle Bells (90bpm)",
			"編曲及演奏：Kevin MacLeod（incompetech.com）　授權：CC BY 3.0",
			"https://commons.wikimedia.org/?curid=433371"}
	};
	double x = DC->window_width / 2.0, y = 92;
	draw_text(FC->noto_sans[FontSize::LARGE], al_map_rgb(255, 255, 255), x, 20, ALLEGRO_ALIGN_CENTRE, "音樂來源");
	for(const Track &t : tracks) {
		draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgb(255, 200, 120), x, y, ALLEGRO_ALIGN_CENTRE, t.title);
		draw_text(FC->noto_sans[FontSize::SMALL], al_map_rgb(225, 225, 225), x, y + 32, ALLEGRO_ALIGN_CENTRE, t.detail);
		draw_text(FC->noto_sans[FontSize::SMALL], al_map_rgb(150, 190, 255), x, y + 52, ALLEGRO_ALIGN_CENTRE, t.url);
		y += 90;
	}
	draw_text(FC->noto_sans[FontSize::SMALL], al_map_rgb(170, 170, 170), x, 534, ALLEGRO_ALIGN_CENTRE,
		"錄音來自 Wikimedia Commons、Musopen 和 incompetech.com，部分為截取的片段。完整資料見 CREDITS.md");
}

void
Game::draw_story() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const char *images[STORY_PAGES] = {"./assets/image/story1.png", "./assets/image/story2.png"};
	const char *lines[STORY_PAGES][2] = {
		{"那天夜裡，村莊旁邊的火山突然噴發。", "灰燼落滿了整片森林，裡面的動物一隻一隻變成了怪物。"},
		{"村裡的守望者決定出發。", "他要穿過灰燼森林和熔岩洞窟，找出藏在火山深處的灰燼之心。"}
	};
	int page = std::min(story_page, STORY_PAGES - 1); // 最後一頁看完後到換場景之前，繼續畫最後一頁
	double x = DC->window_width / 2.0;

	draw_background(images[page]);
	al_draw_filled_rectangle(0, 460, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 150));
	draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgb(245, 235, 220), x, 488, ALLEGRO_ALIGN_CENTRE, lines[page][0]);
	draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgb(245, 235, 220), x, 528, ALLEGRO_ALIGN_CENTRE, lines[page][1]);
	draw_text(FC->noto_sans[FontSize::SMALL], al_map_rgb(170, 170, 170), x, 600, ALLEGRO_ALIGN_CENTRE, "E 或左鍵：下一頁　　空白鍵：跳過");
}

void
Game::draw_settings() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	AudioCenter *AC = AudioCenter::get_instance();
	double x = DC->window_width / 2.0;
	ALLEGRO_COLOR white = al_map_rgb(240, 240, 240);
	// 四捨五入成整數的百分比，例如 0.6 顯示 60%
	int music = static_cast<int>(AC->get_music_volume() * 100 + 0.5);
	int sound = static_cast<int>(AC->get_sound_volume() * 100 + 0.5);
	// 從暫停進來就用遊戲畫面當背景，從主選單進來就用主選單的背景，上面再蓋一層黑色
	if(settings_back == State::PAUSE) scene->draw();
	else draw_background("./assets/image/title_bg.png");
	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 170));
	draw_text(FC->noto_sans[FontSize::LARGE], white, x, 100, ALLEGRO_ALIGN_CENTRE, "Settings");
	draw_textf(FC->noto_sans[FontSize::MEDIUM], white, x, 215, ALLEGRO_ALIGN_CENTRE, "音樂音量：%d%%", music);
	draw_textf(FC->noto_sans[FontSize::MEDIUM], white, x, 355, ALLEGRO_ALIGN_CENTRE, "音效音量：%d%%", sound);
}

// 看現在在哪個畫面、第幾關，決定放哪一首。換場景時畫面變黑，音樂也跟著變小聲
void
Game::update_music() {
	AudioCenter *AC = AudioCenter::get_instance();
	std::string name = "menu";
	bool in_game = state == State::PLAYING || state == State::PAUSE || state == State::CLEAR || state == State::LOSE
		|| (state == State::SETTINGS && settings_back == State::PAUSE);
	if(in_game) {
		if(stage == BOSS_STAGE) name = "boss";
		else if(stage % 2 == 1) name = "battle"; // 1 森林、3 洞窟
		else name = "village";
	}
	if(state == State::WIN) name = "ending";
	AC->play_music("./assets/music/" + name + ".ogg");
	AC->set_music_paused(state == State::PAUSE || (state == State::SETTINGS && settings_back == State::PAUSE));
	AC->set_fade(fade);
}

// 暫停、過關、失敗都是在遊戲畫面上蓋一層黑色再放標題
void
Game::draw_popup(const char *title, const std::vector<std::string> &lines) {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	double x = DC->window_width / 2.0;

	scene->draw();
	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 170));
	draw_text(FC->noto_sans[FontSize::LARGE], al_map_rgb(255, 255, 255), x, 130, ALLEGRO_ALIGN_CENTRE, title);
	double y = 220;
	for(const std::string &line : lines) {
		draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgb(230, 230, 230), x, y, ALLEGRO_ALIGN_CENTRE, line.c_str());
		y += 40;
	}
}

std::vector<std::string>
Game::get_ending_lines() const {
	int seconds = static_cast<int>(play_time);
	std::string second_text = (seconds % 60 < 10 ? "0" : "") + std::to_string(seconds % 60);
	return {
		"通關時間：" + std::to_string(seconds / 60) + ":" + second_text,
		"擊殺數：" + std::to_string(hero->get_total_kills()),
		"最高等級：" + std::to_string(hero->get_level()),
		"獲得金幣：" + std::to_string(hero->get_total_gold())
	};
}

// 有開的時候在左上角提醒
void
Game::draw_cheats() {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	std::string text;
	if(god_mode) text += "[無敵] ";
	if(speed > 1) text += "[加速] ";
	if(message_timer > 0) text += message;
	draw_text(font, al_map_rgb(255, 240, 90), 10, 44, 0, text.c_str()); // y 太小會蓋到魔王的血條
}
