#ifndef SCENE_H_INCLUDED
#define SCENE_H_INCLUDED

#include <string>
#include <vector>
#include "StageConfig.h"
#include "TileMap.h"
#include "../characters/Hero.h"
#include "../objects/Portal.h"
#include "../systems/Camera.h"
#include "../ui/ChristmasWreaths.h"
#include "../ui/Hud.h"

// 所有場景的抽象類別。地圖、鏡頭、主角和傳送門是每個場景都有的
class Scene
{
public:
	Scene(const std::string &config_path, Hero &hero);
	virtual ~Scene() {}
	virtual void update() = 0;
	virtual void draw() = 0;
	virtual void draw_menu() {} // 選卡片、對話框、商店，暫停的時候不畫
	virtual bool is_lost() const { return false; }
	virtual std::vector<std::string> get_result() const { return {}; } // 結算畫面的文字，空的表示不用結算
	bool is_finished() const { return finished; } // 進入傳送門了
	virtual bool skip_time() { return false; } // Demo 用：剩餘時間直接變短，沒有時間限制的場景回傳 false
	const Camera &get_camera() const { return camera; } // 下雪要扣掉鏡頭的位置，雪才會固定在地圖上
protected:
	void update_camera();
	void fit_camera(); // 鏡頭照現在的畫面大小對準主角。暫停時不會 update，所以畫之前也要呼叫
	// 2.5D：腳比較上面（y 比較小）的先畫，下面的東西才會擋住上面的東西
	static void draw_sorted(std::vector<Object*> objects);
protected:
	StageConfig config;
	TileMap map;
	Camera camera;
	ChristmasWreaths wreaths; // 聖誕節版本：場地邊緣的聖誕花圈
	Hero &hero;
	Portal portal;
	Hud hud;
	bool finished;
};

#endif
