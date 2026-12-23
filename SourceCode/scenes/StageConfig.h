#ifndef STAGECONFIG_H_INCLUDED
#define STAGECONFIG_H_INCLUDED

#include <string>
#include <vector>

// 一種會出現的敵人
struct EnemyGroup {
	std::string name;
	int weight; // 越大越常出現
	int count;  // 一次出現幾隻
};

// 場景的設定，從 assets/stage 的文字檔讀進來
struct StageConfig {
	StageConfig(const std::string &path);
	std::string name;
	std::string map_path;
	std::string ground_image, wall_image; // 地板和障礙物的圖片
	std::vector<EnemyGroup> enemies;
	double time;     // 要撐幾秒，0 表示沒有時間限制
	int mimic_count; // 一開始藏幾隻寶箱怪
	int paper_count; // 地上有幾張考卷
};

#endif
