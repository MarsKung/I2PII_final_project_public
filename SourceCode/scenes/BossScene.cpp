#include "BossScene.h"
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
	// 變身演出
	constexpr double rage_show_time = 2.2; // 整段演出幾秒
	constexpr double flash_time = 0.5;     // 一開始畫面閃白幾秒
	constexpr double shake_time = 0.9;
	constexpr double wave_radius = 420;    // 衝擊波最後擴散到多大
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
	BattleScene::update();
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	rage_time += dt;
	if(rage_timer > 0) rage_timer -= dt;
	if(!boss && !cleaned_up) update_after_boss();
}

// 血量剛掉到一半：畫面閃白、大震動、衝擊波和大字
void
BossScene::start_rage() {
	raged = true;
	rage_timer = BossSceneSetting::rage_show_time;
	camera.shake(BossSceneSetting::shake_time);
	AudioCenter::get_instance()->play_sound("explosion");
}

// 魔王倒下後，牠叫出來的狼和還在飛的考卷一起消失。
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

	// 狼從魔王旁邊出來，用 move 才不會跑到牆裡面
	int summons = boss->take_summons();
	for(int i = 0; i < summons; ++i) {
		double angle = 2 * ALLEGRO_PI * i / summons;
		auto wolf = Enemy::create("wolf", boss->get_position());
		wolf->move(std::cos(angle) * BossSceneSetting::summon_distance, std::sin(angle) * BossSceneSetting::summon_distance, map);
		enemies.push_back(std::move(wolf));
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
	double w = al_get_bitmap_width(computer), h = al_get_bitmap_height(computer);
	for(const ComputerDrop &drop : computer_drops) {
		double rate = 1 - drop.timer / BossSceneSetting::drop_delay; // 0 剛出現，1 砸到地上
		double x = drop.center.x, y = drop.center.y, r = BossSceneSetting::drop_radius;
		al_draw_filled_circle(x, y, r * rate, al_map_rgba(120, 20, 10, 110));
		al_draw_circle(x, y, r, al_map_rgb(255, 80, 40), 3);
		// 高度照 1 - rate² 變化，一開始掉得慢、後來越來越快，像真的往下掉
		double height = BossSceneSetting::drop_height * (1 - rate * rate);
		double angle = (1 - rate) * 2.5; // 邊掉邊轉，落地時剛好轉正
		al_draw_rotated_bitmap(computer, w / 2, h / 2, x, y - h / 2 - height, angle, 0);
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

	// 變身時從魔王身上往外擴散的三圈衝擊波
	if(rage_timer > 0) {
		double passed = BossSceneSetting::rage_show_time - rage_timer;
		for(int i = 0; i < 3; ++i) {
			double t = passed - i * 0.18;
			if(t < 0 || t > 1) continue;
			float a = static_cast<float>(1 - t);
			al_draw_circle(pos.x, pos.y - 20, BossSceneSetting::wave_radius * t,
				al_map_rgba_f(a, 0.5f * a, 0.15f * a, a), 6 * a + 1);
		}
	}
}

void
BossScene::draw_screen_extra() {
	if(boss) boss_bar.draw();
	if(rage_timer <= 0) return;

	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	double passed = BossSceneSetting::rage_show_time - rage_timer;
	double w = DC->window_width, h = DC->window_height;

	// 一開始畫面閃一下白光，再慢慢退成橘紅色
	if(passed < BossSceneSetting::flash_time) {
		float a = static_cast<float>(0.85 * (1 - passed / BossSceneSetting::flash_time));
		al_draw_filled_rectangle(0, 0, w, h, al_map_rgba_f(a, 0.9f * a, 0.8f * a, a));
	} else {
		float a = static_cast<float>(0.25 * rage_timer / BossSceneSetting::rage_show_time);
		al_draw_filled_rectangle(0, 0, w, h, al_map_rgba_f(0.7f * a, 0.1f * a, 0, a));
	}

	// 大字：最後 0.5 秒淡出，出現時從大縮到正常大小
	float alpha = static_cast<float>(std::min(1.0, rage_timer / 0.5));
	double scale = passed < 0.25 ? 1.6 - 2.4 * passed : 1;
	ALLEGRO_TRANSFORM t, old = *al_get_current_transform();
	al_identity_transform(&t);
	al_scale_transform(&t, scale, scale);
	al_translate_transform(&t, w / 2, 200);
	al_compose_transform(&t, &old); // 疊在原本的 transform 後面，視窗放大時才會跟著放大
	al_use_transform(&t);
	ALLEGRO_FONT *font = FC->noto_sans[FontSize::TITLE];
	draw_text(font, al_map_rgba_f(0, 0, 0, 0.8f * alpha), 4, 4, ALLEGRO_ALIGN_CENTRE, "灰燼之心狂暴了！");
	draw_text(font, al_map_rgba_f(alpha, 0.45f * alpha, 0.1f * alpha, alpha), 0, 0, ALLEGRO_ALIGN_CENTRE, "灰燼之心狂暴了！");
	al_use_transform(&old);
	draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgba_f(alpha, alpha, alpha, alpha), w / 2, 300,
		ALLEGRO_ALIGN_CENTRE, "小心天上掉下來的電腦！");
}
