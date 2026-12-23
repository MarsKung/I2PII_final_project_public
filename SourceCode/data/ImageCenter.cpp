#include "ImageCenter.h"
#include <allegro5/allegro.h>
#include <allegro5/bitmap_io.h>
#include "../Utils.h"

double
image_width(ALLEGRO_BITMAP *bitmap) {
	return al_get_bitmap_width(bitmap) / ImageSetting::scale;
}

double
image_height(ALLEGRO_BITMAP *bitmap) {
	return al_get_bitmap_height(bitmap) / ImageSetting::scale;
}

void
draw_image(ALLEGRO_BITMAP *bitmap, double x, double y, int flags) {
	draw_tinted_image(bitmap, al_map_rgb(255, 255, 255), x, y, flags);
}

void
draw_tinted_image(ALLEGRO_BITMAP *bitmap, ALLEGRO_COLOR tint, double x, double y, int flags) {
	al_draw_tinted_scaled_bitmap(bitmap, tint, 0, 0, al_get_bitmap_width(bitmap), al_get_bitmap_height(bitmap),
		x, y, image_width(bitmap), image_height(bitmap), flags);
}

void
draw_rotated_image(ALLEGRO_BITMAP *bitmap, ALLEGRO_COLOR tint, double x, double y,
	double scale_x, double scale_y, double angle, int flags) {
	// 中心點用圖片實際的像素算，縮放倍率再除以 ImageSetting::scale
	al_draw_tinted_scaled_rotated_bitmap(bitmap, tint, al_get_bitmap_width(bitmap) / 2.0, al_get_bitmap_height(bitmap) / 2.0,
		x, y, scale_x / ImageSetting::scale, scale_y / ImageSetting::scale, angle, flags);
}

ImageCenter::~ImageCenter() {
	for(auto &[path, bitmap] : bitmaps) {
		al_destroy_bitmap(bitmap);
	}
}

/**
 * @brief The getter function searches if a bitmap is loaded and return the bitmap. If not loaded, it will try to load the image and return.
 * @details If the respective image does not exist, it will immediately call GAME_ASSERT and terminate the game. This exception can be handled in various ways. e.g. load a "missing texture" when an image fails to load.
 * @param path the image path.
 * @return The curresponding loaded ALLEGRO_BITMAP* instance.
 */
ALLEGRO_BITMAP*
ImageCenter::get(const std::string &path) {
	std::map<std::string, ALLEGRO_BITMAP*>::iterator it = bitmaps.find(path);
	if(it == bitmaps.end()) {
		// 畫面放大、角色縮放旋轉時用線性內插，圖片邊緣才不會一格一格的
		int old_flags = al_get_new_bitmap_flags();
		al_set_new_bitmap_flags(old_flags | ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
		ALLEGRO_BITMAP *bitmap = al_load_bitmap(path.c_str());
		al_set_new_bitmap_flags(old_flags);
		GAME_ASSERT(bitmap != nullptr, "cannot find image: %s.", path.c_str());
		bitmaps[path] = bitmap;
		return bitmap;
	} else {
		return it->second;
	}
}

/**
 * @brief Remove a bitmap.
 * @param path the image path.
 * @return True if the bitmap of the path is removed. False if the bitmap does not exist.
 */
bool
ImageCenter::erase(const std::string &path) {
	std::map<std::string, ALLEGRO_BITMAP*>::iterator it = bitmaps.find(path);
	if (it == bitmaps.end()) {
		return false;
	}
	ALLEGRO_BITMAP *bitmap = it->second;
	al_destroy_bitmap(bitmap);
	bitmaps.erase(it);
	return true;
}
