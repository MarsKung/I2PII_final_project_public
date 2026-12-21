#define ALLEGRO_NO_MAGIC_MAIN
#include "Game.h"

int real_main(int argc, char **argv) {
	Game game;
	game.execute();
	return 0;
}

int main(int argc, char **argv) {
	return al_run_main(argc, argv, real_main);
}
