#ifndef DIALOGBOX_H_INCLUDED
#define DIALOGBOX_H_INCLUDED

#include <string>
#include <vector>
#include "UIElement.h"

// 對話框，文字會一個字一個字跑出來
class DialogBox : public UIElement
{
public:
	DialogBox(const std::string &speaker, const std::string &portrait, const std::vector<std::string> &lines); // portrait 是立繪的路徑
	static std::vector<std::string> read_lines(const std::string &path); // 讀台詞檔，一行一句
	void update() override; // 按 E 或左鍵：字還沒跑完就全部顯示，跑完了就換下一句
	void draw() override;
	bool is_finished() const { return now >= lines.size(); }
private:
	size_t get_shown_bytes() const; // 目前顯示到第幾個 byte
private:
	std::string speaker;
	std::string portrait;
	std::vector<std::string> lines;
	size_t now;         // 現在是第幾句
	double shown_chars; // 已經顯示幾個字
};

#endif
