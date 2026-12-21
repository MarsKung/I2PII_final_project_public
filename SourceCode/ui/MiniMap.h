#ifndef MINIMAP_H_INCLUDED
#define MINIMAP_H_INCLUDED

#include <memory>
#include <vector>
#include <allegro5/allegro.h>
#include "UIElement.h"
#include "../characters/Enemy.h"
#include "../characters/Hero.h"
#include "../objects/Chest.h"
#include "../objects/Portal.h"
#include "../scenes/TileMap.h"
#include "../systems/Camera.h"

// 戰鬥區右下角的小地圖：障礙物、岩漿、主角、敵人、寶箱、傳送門，還有現在鏡頭看到的範圍
class MiniMap : public UIElement
{
public:
	MiniMap(const TileMap &map, const Hero &hero, const std::vector<std::unique_ptr<Enemy>> &enemies,
		const std::vector<std::unique_ptr<Chest>> &chests, const Portal &portal, const Camera &camera);
	~MiniMap();
	MiniMap(const MiniMap &) = delete; // 裡面有 ALLEGRO_BITMAP，不能複製
	MiniMap &operator=(const MiniMap &) = delete;
	void draw() override;
private:
	void draw_background(); // 地圖不會變，只在第一次畫的時候畫成一張圖
	double to_x(double world_x) const; // 地圖座標 -> 小地圖上的螢幕座標
	double to_y(double world_y) const;
	bool is_covering_hero() const; // 主角有沒有被小地圖擋住
	ALLEGRO_COLOR fade(ALLEGRO_COLOR color) const; // 套上現在的透明度
private:
	const TileMap &map;
	const Hero &hero;
	const std::vector<std::unique_ptr<Enemy>> &enemies;
	const std::vector<std::unique_ptr<Chest>> &chests;
	const Portal &portal;
	const Camera &camera;
	ALLEGRO_BITMAP *background; // 還沒畫過是 nullptr
	double left, top;           // 小地圖左上角在螢幕上的位置
	float alpha;                // 1 是正常，主角走到小地圖底下時會慢慢變透明
};

#endif
