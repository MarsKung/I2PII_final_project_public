#ifndef QUEST_H_INCLUDED
#define QUEST_H_INCLUDED

#include <string>

// 村長給的任務：打倒幾隻某種敵人
class Quest
{
public:
	Quest(const std::string &enemy_name, int goal);
	void start() { started = true; }
	void on_kill(const std::string &name); // 有敵人被打倒時呼叫
	bool is_started() const { return started; }
	bool is_done() const { return progress >= goal; }
	bool is_rewarded() const { return rewarded; }
	void set_rewarded() { rewarded = true; }
	const std::string &get_enemy_name() const { return enemy_name; }
	int get_progress() const { return progress; }
	int get_goal() const { return goal; }
private:
	std::string enemy_name; // 和敵人的名字一樣，例如「灰燼狼」
	int goal, progress;
	bool started, rewarded;
};

#endif
