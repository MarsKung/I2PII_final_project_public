#include "BossScene.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/AudioCenter.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/ImageCenter.h"

namespace BossSceneSetting {
	constexpr double drop_radius = 60;
	constexpr double drop_delay = 1.2; // 地上出現紅圈之後幾秒砸下來
	constexpr int drop_damage = 20;
	constexpr double drop_height = 360; // 電腦從多高的地方開始掉
	constexpr double drop_shake = 0.25; // 砸到地上時畫面晃幾秒
	constexpr double summon_distance = 70;
	// 變身演出（從 start_rage 開始算的秒數）
	constexpr double rage_show_time = 3.0;  // 整段演出幾秒（大字最後淡出）
	constexpr double freeze_time = 1.6;     // 前面這幾秒遊戲定格，只播演出
	constexpr double flash_time = 0.3;      // 一開始畫面閃白幾秒
	constexpr double shake_time = 1.3;
	constexpr double shake_strength = 3;    // 平常震動的幾倍
	constexpr double zoom = 1.35;           // 鏡頭推近幾倍
	constexpr double zoom_in_time = 0.3;    // 幾秒推近
	constexpr double zoom_out_start = 1.25; // 什麼時候開始拉回來（定格結束時剛好回到 1）
	constexpr double bar_height = 70;       // 上下黑邊多高
	constexpr double wave_radius = 520;     // 衝擊波最後擴散到多大
	constexpr int wave_count = 4;
	constexpr double wave_gap = 0.15;       // 每圈衝擊波隔幾秒
	constexpr double wave_time = 0.9;       // 每圈衝擊波擴散幾秒
	constexpr double title_time = 0.15;     // 大字什麼時候砸下來
	constexpr double subtitle_time = 0.7;   // 副標題什麼時候出現
}

namespace {
	// 0 到 1 之間的平滑曲線：一開始和最後都比較慢，用在鏡頭推近、黑邊滑進來
	double smooth(double t) {
		t = std::max(0.0, std::min(1.0, t));
		return t * t * (3 - 2 * t);
	}
}

BossScene::BossScene(Hero &hero) :
	BattleScene("./assets/stage/boss.txt", hero),
	boss(nullptr),
	cleaned_up(false),
	raged(false), rage_timer(0), rage_time(0),
	boss_bar("灰燼之心", 180, 14, 600, 22, al_map_rgb(220, 70, 30)) {
	auto new_boss = std::make_unique<BossHeart>(map.find('B'));
	boss = new_boss.get();
	enemies.push_back(std::move(new_boss));
	// BattleScene 的建構子呼叫 update_hud 時 BossScene 還沒建好，跑的是 BattleScene 的版本，所以這裡再叫一次
	update_hud();
}

void
BossScene::update() {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	if(is_rage_freezing()) {
		// 變身演出的前半段定格：主角、敵人、子彈都不動，只有鏡頭在晃
		camera.update_shake();
	} else {
		BattleScene::update();
	}
	rage_time += dt;
	if(rage_timer > 0) rage_timer -= dt;
	if(boss) camera.set_zoom(get_rage_zoom(), boss->get_position());
	else camera.set_zoom(1, Point(0, 0));
	if(!boss && !cleaned_up) update_after_boss();
}

// 血量剛掉到一半：定格、鏡頭推近、上下黑邊、閃白、大震動、衝擊波和大字
void
BossScene::start_rage() {
	raged = true;
	rage_timer = BossSceneSetting::rage_show_time;
	camera.shake(BossSceneSetting::shake_time, BossSceneSetting::shake_strength);
	// 衝擊波把還在飛的鍵盤和還沒砸下來的電腦都清掉，定格結束後不會馬上被打到
	for(auto &p : projectiles) {
		if(p->is_from_enemy()) p->destroy();
	}
	computer_drops.clear();
	AudioCenter::get_instance()->play_sound("explosion");
}

double
BossScene::get_rage_passed() const {
	return BossSceneSetting::rage_show_time - rage_timer;
}

bool
BossScene::is_rage_freezing() const {
	return rage_timer > 0 && get_rage_passed() < BossSceneSetting::freeze_time;
}

// 鏡頭推近的倍數：先推近、停一下、定格結束前拉回 1
double
BossScene::get_rage_zoom() const {
	using namespace BossSceneSetting;
	if(!is_rage_freezing()) return 1;
	double passed = get_rage_passed();
	double rate = passed < zoom_out_start
		? smooth(passed / zoom_in_time)
		: 1 - smooth((passed - zoom_out_start) / (freeze_time - zoom_out_start));
	return 1 + (zoom - 1) * rate;
}

// 魔王倒下後，牠叫出來的狼和還在飛的鍵盤一起消失。
// 不能在 on_enemy_killed 裡做，因為那時候 remove_dead 還在跑 enemies 的迴圈
void
BossScene::update_after_boss() {
	enemies.clear();
	for(auto &p : projectiles) {
		if(p->is_from_enemy()) p->destroy();
	}
	cleaned_up = true;
}

void
BossScene::update_stage() {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	if(!boss) return;
	if(!raged && boss->is_angry()) start_rage();

	// 作弊學生從魔王旁邊出來，用 move 才不會跑到牆裡面
	int summons = boss->take_summons();
	for(int i = 0; i < summons; ++i) {
		double angle = 2 * ALLEGRO_PI * i / summons;
		auto student = Enemy::create("student", boss->get_position());
		student->move(std::cos(angle) * BossSceneSetting::summon_distance, std::sin(angle) * BossSceneSetting::summon_distance, map);
		enemies.push_back(std::move(student));
	}

	for(const Point &p : boss->take_computer_drops()) computer_drops.push_back({p, BossSceneSetting::drop_delay});
	bool smashed = false;
	for(size_t i = 0; i < computer_drops.size(); ) {
		computer_drops[i].timer -= dt;
		if(computer_drops[i].timer > 0) {
			++i;
			continue;
		}
		if(Point::dist(computer_drops[i].center, hero.get_position()) <= BossSceneSetting::drop_radius)
			hero.take_damage(BossSceneSetting::drop_damage);
		explosions.push_back({computer_drops[i].center, BossSceneSetting::drop_radius, 0.25});
		computer_drops.erase(computer_drops.begin() + i);
		smashed = true;
	}
	// 同一個 frame 砸下好幾台，音效和震動只要一次
	if(smashed) {
		camera.shake(BossSceneSetting::drop_shake);
		AudioCenter::get_instance()->play_sound("explosion");
	}
}

void
BossScene::on_enemy_killed(const Enemy &enemy) {
	if(&enemy != boss) return;
	boss = nullptr;
	computer_drops.clear();
	portal.open();
}

void
BossScene::update_hud() {
	hud.set_text(config.name, boss ? "打倒灰燼之心" : "走進傳送門");
	hud.set_hotbar_enabled(turrets.size() < 3);
	if(boss) boss_bar.set_value(boss->get_hp(), boss->get_max_hp());
}

// 砸電腦：地上的紅圈是範圍，裡面的影子越來越大，電腦從上面越掉越快，掉到地上就砸下去
void
BossScene::draw_world_extra() {
	ALLEGRO_BITMAP *computer = ImageCenter::get_instance()->get("./assets/image/boss_computer.png");
	double h = image_height(computer);
	for(const ComputerDrop &drop : computer_drops) {
		double rate = 1 - drop.timer / BossSceneSetting::drop_delay; // 0 剛出現，1 砸到地上
		double x = drop.center.x, y = drop.center.y, r = BossSceneSetting::drop_radius;
		al_draw_filled_circle(x, y, r * rate, al_map_rgba(120, 20, 10, 110));
		al_draw_circle(x, y, r, al_map_rgb(255, 80, 40), 3);
		// 高度照 1 - rate² 變化，一開始掉得慢、後來越來越快，像真的往下掉
		double height = BossSceneSetting::drop_height * (1 - rate * rate);
		double angle = (1 - rate) * 2.5; // 邊掉邊轉，落地時剛好轉正
		draw_rotated_image(computer, al_map_rgb(255, 255, 255), x, y - h / 2 - height, 1, 1, angle);
	}
	if(!boss) return;
	Point pos = boss->get_position();

	// 第二階段：魔王身上有一圈忽大忽小的火焰光環
	if(boss->is_angry()) {
		float pulse = 0.5f + 0.5f * std::sin(rage_time * 8);
		double r = 46 + 6 * pulse;
		float a = 0.35f + 0.25f * pulse;
		al_draw_circle(pos.x, pos.y - 20, r, al_map_rgba_f(a, 0.35f * a, 0.05f * a, a), 4);
		al_draw_circle(pos.x, pos.y - 20, r + 8, al_map_rgba_f(0.6f * a, 0.15f * a, 0, 0.6f * a), 2);
	}

	if(rage_timer <= 0) return;
	using namespace BossSceneSetting;
	double passed = get_rage_passed();

	// 定格的時候魔王周圍有兩圈忽大忽小的火光（只畫圈，不蓋住魔王的臉）
	if(is_rage_freezing()) {
		float glow = static_cast<float>(1 - passed / freeze_time);
		double r = 62 + 8 * std::sin(passed * 30);
		al_draw_circle(pos.x, pos.y - 20, r, al_map_rgba_f(glow, 0.5f * glow, 0.1f * glow, glow), 10);
		al_draw_circle(pos.x, pos.y - 20, r + 14, al_map_rgba_f(0.6f * glow, 0.15f * glow, 0, 0.6f * glow), 6);
	}

	// 從魔王身上往外擴散的衝擊波：越外面越淡、越細
	for(int i = 0; i < wave_count; ++i) {
		double t = (passed - i * wave_gap) / wave_time;
		if(t < 0 || t > 1) continue;
		float a = static_cast<float>(1 - t);
		double r = wave_radius * smooth(t);
		al_draw_filled_circle(pos.x, pos.y - 20, r, al_map_rgba_f(0.15f * a, 0.05f * a, 0, 0.15f * a));
		al_draw_circle(pos.x, pos.y - 20, r, al_map_rgba_f(a, 0.55f * a, 0.15f * a, a), 16 * a + 2);
	}
}

void
BossScene::draw_screen_extra() {
	boss_bar.set_x((DataCenter::get_instance()->window_width - boss_bar.get_width()) / 2); // 放在畫面正中間
	if(rage_timer <= 0) {
		if(boss) boss_bar.draw();
		return;
	}
	using namespace BossSceneSetting;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	double passed = get_rage_passed();
	double w = DC->window_width, h = DC->window_height;

	// 一開始畫面閃一下很亮的白光，之後整個畫面帶一層紅色，演出結束前慢慢退掉
	if(passed < flash_time) {
		float a = static_cast<float>(0.95 * (1 - passed / flash_time));
		al_draw_filled_rectangle(0, 0, w, h, al_map_rgba_f(a, 0.95f * a, 0.85f * a, a));
	} else {
		float a = static_cast<float>(0.3 * std::min(1.0, rage_timer / (rage_show_time - freeze_time)));
		al_draw_filled_rectangle(0, 0, w, h, al_map_rgba_f(0.7f * a, 0.05f * a, 0, a));
	}

	// 上下的黑邊：定格開始時滑進來，定格結束時滑出去，看起來像過場動畫
	double bar = bar_height * std::min(smooth(passed / 0.25), smooth((freeze_time - passed) / 0.25));
	if(bar > 0) {
		al_draw_filled_rectangle(0, 0, w, bar, al_map_rgb(0, 0, 0));
		al_draw_filled_rectangle(0, h - bar, w, h, al_map_rgb(0, 0, 0));
	}
	if(boss) boss_bar.draw(); // 血條畫在黑邊上面，看得到魔王剛好剩一半

	// 大字：從很大砸下來，定格時微微抖動，最後 0.5 秒淡出
	if(passed < title_time) return;
	double since = passed - title_time;
	float alpha = static_cast<float>(std::min(1.0, rage_timer / 0.5));
	double scale = since < 0.2 ? 1.9 - 4.5 * since : 1;
	double jitter_x = 0, jitter_y = 0;
	if(is_rage_freezing()) {
		jitter_x = std::sin(passed * 83) * 3;
		jitter_y = std::cos(passed * 67) * 3;
	}
	ALLEGRO_TRANSFORM t, old = *al_get_current_transform();
	al_identity_transform(&t);
	al_scale_transform(&t, scale, scale);
	al_translate_transform(&t, w / 2 + jitter_x, 295 + jitter_y); // 在魔王和主角中間，不蓋住魔王
	al_compose_transform(&t, &old); // 疊在原本的 transform 後面，視窗放大時才會跟著放大
	al_use_transform(&t);
	ALLEGRO_FONT *font = FC->noto_sans[FontSize::TITLE];
	draw_text(font, al_map_rgba_f(0, 0, 0, 0.85f * alpha), 5, 5, ALLEGRO_ALIGN_CENTRE, "灰燼之心狂暴了！");
	draw_text(font, al_map_rgba_f(alpha, 0.4f * alpha, 0.08f * alpha, alpha), 0, 0, ALLEGRO_ALIGN_CENTRE, "灰燼之心狂暴了！");
	al_use_transform(&old);

	// 副標題晚一點才出現
	if(passed < subtitle_time) return;
	float sub = static_cast<float>(alpha * std::min(1.0, (passed - subtitle_time) / 0.2));
	draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgba_f(0, 0, 0, 0.8f * sub), w / 2 + 2, 402,
		ALLEGRO_ALIGN_CENTRE, "小心天上掉下來的電腦！");
	draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgba_f(sub, sub, sub, sub), w / 2, 400,
		ALLEGRO_ALIGN_CENTRE, "小心天上掉下來的電腦！");
}
