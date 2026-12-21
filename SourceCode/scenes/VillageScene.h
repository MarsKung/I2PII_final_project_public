#ifndef VILLAGESCENE_H_INCLUDED
#define VILLAGESCENE_H_INCLUDED

#include <memory>
#include "Scene.h"
#include "../objects/NPC.h"
#include "../ui/DialogBox.h"
#include "../ui/ShopPanel.h"

// 村莊：沒有敵人，可以和村長說話、去商店買東西
class VillageScene : public Scene
{
public:
	// visit 是第幾次來村莊（從 0 開始），村長講的話會不一樣
	VillageScene(Hero &hero, int visit);
	void update() override;
	void draw() override;
	void draw_menu() override;
private:
	void give_reward(Quest &quest, std::vector<std::string> &lines);
private:
	int visit;
	NPC elder, merchant;
	std::unique_ptr<DialogBox> dialog;     // 沒有在對話時是 nullptr
	std::unique_ptr<ShopPanel> shop_panel; // 沒有在買東西時是 nullptr
	bool talking_to_merchant;              // 和商人講完話會打開商店
	bool elder_talked;                     // 這次來村莊和村長說過話了沒（還沒說過的話頭上有「!」）
};

#endif
