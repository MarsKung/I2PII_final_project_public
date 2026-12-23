#ifndef BATTLESCENE_H_INCLUDED
#define BATTLESCENE_H_INCLUDED

#include <memory>
#include <string>
#include <vector>
#include "Scene.h"
#include "../characters/Enemy.h"
#include "../combat/Pickup.h"
#include "../combat/Projectile.h"
#include "../objects/Chest.h"
#include "../turrets/Turret.h"
#include "../ui/CardPicker.h"
#include "../ui/MiniMap.h"

// 戰鬥區：怪物一直出現，撐到時間結束傳送門才會打開。
// 森林和洞窟都用這個類別，差別在設定檔
class BattleScene : public Scene
{
public:
	BattleScene(const std::string &config_path, Hero &hero);
	void update() override;
	void draw() override;
	void draw_menu() override;
	bool is_lost() const override { return hero.is_dead() && death_timer <= 0; }
	std::vector<std::string> get_result() const override;
	bool skip_time() override;
protected:
	// 每一關自己的規則，傳送門打開前每個 frame 呼叫一次。森林和洞窟是生怪，魔王房是魔王的招式
	virtual void update_stage();
	virtual void update_hud();
	virtual void on_enemy_killed(const Enemy &enemy) {}
	virtual void draw_world_extra() {}  // 用地圖座標多畫一些東西
	virtual void draw_screen_extra() {} // 用螢幕座標多畫一些東西
	virtual std::string get_portal_message() const { return "傳送門打開了，回到地圖中間"; }
private:
	// 生怪
	void spawn_group();
	void spawn_mimics();
	void spawn_paper(); // 在畫面外隨便找一格空地放一張考卷
	std::vector<Point> get_spawn_cells() const; // 現在可以生怪的格子
	// 碰撞和互動
	void place_turret();
	void separate_enemies();
	void check_projectile_hit();
	void explode(const Point &center, double radius, int damage);
	void check_enemy_touch();
	void check_lava();
	void check_pickup();
	void check_interact();
	void remove_dead();
	void drop_items(const Enemy &enemy);
	void collect_damage(); // 把這個 frame 的傷害變成飄起來的數字
	void add_float_text(const Point &pos, const std::string &text, ALLEGRO_COLOR color, bool big);
protected:
	// 爆炸的動畫，只有畫面效果，傷害在 explode 算
	struct Explosion {
		Point center;
		double radius, timer;
	};
	// 飄起來的字：傷害數字、開寶箱拿到的金幣、撿到的道具
	struct FloatText {
		Point pos;
		std::string text;
		ALLEGRO_COLOR color;
		bool big; // 比較重要的用大字
		double timer;
	};
	std::vector<FloatText> float_texts;
	std::vector<std::unique_ptr<Enemy>> enemies;
	std::vector<std::unique_ptr<Projectile>> projectiles;
	std::vector<std::unique_ptr<Turret>> turrets;
	std::vector<std::unique_ptr<Pickup>> pickups;
	std::vector<std::unique_ptr<Chest>> chests;
	std::vector<Explosion> explosions;
	std::unique_ptr<CardPicker> card_picker; // 不在選卡片的時候是 nullptr

	double time_left;   // 還要撐幾秒
	double spawn_timer; // 再幾秒出現下一群
	double lava_timer;  // 再幾秒會被岩漿燙到
	double death_timer; // 主角倒下後停一下才跳 Game Over
	int kill_count;
	int start_exp, start_gold; // 剛進來時的數量，結算時用來算獲得多少
	MiniMap minimap; // 要寫在 enemies、chests 後面，因為它存的是它們的參考
};

#endif
