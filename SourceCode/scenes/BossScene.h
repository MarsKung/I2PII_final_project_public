#ifndef BOSSSCENE_H_INCLUDED
#define BOSSSCENE_H_INCLUDED

#include <vector>
#include "BattleScene.h"
#include "../characters/BossHeart.h"
#include "../ui/Bar.h"

// 魔王房。砲台、卡片、掉落物都和戰鬥區一樣，所以繼承 BattleScene，
// 只把生怪換成魔王的招式
class BossScene : public BattleScene
{
public:
	BossScene(Hero &hero);
	void update() override;
protected:
	void update_stage() override;
	void update_hud() override;
	void on_enemy_killed(const Enemy &enemy) override;
	void update_after_boss();
	void draw_world_extra() override;
	void draw_screen_extra() override;
	std::string get_portal_message() const override { return "灰燼之心倒下了！走進傳送門"; }
private:
	// 從天上掉下來的電腦，時間到就砸到地上
	struct ComputerDrop {
		Point center;
		double timer;
	};
	void start_rage(); // 魔王剛進入第二階段時的演出
	double get_rage_passed() const; // 變身演出開始幾秒了
	bool is_rage_freezing() const;  // 是不是在演出前半段的定格
	double get_rage_zoom() const;   // 鏡頭現在要推近幾倍
	BossHeart *boss; // 魔王本身放在 enemies 裡，這裡只是方便找到它。死掉之後是 nullptr
	bool cleaned_up; // 魔王死後有沒有把剩下的狼和鍵盤清掉
	bool raged;        // 變身演出播過了沒
	double rage_timer; // 變身演出還剩幾秒
	double rage_time;  // 遊戲時間，給第二階段的火焰光環閃爍用
	std::vector<ComputerDrop> computer_drops;
	Bar boss_bar;
};

#endif
