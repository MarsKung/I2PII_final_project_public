#ifndef AUDIOCENTER_H_INCLUDED
#define AUDIOCENTER_H_INCLUDED

#include <map>
#include <string>
#include <allegro5/allegro_audio.h>

// 放背景音樂和音效。背景音樂同時只有一首，用串流播放（不用整首讀進記憶體）
class AudioCenter
{
public:
	static AudioCenter *get_instance() {
		static AudioCenter AC;
		return &AC;
	}
	~AudioCenter();
	void init(); // 電腦沒有音效裝置的話就不放聲音，遊戲照樣可以玩
	void play_music(const std::string &path); // 已經在放同一首的話什麼都不做
	void set_music_paused(bool paused);
	void set_fade(double fade); // 換場景時畫面變黑，音樂也跟著變小聲。0 是正常，1 是沒聲音
	void play_sound(const std::string &name); // name 是 assets/sound 裡的檔名，不含 .wav
	// 音量是 0 到 1
	double get_music_volume() const { return music_volume; }
	double get_sound_volume() const { return sound_volume; }
	void set_music_volume(double volume);
	void set_sound_volume(double volume);
private:
	AudioCenter() : enabled(false), music(nullptr), music_volume(0.6), sound_volume(0.8), fade(0) {}
	void update_music_gain();
private:
	bool enabled;
	ALLEGRO_AUDIO_STREAM *music;
	std::string music_path;
	std::map<std::string, ALLEGRO_SAMPLE*> sounds;
	double music_volume, sound_volume, fade;
};

#endif
