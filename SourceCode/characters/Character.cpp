#include "Character.h"
#include <algorithm>
#include <cmath>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/DataCenter.h"
#include "../data/ImageCenter.h"
#include "../shapes/Circle.h"
#include "../systems/Shadow.h"

Character::Character(const std::string &name, const std::string &sprite, const Point &pos, double radius, int max_hp, double speed) :
	name(name), sprite(sprite), radius(radius), hp(max_hp), max_hp(max_hp), speed(speed), flash_timer(0),
	facing(Facing::DOWN), walk_timer(0), walk_time(0), sprite_scale(1), pending_damage(0) {
	shape = std::make_unique<Circle>(pos.x, pos.y, radius);
}

Character::Character(const Character &other) :
	name(other.name), sprite(other.sprite), radius(other.radius), hp(other.hp), max_hp(other.max_hp),
	speed(other.speed), flash_timer(other.flash_timer), facing(other.facing),
	walk_timer(other.walk_timer), walk_time(other.walk_time), sprite_scale(other.sprite_scale), pending_damage(0) {
	shape = std::make_unique<Circle>(other.shape->center_x(), other.shape->center_y(), radius);
}

void
Character::set_position(const Point &pos) {
	shape->update_center_x(pos.x);
	shape->update_center_y(pos.y);
}

void
Character::update_animation() {
	double dt = 1.0 / DataCenter::get_instance()->FPS;
	if(flash_timer > 0) flash_timer -= dt;
	if(walk_timer > 0) {
		walk_timer -= dt;
		walk_time += dt;
	}
}

// 橫的走得比較多就面向左右，不然就面向上下
void
Character::face(double dx, double dy) {
	if(dx == 0 && dy == 0) return;
	if(std::abs(dx) > std::abs(dy)) facing = dx > 0 ? Facing::RIGHT : Facing::LEFT;
	else facing = dy > 0 ? Facing::DOWN : Facing::UP;
}

// 切成很多小步走，衝刺時才不會穿過障礙物。
// x 和 y 分開判斷，這樣斜斜撞到時還可以沿著邊滑過去。
void
Character::move(double dx, double dy, const TileMap &map) {
	// 走超過 1 px 才算在走路（敵人互相推開的時候剛好推 1 px，不算）
	if(dx * dx + dy * dy > 1) walk_timer = 0.1;
	double longest = std::max(std::abs(dx), std::abs(dy));
	int steps = std::max(1, static_cast<int>(std::ceil(longest / 2)));
	for(int i = 0; i < steps; ++i) {
		double old_x = shape->center_x();
		shape->update_center_x(old_x + dx / steps);
		if(map.is_blocked(*shape)) shape->update_center_x(old_x);

		double old_y = shape->center_y();
		shape->update_center_y(old_y + dy / steps);
		if(map.is_blocked(*shape)) shape->update_center_y(old_y);
	}
}

void
Character::take_damage(int damage) {
	pending_damage += std::min(hp, damage); // 只算真的扣掉的血
	hp = std::max(0, hp - damage);
	flash_timer = 0.1;
}

// 面向右邊時沒有另外的圖，用面向左邊的圖左右翻轉
ALLEGRO_BITMAP*
Character::get_image() const {
	std::string direction = "left";
	if(facing == Facing::DOWN) direction = "down";
	if(facing == Facing::UP) direction = "up";
	return ImageCenter::get_instance()->get("./assets/image/" + sprite + "_" + direction + ".png");
}

ALLEGRO_COLOR
Character::get_tint() const {
	if(flash_timer > 0 && !is_dead()) return al_map_rgb(255, 90, 90);
	return al_map_rgb(255, 255, 255);
}

int
Character::take_pending_damage() {
	int damage = pending_damage;
	pending_damage = 0;
	return damage;
}

// (x, y) 是碰撞範圍的中心，圖片的底部對齊碰撞範圍的底部
void
Character::draw_sprite(double x, double y, ALLEGRO_COLOR tint) {
	ALLEGRO_BITMAP *image = get_image();
	double image_w = al_get_bitmap_width(image), image_h = al_get_bitmap_height(image);
	double angle = get_angle();
	double scale_x = sprite_scale, scale_y = sprite_scale, jump = 0;
	if(angle == 0 && walk_timer > 0) {
		// 走路：上下跳，落地時壓扁變寬、跳起來時拉長變窄，身體左右搖一點
		double step = std::sin(walk_time * 12);
		double up = std::abs(step); // 0 是剛落地，1 是跳到最高
		jump = up * 3;
		scale_x *= 1.07 - 0.1 * up;
		scale_y *= 0.92 + 0.12 * up;
		angle = 0.07 * step;
	} else if(angle == 0) {
		// 站著不動：慢慢呼吸，身體微微變高變矮
		double breath = std::sin(al_get_time() * 3 + x * 0.05); // 加上 x，每隻的節奏才不會完全一樣
		scale_y *= 1 + 0.025 * breath;
		scale_x *= 1 - 0.012 * breath;
	}
	// 用縮放後的高度算位置，腳才會一直踩在同一個地方
	double center_y = y + radius - image_h * scale_y / 2 - jump;
	int flags = facing == Facing::RIGHT ? ALLEGRO_FLIP_HORIZONTAL : 0;
	al_draw_tinted_scaled_rotated_bitmap(image, tint, image_w / 2, image_h / 2, x, center_y,
		scale_x, scale_y, angle, flags);
}

void
Character::draw() {
	double x = shape->center_x(), y = shape->center_y();
	// 腳下的影子：走路跳起來時影子變小一點
	double up = walk_timer > 0 ? std::abs(std::sin(walk_time * 12)) : 0;
	draw_shadow(x, y + radius - 2, radius * 2.4 * (1 - 0.15 * up));
	draw_sprite(x, y, get_tint());

	// 頭上的小血條
	double h = al_get_bitmap_height(get_image()) * sprite_scale;
	double bar_w = 32, left = x - bar_w / 2, bar_top = y + radius - h - 10;
	al_draw_filled_rectangle(left, bar_top, left + bar_w, bar_top + 4, al_map_rgb(50, 20, 20));
	al_draw_filled_rectangle(left, bar_top, left + bar_w * hp / max_hp, bar_top + 4, al_map_rgb(90, 210, 90));
}
