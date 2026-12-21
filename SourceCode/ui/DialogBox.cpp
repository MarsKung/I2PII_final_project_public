#include "DialogBox.h"
#include <fstream>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../Utils.h"
#include "../data/DataCenter.h"
#include "../data/FontCenter.h"
#include "../data/ImageCenter.h"

namespace DialogSetting {
	constexpr double chars_per_second = 25;
}

DialogBox::DialogBox(const std::string &speaker, const std::string &portrait, const std::vector<std::string> &lines) :
	speaker(speaker), portrait(portrait), lines(lines), now(0), shown_chars(0) {}

std::vector<std::string>
DialogBox::read_lines(const std::string &path) {
	std::ifstream fin(path);
	GAME_ASSERT(fin.is_open(), "cannot open dialog: %s.", path.c_str());
	std::vector<std::string> lines;
	std::string line;
	while(std::getline(fin, line)) {
		if(!line.empty()) lines.push_back(line);
	}
	return lines;
}

// UTF-8 的中文字一個字有 3 個 byte，從中間切斷會變亂碼。
// 每個字只有第一個 byte 不是 10xxxxxx，所以數這種 byte 就知道有幾個字
size_t
DialogBox::get_shown_bytes() const {
	const std::string &line = lines[now];
	int chars = 0;
	for(size_t i = 0; i < line.size(); ++i) {
		bool is_first_byte = (line[i] & 0xC0) != 0x80;
		if(is_first_byte && ++chars > shown_chars) return i;
	}
	return line.size();
}

void
DialogBox::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(is_finished()) return;
	shown_chars += DialogSetting::chars_per_second / DC->FPS;
	if(!DC->key_pressed[ALLEGRO_KEY_E] && !DC->mouse_pressed[1]) return;
	if(get_shown_bytes() < lines[now].size()) {
		shown_chars = lines[now].size(); // 字數一定比 byte 數少，所以這樣會全部顯示
	} else {
		++now;
		shown_chars = 0;
	}
}

void
DialogBox::draw() {
	if(is_finished()) return;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_COLOR white = al_map_rgb(255, 255, 255);
	double left = 40, top = 400, right = DC->window_width - 40, bottom = 540;

	al_draw_filled_rectangle(left, top, right, bottom, al_map_rgba(15, 12, 18, 235));
	al_draw_rectangle(left, top, right, bottom, al_map_rgb(220, 180, 120), 2);
	ALLEGRO_BITMAP *image = ImageCenter::get_instance()->get(portrait);
	al_draw_bitmap(image, left + 66 - al_get_bitmap_width(image) / 2.0, bottom - 20 - al_get_bitmap_height(image), 0);
	al_draw_text(FC->noto_sans[FontSize::MEDIUM], al_map_rgb(255, 190, 110), left + 136, top + 16, 0, speaker.c_str());
	std::string text = lines[now].substr(0, get_shown_bytes());
	al_draw_text(FC->noto_sans[FontSize::MEDIUM], white, left + 136, top + 56, 0, text.c_str());
	al_draw_text(FC->noto_sans[FontSize::SMALL], al_map_rgb(170, 170, 170), right - 14, bottom - 28, ALLEGRO_ALIGN_RIGHT, "按 E 繼續");
}
