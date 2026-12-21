#include "BossScene.h"
#include <cmath>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/AudioCenter.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"

namespace BossSceneSetting {
	constexpr double zone_radius = 60;
	constexpr double zone_delay = 1.2; // 出現之後幾秒爆炸
	constexpr int zone_damage = 20;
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

// 魔王倒下後，牠叫出來的狼和還在飛的火球一起消失。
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

	for(const Point &p : boss->take_fire_zones()) fire_zones.push_back({p, BossSceneSetting::zone_delay});
	for(size_t i = 0; i < fire_zones.size(); ) {
		fire_zones[i].timer -= dt;
		if(fire_zones[i].timer > 0) {
			++i;
			continue;
		}
		if(Point::dist(fire_zones[i].center, hero.get_position()) <= BossSceneSetting::zone_radius)
			hero.take_damage(BossSceneSetting::zone_damage);
		explosions.push_back({fire_zones[i].center, BossSceneSetting::zone_radius, 0.25});
		fire_zones.erase(fire_zones.begin() + i);
	}
}

void
BossScene::on_enemy_killed(const Enemy &enemy) {
	if(&enemy != boss) return;
	boss = nullptr;
	fire_zones.clear();
	portal.open();
}

void
BossScene::update_hud() {
	hud.set_text(config.name, boss ? "打倒灰燼之心" : "走進傳送門");
	hud.set_hotbar_enabled(turrets.size() < 3);
	if(boss) boss_bar.set_value(boss->get_hp(), boss->get_max_hp());
}

// 火圈：外圈是範圍，裡面的紅色越來越大，滿了就爆炸
void
BossScene::draw_world_extra() {
	for(const FireZone &zone : fire_zones) {
		double rate = 1 - zone.timer / BossSceneSetting::zone_delay;
		double x = zone.center.x, y = zone.center.y, r = BossSceneSetting::zone_radius;
		al_draw_filled_circle(x, y, r * rate, al_map_rgba(160, 30, 10, 110));
		al_draw_circle(x, y, r, al_map_rgb(255, 80, 40), 3);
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
	al_use_transform(&t);
	ALLEGRO_FONT *font = FC->noto_sans[FontSize::TITLE];
	al_draw_text(font, al_map_rgba_f(0, 0, 0, 0.8f * alpha), 4, 4, ALLEGRO_ALIGN_CENTRE, "灰燼之心狂暴了！");
	al_draw_text(font, al_map_rgba_f(alpha, 0.45f * alpha, 0.1f * alpha, alpha), 0, 0, ALLEGRO_ALIGN_CENTRE, "灰燼之心狂暴了！");
	al_use_transform(&old);
	al_draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgba_f(alpha, alpha, alpha, alpha), w / 2, 300,
		ALLEGRO_ALIGN_CENTRE, "小心地上的火圈！");
}
