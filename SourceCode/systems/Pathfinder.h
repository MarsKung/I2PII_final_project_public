#ifndef PATHFINDER_H_INCLUDED
#define PATHFINDER_H_INCLUDED

#include <vector>
#include "../scenes/TileMap.h"
#include "../shapes/Point.h"

// 在格子地圖上用 BFS 找經過最少格的路。
// 斜走也算一步，所以不一定是實際距離最短的
class Pathfinder
{
public:
	// 回傳接下來要經過的每一格中心點，不包含 from 自己那一格。
	// 已經在同一格或走不到的時候回傳空的 vector
	static std::vector<Point> find_path(const TileMap &map, const Point &from, const Point &to);
};

#endif
