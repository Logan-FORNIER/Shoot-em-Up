#include "AudioManager.h"
#include <iostream>

AudioManager::~AudioManager()
{
	Shutdown();
}

bool AudioManager::Init(const Config& config)
{
	if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
		std::cout << "Init SDL Audio impossible : " << SDL_GetError() << std::endl;
		return false;
	}

	if (!MIX_Init()) {
		std::cout << "Init SDL3_mixer impossible : " << SDL_GetError() << std::endl;
		return false;
	}

	m_mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
	if (!m_mixer) {
		std::cout << "Creation mixer impossible : " << SDL_GetError() << std::endl;
		MIX_Quit();
		return false;
	}

	m_musicTrack = MIX_CreateTrack(m_mixer);
	for (int i = 0; i < SFX_TRACK_COUNT; ++i) {
		m_sfxTracks[i] = MIX_CreateTrack(m_mixer);
	}

	m_sounds[static_cast<int>(SoundId::Bgm)] = MIX_LoadAudio(m_mixer, config.GetString("AUDIO_BGM_PATH", "").c_str(), false);
	m_sounds[static_cast<int>(SoundId::Shoot)] = MIX_LoadAudio(m_mixer, config.GetString("AUDIO_SHOOT_PATH", "").c_str(), true);
	m_sounds[static_cast<int>(SoundId::Missile)] = MIX_LoadAudio(m_mixer, config.GetString("AUDIO_MISSILE_PATH", "").c_str(), true);
	m_sounds[static_cast<int>(SoundId::Hit)] = MIX_LoadAudio(m_mixer, config.GetString("AUDIO_HIT_PATH", "").c_str(), true);
	m_sounds[static_cast<int>(SoundId::Explosion)] = MIX_LoadAudio(m_mixer, config.GetString("AUDIO_EXPLOSION_PATH", "").c_str(), true);

	return true;
}

void AudioManager::PlayMusic(SoundId id)
{
	int index = static_cast<int>(id);
	if (!m_musicTrack || index < 0 || index >= SOUND_COUNT || !m_sounds[index]) {
		return;
	}

	MIX_SetTrackAudio(m_musicTrack, m_sounds[index]);
	MIX_SetTrackGain(m_musicTrack, m_musicVolume);

	SDL_PropertiesID props = SDL_CreateProperties();
	SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
	MIX_PlayTrack(m_musicTrack, props);
	SDL_DestroyProperties(props);
}

void AudioManager::PlaySfx(SoundId id)
{
	int index = static_cast<int>(id);
	if (index < 0 || index >= SOUND_COUNT || !m_sounds[index]) {
		return;
	}

	MIX_Track* track = m_sfxTracks[m_nextSfxTrack];
	m_nextSfxTrack++;
	if (m_nextSfxTrack >= SFX_TRACK_COUNT) {
		m_nextSfxTrack = 0;
	}
	if (!track) {
		return;
	}

	MIX_SetTrackAudio(track, m_sounds[index]);
	MIX_SetTrackGain(track, m_sfxVolume);
	MIX_PlayTrack(track, 0);
}

void AudioManager::SetMusicVolume(float volume)
{
	if (volume < 0.0f) { volume = 0.0f; }
	if (volume > 1.0f) { volume = 1.0f; }
	m_musicVolume = volume;

	if (m_musicTrack) {
		MIX_SetTrackGain(m_musicTrack, m_musicVolume);
	}
}

void AudioManager::SetSfxVolume(float volume)
{
	if (volume < 0.0f) { volume = 0.0f; }
	if (volume > 1.0f) { volume = 1.0f; }
	m_sfxVolume = volume;

	for (int i = 0; i < SFX_TRACK_COUNT; ++i) {
		if (m_sfxTracks[i]) {
			MIX_SetTrackGain(m_sfxTracks[i], m_sfxVolume);
		}
	}
}

void AudioManager::PauseMusic()
{
	if (m_musicTrack) {
		MIX_PauseTrack(m_musicTrack);
	}
}

void AudioManager::ResumeMusic()
{
	if (m_musicTrack) {
		MIX_ResumeTrack(m_musicTrack);
	}
}

void AudioManager::Shutdown()
{
	if (m_musicTrack) {
		MIX_DestroyTrack(m_musicTrack);
		m_musicTrack = nullptr;
	}

	for (int i = 0; i < SFX_TRACK_COUNT; ++i) {
		if (m_sfxTracks[i]) {
			MIX_DestroyTrack(m_sfxTracks[i]);
			m_sfxTracks[i] = nullptr;
		}
	}

	for (int i = 0; i < SOUND_COUNT; ++i) {
		if (m_sounds[i]) {
			MIX_DestroyAudio(m_sounds[i]);
			m_sounds[i] = nullptr;
		}
	}

	if (m_mixer) {
		MIX_DestroyMixer(m_mixer);
		m_mixer = nullptr;
		MIX_Quit();
	}
}
