#ifndef FONTCENTER_H_INCLUDED
#define FONTCENTER_H_INCLUDED

#include <map>
#include <allegro5/allegro_font.h>

namespace FontSize
{
	constexpr int SMALL = 14, MEDIUM = 22, LARGE = 44, TITLE = 72;
}

// 載入並保管字型，用字的大小當 key
class FontCenter
{
public:
	static FontCenter *get_instance() {
		static FontCenter FC;
		return &FC;
	}
	~FontCenter();
	void init();
public:
	std::map<int, ALLEGRO_FONT*> noto_sans;
private:
	FontCenter() {}
};

#endif
