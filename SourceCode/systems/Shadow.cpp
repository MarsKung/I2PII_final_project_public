#include "Shadow.h"
#include <allegro5/allegro_primitives.h>

void
draw_shadow(double x, double y, double width, float darkness) {
	// 預設的混色方式要先把 RGB 乘上透明度，黑色的 RGB 本來就是 0
	al_draw_filled_ellipse(x, y, width / 2, width / 6, al_map_rgba_f(0, 0, 0, darkness));
}
