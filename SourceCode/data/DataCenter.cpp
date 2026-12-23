#include "DataCenter.h"
#include <cstring>

DataCenter::DataCenter() : FPS(60), window_width(min_window_width), window_height(640), mouse(0, 0) {
	clear_input();
}

void
DataCenter::clear_pressed() {
	memset(key_pressed, 0, sizeof(key_pressed));
	memset(mouse_pressed, 0, sizeof(mouse_pressed));
}

void
DataCenter::clear_input() {
	memset(key_state, 0, sizeof(key_state));
	memset(mouse_state, 0, sizeof(mouse_state));
	clear_pressed();
}
