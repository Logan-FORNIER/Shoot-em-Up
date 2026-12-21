#pragma once
#include "Config.h"
#include <SDL3_mixer/SDL_mixer.h>

enum class SoundId
{
	Bgm,
	Shoot,
	Missile,
	Hit,
	Explosion,
	Count
};

class AudioManager
{
private:
	static const int SFX_TRACK_COUNT = 8;
	static const int SOUND_COUNT = static_cast<int>(SoundId::Count);

	MIX_Mixer* m_mixer = nullptr;
	MIX_Track* m_musicTrack = nullptr;
	MIX_Track* m_sfxTracks[SFX_TRACK_COUNT] = {};
	int m_nextSfxTrack = 0;

	MIX_Audio* m_sounds[SOUND_COUNT] = {};

	float m_musicVolume = 0.5f;
	float m_sfxVolume = 0.8f;

public:
	AudioManager() {}
	~AudioManager();

	bool Init(const Config& config);
	void PlayMusic(SoundId id);
	void PlaySfx(SoundId id);

	void SetMusicVolume(float volume);
	void SetSfxVolume(float volume);
	float GetMusicVolume() const { return m_musicVolume; }
	float GetSfxVolume() const { return m_sfxVolume; }

	void PauseMusic();
	void ResumeMusic();
	void Shutdown();
};
