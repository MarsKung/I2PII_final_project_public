#ifndef IMAGECENTER_H_INCLUDED
#define IMAGECENTER_H_INCLUDED

#include <map>
#include <string>
#include <allegro5/bitmap.h>
#include <allegro5/color.h>

namespace ImageSetting {
	// assets/image 裡的圖都存成 2 倍大（art_tools/build_assets.py 的 SCALE），畫的時候再縮回來。
	// 螢幕縮放 200% 時一個圖片像素剛好對到一個螢幕像素，所以是清楚的，不會被拉大變糊
	constexpr double scale = 2;
}

// 下面這幾個都用「遊戲裡的大小」（圖片實際大小 ÷ ImageSetting::scale），
// 所以其他程式照舊用 960 × 640 的座標想就好。小地圖這種程式自己畫的圖不是 2 倍大，不能用這些
double image_width(ALLEGRO_BITMAP *bitmap);
double image_height(ALLEGRO_BITMAP *bitmap);
void draw_image(ALLEGRO_BITMAP *bitmap, double x, double y, int flags = 0); // (x, y) 是左上角
void draw_tinted_image(ALLEGRO_BITMAP *bitmap, ALLEGRO_COLOR tint, double x, double y, int flags = 0);
// 以圖片中心為準，畫在 (x, y)，放大 scale_x、scale_y 倍，轉 angle 弧度
void draw_rotated_image(ALLEGRO_BITMAP *bitmap, ALLEGRO_COLOR tint, double x, double y,
	double scale_x, double scale_y, double angle, int flags = 0);

/**
 * @brief Stores and manages bitmaps.
 * @details ImageCenter loads bitmap data dynamically and persistently. That is, an image will only be loaded when demanded by getter function, and will be stored inside memory once loaded.
 * This center does not free any bitmap as long as the game is running. You can manually free bitmaps that will not be used again if you want to reduce the memory usage.
 */
class ImageCenter
{
public:
	static ImageCenter *get_instance() {
		static ImageCenter IC;
		return &IC;
	}
	~ImageCenter();
	ALLEGRO_BITMAP *get(const std::string &path);
	ALLEGRO_BITMAP *get(const char *path) { return get(std::string{path}); }
	bool erase(const std::string &path);
private:
	ImageCenter() {}
	/**
	 * @brief All loaded bitmaps are stored in this map container.
	 * @details The key object of this map is the image path. Make sure the path must be the same if the same image will be queried multiple times, otherwise the image will be duplicately loaded.
	 */
	std::map<std::string, ALLEGRO_BITMAP*> bitmaps;
};

#endif
