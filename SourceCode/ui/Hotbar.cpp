#include "Hotbar.h"
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "../data/FontCenter.h"
#include "../turrets/Turret.h"

namespace HotbarSetting {
	constexpr double width = 84, height = 60, gap = 8;
}

void
Hotbar::draw() {
	ALLEGRO_FONT *font = FontCenter::get_instance()->noto_sans[FontSize::SMALL];
	const TurretType types[] = {TurretType::ARROW, TurretType::CANNON, TurretType::POISON};
	for(int i = 0; i < 3; ++i) {
		int cost = Turret::get_cost(types[i]);
		bool usable = enabled && hero.get_energy() >= cost;
		double left = x + i * (HotbarSetting::width + HotbarSetting::gap), center = left + HotbarSetting::width / 2;
		double right = left + HotbarSetting::width, bottom = y + HotbarSetting::height;

		al_draw_filled_rectangle(left, y, right, bottom, usable ? al_map_rgb(120, 75, 45) : al_map_rgb(60, 60, 60));
		al_draw_rectangle(left, y, right, bottom, al_map_rgb(200, 200, 200), 1);
		ALLEGRO_COLOR color = usable ? al_map_rgb(255, 255, 255) : al_map_rgb(140, 140, 140);
		al_draw_textf(font, color, center, y + 8, ALLEGRO_ALIGN_CENTRE, "%d %s", i + 1, Turret::get_name(types[i]).c_str());
		al_draw_textf(font, color, center, y + 32, ALLEGRO_ALIGN_CENTRE, "Lv%d 能量%d", hero.get_turret_level(types[i]), cost);
	}
}
