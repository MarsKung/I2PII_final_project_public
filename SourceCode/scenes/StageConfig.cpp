#include "StageConfig.h"
#include <fstream>
#include "../Utils.h"

// 每一行的開頭是項目名稱，後面是內容
StageConfig::StageConfig(const std::string &path) : time(0), mimic_count(0), paper_count(0) {
	std::ifstream fin(path);
	GAME_ASSERT(fin.is_open(), "cannot open stage config: %s.", path.c_str());

	std::string key;
	while(fin >> key) {
		if(key == "name") {
			fin >> name;
		} else if(key == "map") {
			fin >> map_path;
		} else if(key == "ground_image") {
			fin >> ground_image;
		} else if(key == "wall_image") {
			fin >> wall_image;
		} else if(key == "time") {
			fin >> time;
		} else if(key == "mimic") {
			fin >> mimic_count;
		} else if(key == "paper") {
			fin >> paper_count;
		} else if(key == "enemy") {
			EnemyGroup group;
			fin >> group.name >> group.weight >> group.count;
			GAME_ASSERT(fin && group.weight > 0 && group.count > 0, "bad enemy line in %s.", path.c_str());
			enemies.push_back(group);
		} else {
			GAME_ASSERT(false, "unknown key %s in %s.", key.c_str(), path.c_str());
		}
	}
}
