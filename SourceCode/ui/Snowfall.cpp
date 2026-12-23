#include "Snowfall.h"
#include <cmath>
#include <cstdlib>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"

namespace SnowSetting {
	constexpr int count = 120;          // 畫面上有幾片雪花
	constexpr double min_speed = 30, max_speed = 75;
	constexpr double min_size = 1.2, max_size = 2.8;
	constexpr double wind = 12;         // 每秒往右飄幾 px
	constexpr double sway = 14;         // 左右擺動的幅度
}

// 0 到 1 之間的亂數
static double random_rate() {
	return rand() / static_cast<double>(RAND_MAX);
}

Snowfall::Snowfall() : time(0), bottom(DataCenter::get_instance()->window_height), offset_x(0), offset_y(0) {
	flakes.resize(SnowSetting::count);
	for(Flake &flake : flakes) reset(flake, true); // 一開始整個畫面都有雪，不是從上面開始下
}

void
Snowfall::reset(Flake &flake, bool anywhere) {
	DataCenter *DC = DataCenter::get_instance();
	flake.x = random_rate() * DC->window_width;
	flake.y = anywhere ? random_rate() * DC->window_height : -10;
	// 大片的掉得比較快，看起來比較近
	double rate = random_rate();
	flake.size = SnowSetting::min_size + (SnowSetting::max_size - SnowSetting::min_size) * rate;
	flake.speed = SnowSetting::min_speed + (SnowSetting::max_speed - SnowSetting::min_speed) * rate;
	flake.phase = random_rate() * 2 * ALLEGRO_PI;
}

void
Snowfall::update() {
	DataCenter *DC = DataCenter::get_instance();
	double dt = 1.0 / DC->FPS;
	time += dt;
	for(Flake &flake : flakes) {
		flake.y += flake.speed * dt;
		flake.x += SnowSetting::wind * dt;
		if(flake.y > DC->window_height + 10) reset(flake, false); // 掉到底下就回到最上面
		if(flake.x > DC->window_width + 10) flake.x -= DC->window_width + 20; // 飄出右邊就從左邊回來
	}
}

// 把 value 換到 [-10, length + 10) 裡面，和 update() 裡循環的範圍一樣
static double wrap(double value, double length) {
	double period = length + 20;
	double v = std::fmod(value + 10, period);
	if(v < 0) v += period;
	return v - 10;
}

void
Snowfall::draw() {
	DataCenter *DC = DataCenter::get_instance();
	for(const Flake &flake : flakes) {
		double y = wrap(flake.y - offset_y, DC->window_height);
		if(y > bottom) continue;
		double x = wrap(flake.x - offset_x, DC->window_width) + std::sin(time * 1.5 + flake.phase) * SnowSetting::sway;
		// 預設的混色方式要先把 RGB 乘上透明度
		float a = static_cast<float>(0.55 + 0.35 * flake.size / SnowSetting::max_size);
		al_draw_filled_circle(x, y, flake.size, al_map_rgba_f(a, a, a, a));
	}
}
