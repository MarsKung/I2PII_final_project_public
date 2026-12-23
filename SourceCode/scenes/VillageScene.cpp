#include "VillageScene.h"

namespace VillageSetting {
	constexpr int quest_gold = 100;
}

VillageScene::VillageScene(Hero &hero, int visit) :
	Scene("./assets/stage/village.txt", hero),
	visit(visit),
	elder("村長", "elder", map.find('N')),
	merchant("商人", "merchant", map.find('M')),
	talking_to_merchant(false),
	elder_talked(false) {
	portal.open();
	hud.set_text(config.name, "和村長、商人說話");
	hud.set_hotbar_enabled(false); // 村莊裡不能放砲台
}

void
VillageScene::update() {
	// 對話或買東西的時候主角不能動
	if(dialog) {
		dialog->update();
		if(dialog->is_finished()) {
			dialog = nullptr;
			if(talking_to_merchant) shop_panel = std::make_unique<ShopPanel>(hero);
		}
		return;
	}
	if(shop_panel) {
		shop_panel->update();
		if(shop_panel->is_closed()) shop_panel = nullptr;
		return;
	}

	hero.update(map);
	update_camera();
	if(elder.is_triggered(hero)) {
		talking_to_merchant = false;
		elder_talked = true;
		std::string path = "./assets/dialog/elder" + std::to_string(visit) + ".txt";
		std::vector<std::string> lines = DialogBox::read_lines(path);
		give_reward(hero.wolf_quest, lines);
		give_reward(hero.mimic_quest, lines);
		// 第一次來村莊給狼的任務，第二次給寶箱怪的任務（台詞寫在 elder0、elder1 裡）
		if(visit == 0) hero.wolf_quest.start();
		if(visit == 1) hero.mimic_quest.start();
		dialog = std::make_unique<DialogBox>(elder.get_name(), elder.get_portrait_path(), lines);
	} else if(merchant.is_triggered(hero)) {
		talking_to_merchant = true;
		dialog = std::make_unique<DialogBox>(merchant.get_name(), merchant.get_portrait_path(), DialogBox::read_lines("./assets/dialog/merchant.txt"));
	} else if(portal.is_triggered(hero)) {
		finished = true;
	}
}

// 任務完成了就給 100 金幣，村長的台詞多加一句
void
VillageScene::give_reward(Quest &quest, std::vector<std::string> &lines) {
	if(!quest.is_done() || quest.is_rewarded()) return;
	quest.set_rewarded();
	hero.add_gold(VillageSetting::quest_gold);
	lines.push_back(quest.get_enemy_name() + "的任務完成了，謝謝你！這 100 金幣給你。");
}

void
VillageScene::draw() {
	fit_camera();
	camera.begin_draw();
	map.draw(camera.get_x(), camera.get_x() + camera.get_view_width());
	wreaths.draw(map); // 聖誕節版本：場地邊緣的聖誕花圈
	draw_sorted({&portal, &elder, &merchant, &hero}); // 依照 y 排序，走到村長上面會被村長擋住
	if(elder.is_near(hero)) elder.draw_prompt();
	else if(!elder_talked) elder.draw_quest_mark(); // 走近了改顯示「按 E 說話」
	if(merchant.is_near(hero)) merchant.draw_prompt();
	if(portal.is_open() && portal.is_near(hero)) portal.draw_prompt();
	camera.end_draw();
	hud.draw();
}

void
VillageScene::draw_menu() {
	if(dialog) dialog->draw();
	if(shop_panel) shop_panel->draw();
}
