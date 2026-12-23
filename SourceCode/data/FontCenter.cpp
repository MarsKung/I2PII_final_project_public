#include "FontCenter.h"
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <allegro5/allegro.h>
#include <allegro5/allegro_ttf.h>
#include "../Utils.h"

void
FontCenter::init(double scale) {
	this->scale = scale;
	for(int size : {FontSize::SMALL, FontSize::MEDIUM, FontSize::LARGE, FontSize::TITLE}) {
		int real_size = std::max(1, static_cast<int>(std::lround(size * scale)));
		noto_sans[size] = al_load_ttf_font("./assets/font/NotoSansTC-Bold.otf", real_size, 0);
		GAME_ASSERT(noto_sans[size] != nullptr, "cannot load font.");
	}
}

void
FontCenter::set_scale(double scale) {
	if(std::fabs(scale - this->scale) < 0.01) return;
	destroy_fonts();
	init(scale);
}

void
FontCenter::destroy_fonts() {
	for(auto &[size, font] : noto_sans)
		al_destroy_font(font);
	noto_sans.clear();
}

FontCenter::~FontCenter() {
	// GAME_ASSERT 結束遊戲時 Allegro 已經先把字型清掉了，不能再清一次
	if(!al_is_system_installed()) return;
	destroy_fonts();
}

// 字型是放大 scale 倍載入的，所以畫的時候先縮小 scale 倍，
// 之後整個畫面再放大 scale 倍，剛好一個字的像素對到螢幕的一個像素，字就很清楚
void
draw_text(const ALLEGRO_FONT *font, ALLEGRO_COLOR color, float x, float y, int flags, const char *text) {
	double scale = FontCenter::get_instance()->get_scale();
	ALLEGRO_TRANSFORM old = *al_get_current_transform(), t;
	al_identity_transform(&t);
	al_scale_transform(&t, 1 / scale, 1 / scale);
	al_translate_transform(&t, x, y);
	al_compose_transform(&t, &old);
	al_use_transform(&t);
	al_draw_text(font, color, 0, 0, flags, text);
	al_use_transform(&old);
}

void
draw_textf(const ALLEGRO_FONT *font, ALLEGRO_COLOR color, float x, float y, int flags, const char *format, ...) {
	char text[1024];
	va_list args;
	va_start(args, format);
	vsnprintf(text, sizeof(text), format, args);
	va_end(args);
	draw_text(font, color, x, y, flags, text);
}

double
get_text_width(const ALLEGRO_FONT *font, const char *text) {
	return al_get_text_width(font, text) / FontCenter::get_instance()->get_scale();
}

double
get_font_line_height(const ALLEGRO_FONT *font) {
	return al_get_font_line_height(font) / FontCenter::get_instance()->get_scale();
}
