#include "Pathfinder.h"
#include <algorithm>
#include <queue>

std::vector<Point>
Pathfinder::find_path(const TileMap &map, const Point &from, const Point &to) {
	const int cols = map.get_cols(), rows = map.get_rows();
	const int start = map.get_row(from) * cols + map.get_col(from);
	const int goal = map.get_row(to) * cols + map.get_col(to);

	// prev[i] 記錄是從哪一格走到第 i 格的，-1 表示還沒走過
	std::vector<int> prev(cols * rows, -1);
	std::queue<int> q;
	prev[start] = start;
	q.push(start);

	// 前四個是上下左右，後四個是斜的
	const int dc[8] = {1, -1, 0, 0, 1, 1, -1, -1};
	const int dr[8] = {0, 0, 1, -1, 1, -1, 1, -1};

	while(!q.empty() && prev[goal] == -1) {
		int now = q.front();
		q.pop();
		int c = now % cols, r = now / cols;
		for(int i = 0; i < 8; ++i) {
			int nc = c + dc[i], nr = r + dr[i];
			if(map.is_wall(nc, nr)) continue;
			// 走斜的時候旁邊兩格也要是空的，不然會卡到障礙物的角落
			if(map.is_wall(nc, r) || map.is_wall(c, nr)) continue;
			int next = nr * cols + nc;
			if(prev[next] != -1) continue;
			prev[next] = now;
			q.push(next);
		}
	}

	std::vector<Point> path;
	if(prev[goal] == -1) return path;
	// 從終點沿著 prev 走回起點，再反過來
	for(int i = goal; i != start; i = prev[i])
		path.push_back(map.get_cell_center(i % cols, i / cols));
	std::reverse(path.begin(), path.end());
	return path;
}
