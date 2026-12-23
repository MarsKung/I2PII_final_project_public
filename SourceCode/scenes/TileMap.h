#ifndef TILEMAP_H_INCLUDED
#define TILEMAP_H_INCLUDED

#include <string>
#include <vector>
#include "StageConfig.h"
#include "../shapes/Point.h"
#include "../shapes/Shape.h"

// 從文字檔讀進來的格子地圖。
// # 障礙物（樹、岩石、房子）  . 空地  L 岩漿
// P 主角起點  D 傳送門  C 寶箱  N 村長  M 商人  B 魔王
class TileMap
{
public:
	static constexpr int TILE_SIZE = 40;
	TileMap(const StageConfig &config);
	// view_left、view_right 是鏡頭看到的左右範圍（地圖座標）。
	// 畫面比地圖寬的時候（村莊、魔王房），看得到地圖外面，外面用暗一點的牆補滿
	void draw(double view_left, double view_right) const;
	bool is_blocked(const Shape &s) const; // 有沒有撞到障礙物
	bool can_shoot(const Point &from, const Point &to) const; // 中間沒有障礙物才回傳 true
	bool is_lava(const Point &p) const;
	std::vector<Point> find_all(char symbol) const; // 這個符號在哪些格子（中心點）
	Point find(char symbol) const;                  // 只有一個的時候用這個
	int get_width() const { return get_cols() * TILE_SIZE; }
	int get_height() const { return get_rows() * TILE_SIZE; }
public:
	// 格子座標，給 BFS 用
	int get_cols() const { return grid[0].size(); }
	int get_rows() const { return grid.size(); }
	int get_col(const Point &p) const { return static_cast<int>(p.x) / TILE_SIZE; }
	int get_row(const Point &p) const { return static_cast<int>(p.y) / TILE_SIZE; }
	bool is_wall(int col, int row) const; // 超出地圖也算障礙物
	Point get_cell_center(int col, int row) const;
private:
	std::vector<std::string> grid;
	std::string ground_image, wall_image;
};

#endif
