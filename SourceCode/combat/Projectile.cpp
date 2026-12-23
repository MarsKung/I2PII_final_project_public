#include "Projectile.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/FontCenter.h"
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../systems/Shadow.h"

namespace ProjectileSetting {
	constexpr double radius = 6;
	constexpr double speed = 480;
	constexpr double enemy_speed = 260; // 敵人的箭比較慢，才躲得掉
	constexpr double boss_keyboard_speed = 200;
	constexpr double keyboard_spin_speed = 6; // 鍵盤每秒轉幾弧度
	constexpr double keyboard_radius = 11;    // 鍵盤比較大，碰撞範圍也大一點
	constexpr double shell_splash_radius = 70;
	// 期末週特別版：主角射出去的是程式碼，顏色照 VS Code 的 Dark+ 配色
	constexpr int token_count = 16;
	const char *tokens[token_count] = {
		"int", "for", "if", "return", "std::", "vector", "main()", "\"AC\"",
		"42", "nullptr", "++i", "{}", "//TODO", "#include", "bool", "printf"
	};
	// 藍色是型別和關鍵字、紫色是流程控制、青色是類別、黃色是函式、橘色是字串、淺綠是數字、綠色是註解
	const int colors[token_count][3] = {
		{86, 156, 214}, {197, 134, 192}, {197, 134, 192}, {197, 134, 192}, {78, 201, 176}, {78, 201, 176}, {220, 220, 170}, {206, 145, 120},
		{181, 206, 168}, {86, 156, 214}, {156, 220, 254}, {255, 215, 0}, {106, 153, 85}, {197, 134, 192}, {86, 156, 214}, {220, 220, 170}
	};
}

Projectile::Projectile(ProjectileType type, const Point &pos, double dir_x, double dir_y, int damage) :
	type(type), dir_x(dir_x), dir_y(dir_y), speed(ProjectileSetting::speed), damage(damage), alive(true), token(0), spin(0) {
	// 每一發輪流用下一段程式碼
	static int next_token = 0;
	token = next_token;
	next_token = (next_token + 1) % ProjectileSetting::token_count;
	if(type == ProjectileType::ENEMY_ARROW) speed = ProjectileSetting::enemy_speed;
	if(type == ProjectileType::BOSS_KEYBOARD) speed = ProjectileSetting::boss_keyboard_speed;
	double r = type == ProjectileType::BOSS_KEYBOARD ? ProjectileSetting::keyboard_radius : ProjectileSetting::radius;
	shape = std::make_unique<Circle>(pos.x, pos.y, r);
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
	spin += ProjectileSetting::keyboard_spin_speed / DataCenter::get_instance()->FPS;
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

// 程式碼子彈：後面拖兩段越來越淡的殘影。火晶杖的版本多一個深色底框，像編輯器裡被選起來的字
void
Projectile::draw_code(bool strong) {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	const char *text = ProjectileSetting::tokens[token];
	const int *c = ProjectileSetting::colors[token];
	double x = shape->center_x(), y = shape->center_y();
	double h = get_font_line_height(font);
	for(int i = 2; i >= 1; --i) {
		float alpha = 0.35f / i;
		ALLEGRO_COLOR ghost = al_map_rgba_f(c[0] / 255.0f * alpha, c[1] / 255.0f * alpha, c[2] / 255.0f * alpha, alpha);
		draw_text(font, ghost, x - dir_x * 10 * i, y - dir_y * 10 * i - h / 2, ALLEGRO_ALIGN_CENTRE, text);
	}
	if(strong) {
		double half = get_text_width(font, text) / 2.0 + 4;
		al_draw_filled_rectangle(x - half, y - h / 2 - 1, x + half, y + h / 2 + 1, al_map_rgb(30, 30, 30));
		al_draw_rectangle(x - half, y - h / 2 - 1, x + half, y + h / 2 + 1, al_map_rgb(0, 122, 204), 1);
	}
	draw_text(font, al_map_rgb(c[0], c[1], c[2]), x, y - h / 2, ALLEGRO_ALIGN_CENTRE, text);
}

void
Projectile::draw() {
	double x = shape->center_x(), y = shape->center_y(), r = ProjectileSetting::radius;
	double dx = dir_x * 9, dy = dir_y * 9;
	draw_shadow(x, y + 14, 12, 0.25f); // 子彈在空中飛，影子落在下面一點的地上
	switch(type) {
		case ProjectileType::FIRE:
			draw_code(false);
			break;
		case ProjectileType::STRONG_FIRE:
			draw_code(true);
			break;
		case ProjectileType::ARROW:
			al_draw_line(x - dx, y - dy, x + dx, y + dy, al_map_rgb(230, 220, 180), 3);
			break;
		case ProjectileType::SHELL:
			al_draw_filled_circle(x, y, r + 2, al_map_rgb(30, 30, 30));
			al_draw_circle(x, y, r + 2, al_map_rgb(200, 200, 200), 1);
			break;
		case ProjectileType::BOSS_KEYBOARD: {
			// 鍵盤一邊飛一邊轉
			ALLEGRO_BITMAP *keyboard = ImageCenter::get_instance()->get("./assets/image/boss_keyboard.png");
			al_draw_rotated_bitmap(keyboard, al_get_bitmap_width(keyboard) / 2.0, al_get_bitmap_height(keyboard) / 2.0, x, y, spin, 0);
			break;
		}
		case ProjectileType::ENEMY_ARROW:
			al_draw_line(x - dx, y - dy, x + dx, y + dy, al_map_rgb(255, 70, 70), 4);
			break;
	}
}
