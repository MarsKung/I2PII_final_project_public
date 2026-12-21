#include "FontCenter.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_ttf.h>
#include "../Utils.h"

void
FontCenter::init() {
	for(int size : {FontSize::SMALL, FontSize::MEDIUM, FontSize::LARGE, FontSize::TITLE}) {
		noto_sans[size] = al_load_ttf_font("./assets/font/NotoSansTC-Bold.otf", size, 0);
		GAME_ASSERT(noto_sans[size] != nullptr, "cannot load font.");
	}
}

FontCenter::~FontCenter() {
	// GAME_ASSERT 結束遊戲時 Allegro 已經先把字型清掉了，不能再清一次
	if(!al_is_system_installed()) return;
	for(auto &[size, font] : noto_sans)
		al_destroy_font(font);
}
