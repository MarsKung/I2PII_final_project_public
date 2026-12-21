#ifndef NPC_H_INCLUDED
#define NPC_H_INCLUDED

#include "Interactable.h"

// 村莊裡可以說話的人
class NPC : public Interactable
{
public:
	// image 是圖片的名字，例如 "elder" 會用 npc_elder.png 和對話框的 portrait_elder.png
	NPC(const std::string &name, const std::string &image, const Point &pos);
	void draw() override;
	// 頭上一閃一閃、上下跳的「!」，提醒玩家可以來說話
	void draw_quest_mark() const;
	std::string get_prompt() const override { return "按 E 說話"; }
	const std::string &get_name() const { return name; }
	std::string get_portrait_path() const { return "./assets/image/portrait_" + image + ".png"; }
private:
	std::string name;
	std::string image;
};

#endif
