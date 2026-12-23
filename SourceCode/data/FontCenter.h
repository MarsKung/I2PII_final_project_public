#ifndef FONTCENTER_H_INCLUDED
#define FONTCENTER_H_INCLUDED

#include <map>
#include <allegro5/allegro_font.h>

namespace FontSize
{
	constexpr int SMALL = 14, MEDIUM = 22, LARGE = 44, TITLE = 72;
}

// 載入並保管字型，用字的大小當 key
// 視窗放大 scale 倍時，字型也用 scale 倍的大小載入，字才不會糊。
// 所以畫字要用下面的 draw_text，不要直接用 al_draw_text。
class FontCenter
{
public:
	static FontCenter *get_instance() {
		static FontCenter FC;
		return &FC;
	}
	~FontCenter();
	void init(double scale);      // 用 scale 倍的大小載入字型
	void set_scale(double scale); // 視窗大小改變時呼叫，倍數變了才重新載入
	double get_scale() const { return scale; }
public:
	std::map<int, ALLEGRO_FONT*> noto_sans;
private:
	FontCenter() : scale(1) {}
	void destroy_fonts();
	double scale;
};

// 和 al_draw_text、al_draw_textf、al_get_text_width、al_get_font_line_height 一樣，
// 只是會把放大載入的字型縮回原本的大小，座標照舊用 960 × 640 的座標
void draw_text(const ALLEGRO_FONT *font, ALLEGRO_COLOR color, float x, float y, int flags, const char *text);
void draw_textf(const ALLEGRO_FONT *font, ALLEGRO_COLOR color, float x, float y, int flags, const char *format, ...);
double get_text_width(const ALLEGRO_FONT *font, const char *text);
double get_font_line_height(const ALLEGRO_FONT *font);

#endif
