#include "Scene.h"
#include <algorithm>
#include "../data/DataCenter.h"

Scene::Scene(const std::string &config_path, Hero &hero) :
	config(config_path),
	map(config),
	camera(DataCenter::get_instance()->window_width, DataCenter::get_instance()->window_height - Hud::HEIGHT),
	hero(hero),
	portal(map.find('D')),
	hud(hero),
	finished(false) {
	hero.enter(map.find('P'));
	update_camera();
}

void
Scene::draw_sorted(std::vector<Object*> objects) {
	// stable_sort：y 一樣的時候維持原本的順序，畫面才不會一直閃
	std::stable_sort(objects.begin(), objects.end(), [](const Object *a, const Object *b) {
		return a->shape->center_y() < b->shape->center_y();
	});
	for(Object *object : objects) object->draw();
}

void
Scene::fit_camera() {
	DataCenter *DC = DataCenter::get_instance();
	camera.set_view_size(DC->window_width, DC->window_height - Hud::HEIGHT);
	camera.follow(hero.get_position(), map.get_width(), map.get_height());
}

void
Scene::update_camera() {
	fit_camera();
	camera.update_shake();
}
