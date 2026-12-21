#include "AudioCenter.h"
#include <algorithm>
#include <allegro5/allegro.h>
#include <allegro5/allegro_acodec.h>
#include "../Utils.h"

void
AudioCenter::init() {
	enabled = al_install_audio() && al_init_acodec_addon() && al_reserve_samples(16);
	if(!enabled) debug_log("<AudioCenter> no audio device, the game will be silent.\n");
}

AudioCenter::~AudioCenter() {
	// GAME_ASSERT 結束遊戲時 Allegro 已經先清掉了，不能再清一次
	if(!al_is_system_installed() || !al_is_audio_installed()) return;
	if(music) al_destroy_audio_stream(music);
	for(auto &[name, sample] : sounds) al_destroy_sample(sample);
}

void
AudioCenter::play_music(const std::string &path) {
	if(!enabled || path == music_path) return;
	if(music) al_destroy_audio_stream(music);
	music_path = path;
	music = al_load_audio_stream(path.c_str(), 4, 2048);
	GAME_ASSERT(music != nullptr, "cannot load music: %s.", path.c_str());
	al_set_audio_stream_playmode(music, ALLEGRO_PLAYMODE_LOOP);
	al_attach_audio_stream_to_mixer(music, al_get_default_mixer());
	update_music_gain();
}

void
AudioCenter::set_music_paused(bool paused) {
	if(music) al_set_audio_stream_playing(music, !paused);
}

void
AudioCenter::set_fade(double fade) {
	this->fade = fade;
	update_music_gain();
}

void
AudioCenter::set_music_volume(double volume) {
	music_volume = std::max(0.0, std::min(1.0, volume));
	update_music_gain();
}

void
AudioCenter::set_sound_volume(double volume) {
	sound_volume = std::max(0.0, std::min(1.0, volume));
}

void
AudioCenter::update_music_gain() {
	if(music) al_set_audio_stream_gain(music, music_volume * (1 - fade));
}

// 第一次放的時候才讀檔，之後都用同一個 ALLEGRO_SAMPLE
void
AudioCenter::play_sound(const std::string &name) {
	if(!enabled || sound_volume <= 0) return;
	if(sounds.count(name) == 0) {
		std::string path = "./assets/sound/" + name + ".wav";
		sounds[name] = al_load_sample(path.c_str());
		GAME_ASSERT(sounds[name] != nullptr, "cannot load sound: %s.", path.c_str());
	}
	al_play_sample(sounds[name], sound_volume, 0, 1, ALLEGRO_PLAYMODE_ONCE, nullptr);
}
