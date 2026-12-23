#include "BattleScene.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/AudioCenter.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../shapes/Circle.h"

namespace BattleSetting {
	constexpr double first_spawn = 1.5;
	constexpr double spawn_interval = 6;      // 一開始幾秒出現一群
	constexpr double last_spawn_interval = 3; // 最後會加快到幾秒
	constexpr double death_delay = 1.2;
	constexpr size_t max_enemies = 15;
	constexpr double spawn_distance = 1000; // 出現的地方離主角最遠多少
	constexpr double group_radius = 90;
	constexpr size_t max_turrets = 3;
	constexpr double explosion_time = 0.25;
	constexpr int crystal_chance = 10; // 掉能量水晶的機率（%）
	constexpr int potion_chance = 2;   // 掉小紅藥水的機率（%）
	constexpr int crystal_energy = 20;
	constexpr int lava_damage = 5;
	constexpr double skip_to_time = 10; // Demo 用：按 F5 剩下幾秒
	constexpr double float_text_time = 0.9; // 飄起來的字顯示幾秒
	constexpr double shake_time = 0.2;       // 主角受傷時畫面晃幾秒
	constexpr int paper_slow_time = 2;       // 踩到考卷減速幾秒
}

BattleScene::BattleScene(const std::string &config_path, Hero &hero) :
	Scene(config_path, hero),
	time_left(config.time),
	spawn_timer(BattleSetting::first_spawn),
	lava_timer(0),
	death_timer(BattleSetting::death_delay),
	kill_count(0),
	start_exp(hero.get_total_exp()), start_gold(hero.get_gold()),
	minimap(map, hero, enemies, chests, portal, camera) {
	for(const Point &pos : map.find_all('C')) chests.push_back(std::make_unique<Chest>(pos));
	spawn_mimics();
	for(int i = 0; i < config.paper_count; ++i) spawn_paper();
	update_hud();
}

void
BattleScene::update() {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	if(hero.is_dead()) {
		death_timer -= dt;
		return;
	}
	// 選卡片的時候其他東西都不動
	if(card_picker) {
		card_picker->update();
		if(card_picker->get_picked()) {
			hero.level_up();
			card_picker->get_picked()->apply(hero);
			card_picker = nullptr;
		}
		return;
	}

	// 有時間限制的關卡，時間到就打開傳送門
	if(config.time > 0) {
		time_left = std::max(0.0, time_left - dt);
		if(time_left <= 0) portal.open();
	}
	if(!portal.is_open()) update_stage();
	if(hero.is_dead()) return; // 魔王的火圈會在這裡打死主角，倒下之後就不能再動

	hero.update(map);
	update_camera();
	hero.attack(camera, projectiles);
	place_turret();
	for(auto &enemy : enemies) enemy->update(hero, map, projectiles);
	separate_enemies();
	for(auto &turret : turrets) turret->update(enemies, projectiles, map);
	for(auto &p : projectiles) p->update(map);
	for(Explosion &e : explosions) e.timer -= dt;
	for(FloatText &f : float_texts) f.timer -= dt;

	check_projectile_hit();
	collect_damage(); // 要在 remove_dead 之前，不然死掉的敵人的傷害就看不到了
	remove_dead();
	check_enemy_touch();
	check_lava();
	check_pickup();
	check_interact();
	// 選完卡片才真的升級，這樣選到一半換場景也不會白白少一張
	if(!finished && !hero.is_dead() && hero.can_level_up()) {
		card_picker = std::make_unique<CardPicker>();
		AudioCenter::get_instance()->play_sound("levelup");
	}
	collect_damage(); // 碰到敵人和岩漿的傷害
	update_hud();
}

void
BattleScene::update_stage() {
	spawn_timer -= 1.0 / DataCenter::get_instance()->FPS;
	if(spawn_timer > 0) return;
	spawn_group();
	// 時間越久，下一群來得越快
	double passed = 1 - time_left / config.time;
	spawn_timer = BattleSetting::spawn_interval
		+ (BattleSetting::last_spawn_interval - BattleSetting::spawn_interval) * passed;
}

// 在畫面外，但也不會離主角太遠
std::vector<Point>
BattleScene::get_spawn_cells() const {
	std::vector<Point> cells;
	for(const Point &cell : map.find_all('.')) {
		if(camera.is_visible(cell, TileMap::TILE_SIZE)) continue;
		if(Point::dist(cell, hero.get_position()) <= BattleSetting::spawn_distance) cells.push_back(cell);
	}
	return cells;
}

// 照設定檔的 weight 選一種敵人，在同一個地方放一群
void
BattleScene::spawn_group() {
	std::vector<Point> cells = get_spawn_cells();
	if(cells.empty() || config.enemies.empty()) return;

	int total = 0;
	for(const EnemyGroup &group : config.enemies) total += group.weight;
	int dice = rand() % total;
	size_t pick = 0;
	while(dice >= config.enemies[pick].weight) {
		dice -= config.enemies[pick].weight;
		++pick;
	}
	const EnemyGroup &group = config.enemies[pick];

	Point center = cells[rand() % cells.size()];
	int spawned = 0;
	for(const Point &cell : cells) {
		if(spawned == group.count || enemies.size() >= BattleSetting::max_enemies) break;
		if(Point::dist(cell, center) > BattleSetting::group_radius) continue;
		enemies.push_back(Enemy::create(group.name, cell));
		++spawned;
	}
}

// 寶箱怪一開始就躲在地圖上
void
BattleScene::spawn_paper() {
	std::vector<Point> cells = get_spawn_cells();
	if(cells.empty()) return;
	pickups.push_back(std::make_unique<Pickup>(PickupType::PAPER, cells[rand() % cells.size()], BattleSetting::paper_slow_time));
}

void
BattleScene::spawn_mimics() {
	std::vector<Point> cells = get_spawn_cells();
	for(int i = 0; i < config.mimic_count && !cells.empty(); ++i)
		enemies.push_back(Enemy::create("mimic", cells[rand() % cells.size()]));
}

// 按 1、2、3 在主角的位置放砲台
void
BattleScene::place_turret() {
	DataCenter *DC = DataCenter::get_instance();
	const int keys[] = {ALLEGRO_KEY_1, ALLEGRO_KEY_2, ALLEGRO_KEY_3};
	const TurretType types[] = {TurretType::ARROW, TurretType::CANNON, TurretType::POISON};
	for(int i = 0; i < 3; ++i) {
		if(!DC->key_pressed[keys[i]]) continue;
		if(turrets.size() >= BattleSetting::max_turrets) continue;
		if(hero.use_energy(Turret::get_cost(types[i]))) {
			turrets.push_back(Turret::create(types[i], hero.get_position(), hero.get_turret_level(types[i])));
			AudioCenter::get_instance()->play_sound("turret");
		}
	}
}

// 兩隻怪疊在一起時互相推開
void
BattleScene::separate_enemies() {
	for(size_t i = 0; i < enemies.size(); ++i) {
		for(size_t j = i + 1; j < enemies.size(); ++j) {
			if(!enemies[i]->shape->overlap(*enemies[j]->shape)) continue;
			Point a = enemies[i]->get_position(), b = enemies[j]->get_position();
			double d = Point::dist(a, b);
			// 完全重疊時沒有方向，就往左右分開
			double dx = d > 0 ? (a.x - b.x) / d : 1;
			double dy = d > 0 ? (a.y - b.y) / d : 0;
			enemies[i]->move(dx, dy, map);
			enemies[j]->move(-dx, -dy, map);
		}
	}
}

void
BattleScene::check_projectile_hit() {
	for(auto &p : projectiles) {
		if(p->is_from_enemy()) {
			if(p->is_alive() && p->shape->overlap(*hero.shape)) {
				hero.take_damage(p->get_damage());
				p->destroy();
			}
			continue;
		}
		for(auto &enemy : enemies) {
			if(!p->is_alive()) break;
			if(enemy->is_dead()) continue;
			if(p->shape->overlap(*enemy->shape)) {
				if(p->get_splash_radius() > 0) explode(p->get_position(), p->get_splash_radius(), p->get_damage());
				else enemy->take_damage(p->get_damage());
				AudioCenter::get_instance()->play_sound("hit");
				p->destroy();
			}
		}
	}
}

// 對範圍內所有敵人造成傷害
void
BattleScene::explode(const Point &center, double radius, int damage) {
	Circle area(center.x, center.y, radius);
	for(auto &enemy : enemies) {
		if(area.overlap(*enemy->shape)) enemy->take_damage(damage);
	}
	explosions.push_back({center, radius, BattleSetting::explosion_time});
	AudioCenter::get_instance()->play_sound("explosion");
}

void
BattleScene::check_enemy_touch() {
	for(auto &enemy : enemies) {
		int damage = enemy->get_stats().touch_damage;
		if(damage > 0 && enemy->shape->overlap(*hero.shape)) hero.take_damage(damage);
	}
}

// 站在岩漿上每秒扣一次血
void
BattleScene::check_lava() {
	lava_timer = std::max(0.0, lava_timer - 1.0 / DataCenter::get_instance()->FPS);
	if(lava_timer > 0 || !map.is_lava(hero.get_position())) return;
	hero.burn(BattleSetting::lava_damage);
	lava_timer = 1;
}

void
BattleScene::check_pickup() {
	for(size_t i = 0; i < pickups.size(); ) {
		if(pickups[i]->shape->overlap(*hero.shape)) {
			pickups[i]->apply(hero);
			AudioCenter::get_instance()->play_sound("pickup");
			// 藥水和水晶比較少見，撿到時跳字提醒；經驗和金幣太常撿到，就不跳
			std::string message = pickups[i]->get_message();
			bool paper = pickups[i]->is_paper();
			ALLEGRO_COLOR color = paper ? al_map_rgb(255, 120, 120) : al_map_rgb(140, 220, 255);
			if(!message.empty()) add_float_text(hero.get_position(), message, color, false);
			pickups.erase(pickups.begin() + i);
			if(paper) spawn_paper(); // 踩掉一張，別的地方再出現一張，考卷永遠寫不完
		} else {
			++i;
		}
	}
}

void
BattleScene::check_interact() {
	if(hero.is_dead()) return;
	for(auto &chest : chests) {
		if(chest->is_triggered(hero)) {
			int gold = chest->open(hero);
			add_float_text(chest->get_position(), "+" + std::to_string(gold) + " 金幣", al_map_rgb(255, 210, 60), true);
			AudioCenter::get_instance()->play_sound("chest");
			return;
		}
	}
	if(portal.is_triggered(hero)) finished = true;
}

void
BattleScene::drop_items(const Enemy &enemy) {
	Point pos = enemy.get_position();
	const EnemyStats &stats = enemy.get_stats();
	if(stats.exp > 0) pickups.push_back(std::make_unique<Pickup>(PickupType::EXP, pos, stats.exp));
	if(stats.gold > 0) pickups.push_back(std::make_unique<Pickup>(PickupType::GOLD, Point(pos.x - 12, pos.y + 6), stats.gold));

	int dice = rand() % 100;
	if(enemy.always_drops_item()) dice = rand() % (BattleSetting::potion_chance + BattleSetting::crystal_chance);
	Point item_pos(pos.x + 14, pos.y);
	if(dice < BattleSetting::potion_chance)
		pickups.push_back(std::make_unique<Pickup>(PickupType::POTION, item_pos, 0));
	else if(dice < BattleSetting::potion_chance + BattleSetting::crystal_chance)
		pickups.push_back(std::make_unique<Pickup>(PickupType::CRYSTAL, item_pos, BattleSetting::crystal_energy));
}

// 移除死掉的怪、消失的子彈、時間到的砲台和放完的爆炸
void
BattleScene::remove_dead() {
	std::vector<std::unique_ptr<Enemy>> children; // 分裂出來的，等迴圈跑完再一起加進去
	for(size_t i = 0; i < enemies.size(); ) {
		if(enemies[i]->is_dead()) {
			drop_items(*enemies[i]);
			on_enemy_killed(*enemies[i]);
			hero.add_kill();
			hero.wolf_quest.on_kill(enemies[i]->get_name());
			hero.mimic_quest.on_kill(enemies[i]->get_name());
			for(auto &child : enemies[i]->split(map)) children.push_back(std::move(child));
			enemies.erase(enemies.begin() + i);
			++kill_count;
		} else if(enemies[i]->is_gone()) {
			enemies.erase(enemies.begin() + i);
		} else {
			++i;
		}
	}
	for(auto &child : children) enemies.push_back(std::move(child));

	for(size_t i = 0; i < projectiles.size(); ) {
		if(!projectiles[i]->is_alive()) projectiles.erase(projectiles.begin() + i);
		else ++i;
	}
	for(size_t i = 0; i < turrets.size(); ) {
		if(turrets[i]->is_expired()) turrets.erase(turrets.begin() + i);
		else ++i;
	}
	for(size_t i = 0; i < explosions.size(); ) {
		if(explosions[i].timer <= 0) explosions.erase(explosions.begin() + i);
		else ++i;
	}
	for(size_t i = 0; i < float_texts.size(); ) {
		if(float_texts[i].timer <= 0) float_texts.erase(float_texts.begin() + i);
		else ++i;
	}
}

void
BattleScene::collect_damage() {
	for(auto &enemy : enemies) {
		int damage = enemy->take_pending_damage();
		if(damage > 0) add_float_text(enemy->get_position(), std::to_string(damage), al_map_rgb(255, 230, 100), false);
	}
	int damage = hero.take_pending_damage();
	if(damage > 0) {
		add_float_text(hero.get_position(), std::to_string(damage), al_map_rgb(255, 70, 70), false);
		camera.shake(BattleSetting::shake_time);
	}
}

// 同一個地方剛跳過字的話，新的字往上排一行，才不會疊在一起
void
BattleScene::add_float_text(const Point &pos, const std::string &text, ALLEGRO_COLOR color, bool big) {
	Point place = pos;
	for(const FloatText &f : float_texts) {
		bool just_added = f.timer > BattleSetting::float_text_time - 0.3;
		if(just_added && std::abs(f.pos.x - place.x) < 30 && std::abs(f.pos.y - place.y) < 20) place.y -= 26;
	}
	float_texts.push_back({place, text, color, big, BattleSetting::float_text_time});
}

void
BattleScene::update_hud() {
	int seconds = static_cast<int>(std::ceil(time_left));
	std::string second_text = (seconds % 60 < 10 ? "0" : "") + std::to_string(seconds % 60);
	hud.set_text(
		config.name + "　" + std::to_string(seconds / 60) + ":" + second_text,
		"擊殺 " + std::to_string(kill_count));
	hud.set_hotbar_enabled(turrets.size() < BattleSetting::max_turrets);
}

bool
BattleScene::skip_time() {
	if(config.time <= 0) return false; // 魔王房沒有時間限制
	time_left = std::min(time_left, BattleSetting::skip_to_time);
	return true;
}

std::vector<std::string>
BattleScene::get_result() const {
	return {
		"擊殺數：" + std::to_string(kill_count),
		"獲得經驗：" + std::to_string(hero.get_total_exp() - start_exp),
		"獲得金幣：" + std::to_string(hero.get_gold() - start_gold)
	};
}

void
BattleScene::draw() {
	fit_camera();
	camera.begin_draw();
	map.draw(camera.get_x(), camera.get_x() + camera.get_view_width());
	wreaths.draw(map); // 聖誕節版本：場地邊緣的聖誕花圈
	for(auto &pickup : pickups) pickup->draw(); // 掉落物平貼在地上，最先畫
	// 會站在地上的東西依照 y 排序再畫
	std::vector<Object*> standing = {&portal, &hero};
	for(auto &chest : chests) standing.push_back(chest.get());
	for(auto &turret : turrets) standing.push_back(turret.get());
	for(auto &enemy : enemies) standing.push_back(enemy.get());
	draw_sorted(standing);
	for(auto &p : projectiles) p->draw();
	for(const Explosion &e : explosions) {
		// 圈圈從小變大
		double rate = 1 - e.timer / BattleSetting::explosion_time;
		al_draw_filled_circle(e.center.x, e.center.y, e.radius * rate, al_map_rgba(160, 80, 20, 120));
		al_draw_circle(e.center.x, e.center.y, e.radius * rate, al_map_rgb(255, 190, 80), 3);
	}
	for(auto &chest : chests) {
		if(chest->is_usable() && chest->is_near(hero)) chest->draw_prompt();
	}
	draw_world_extra();
	// 飄起來的字：越來越高、越來越淡
	FontCenter *FC = FontCenter::get_instance();
	for(const FloatText &f : float_texts) {
		float alpha = f.timer / BattleSetting::float_text_time;
		double rise = (1 - alpha) * 30;
		// 預設的混色方式要先把 RGB 乘上透明度
		ALLEGRO_COLOR color = al_map_rgba_f(f.color.r * alpha, f.color.g * alpha, f.color.b * alpha, alpha);
		ALLEGRO_FONT *font = f.big ? FC->noto_sans[FontSize::LARGE] : FC->noto_sans[FontSize::MEDIUM];
		double y = f.pos.y - 60 - rise - (f.big ? 20 : 0);
		// 大字先畫一層黑色的影子，比較清楚
		if(f.big) draw_text(font, al_map_rgba_f(0, 0, 0, alpha * 0.8f), f.pos.x + 2, y + 2, ALLEGRO_ALIGN_CENTRE, f.text.c_str());
		draw_text(font, color, f.pos.x, y, ALLEGRO_ALIGN_CENTRE, f.text.c_str());
	}
	if(portal.is_open() && portal.is_near(hero)) portal.draw_prompt();
	camera.end_draw();

	if(portal.is_open()) {
		draw_text(
			FontCenter::get_instance()->noto_sans[FontSize::MEDIUM], al_map_rgb(225, 190, 255),
			DataCenter::get_instance()->window_width / 2.0, 14, ALLEGRO_ALIGN_CENTRE, get_portal_message().c_str());
	}
	hud.draw();
	// 地圖比一個畫面大才需要小地圖（魔王房剛好一個畫面，就不畫）
	if(map.get_width() > camera.get_view_width() || map.get_height() > camera.get_view_height()) minimap.draw();
	draw_screen_extra();
}

void
BattleScene::draw_menu() {
	if(card_picker) card_picker->draw();
}
