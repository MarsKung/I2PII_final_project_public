#include "Quest.h"

Quest::Quest(const std::string &enemy_name, int goal) :
	enemy_name(enemy_name), goal(goal), progress(0), started(false), rewarded(false) {}

void
Quest::on_kill(const std::string &name) {
	if(started && name == enemy_name && progress < goal) ++progress;
}
