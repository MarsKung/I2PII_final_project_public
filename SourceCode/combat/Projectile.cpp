#include "Projectile.h"
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../shapes/Circle.h"
#include "../systems/Shadow.h"

namespace ProjectileSetting {
	constexpr double radius = 6;
	constexpr double speed = 480;
	constexpr double enemy_speed = 260; // 敵人的箭比較慢，才躲得掉
	constexpr double boss_fire_speed = 200;
	constexpr double shell_splash_radius = 70;
}

Projectile::Projectile(ProjectileType type, const Point &pos, double dir_x, double dir_y, int damage) :
	type(type), dir_x(dir_x), dir_y(dir_y), speed(ProjectileSetting::speed), damage(damage), alive(true) {
	if(type == ProjectileType::ENEMY_ARROW) speed = ProjectileSetting::enemy_speed;
	if(type == ProjectileType::BOSS_FIRE) speed = ProjectileSetting::boss_fire_speed;
	shape = std::make_unique<Circle>(pos.x, pos.y, ProjectileSetting::radius);
}

double
Projectile::get_splash_radius() const {
	return type == ProjectileType::SHELL ? ProjectileSetting::shell_splash_radius : 0;
}

void
Projectile::update(const TileMap &map) {
	double step = speed / DataCenter::get_instance()->FPS;
	shape->update_center_x(shape->center_x() + dir_x * step);
	shape->update_center_y(shape->center_y() + dir_y * step);
	if(map.is_blocked(*shape)) destroy();
}

// 火焰彈後面三個越來越小、越來越淡的圓
void
Projectile::draw_trail(ALLEGRO_COLOR color) {
	double x = shape->center_x(), y = shape->center_y();
	for(int i = 3; i >= 1; --i) {
		float alpha = 0.5f - 0.13f * i;
		// 預設的混色方式要先把 RGB 乘上透明度
		ALLEGRO_COLOR c = al_map_rgba_f(color.r * alpha, color.g * alpha, color.b * alpha, alpha);
		al_draw_filled_circle(x - dir_x * 7 * i, y - dir_y * 7 * i, ProjectileSetting::radius - i, c);
	}
}

void
Projectile::draw() {
	double x = shape->center_x(), y = shape->center_y(), r = ProjectileSetting::radius;
	double dx = dir_x * 9, dy = dir_y * 9;
	draw_shadow(x, y + 14, 12, 0.25f); // 子彈在空中飛，影子落在下面一點的地上
	switch(type) {
		case ProjectileType::FIRE:
			draw_trail(al_map_rgba_f(1, 0.45f, 0.1f, 1));
			al_draw_filled_circle(x, y, r, al_map_rgb(255, 140, 30));
			al_draw_filled_circle(x, y, r / 2, al_map_rgb(255, 230, 120));
			break;
		case ProjectileType::STRONG_FIRE:
			draw_trail(al_map_rgba_f(0.35f, 0.6f, 1, 1));
			al_draw_filled_circle(x, y, r + 1, al_map_rgb(90, 160, 255));
			al_draw_filled_circle(x, y, r / 2, al_map_rgb(225, 245, 255));
			break;
		case ProjectileType::ARROW:
			al_draw_line(x - dx, y - dy, x + dx, y + dy, al_map_rgb(230, 220, 180), 3);
			break;
		case ProjectileType::SHELL:
			al_draw_filled_circle(x, y, r + 2, al_map_rgb(30, 30, 30));
			al_draw_circle(x, y, r + 2, al_map_rgb(200, 200, 200), 1);
			break;
		case ProjectileType::BOSS_FIRE:
			al_draw_filled_circle(x, y, r + 3, al_map_rgb(200, 40, 20));
			al_draw_filled_circle(x, y, r - 1, al_map_rgb(255, 170, 60));
			break;
		case ProjectileType::ENEMY_ARROW:
			al_draw_line(x - dx, y - dy, x + dx, y + dy, al_map_rgb(255, 70, 70), 4);
			break;
	}
}
