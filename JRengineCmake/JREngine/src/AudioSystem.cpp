#include "AudioSystem.h"
#include "AudioSystem.h"

#include <iostream>
namespace JR {


    AudioSystem::~AudioSystem()
    {
        Shutdown();
    }

    bool AudioSystem::Init(int poolSize)
    {

        if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            std::cout << "SDL_InitSubSystem failed: " << SDL_GetError() << "\n";
            return false;
        }
        
        if (!MIX_Init()) {
            std::cout << "MIX_init failed" << SDL_GetError() << "\n";
        }
       
        musicmixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (!musicmixer) {
            std::cerr << "MIX_CreateMixerDevice failed: " << SDL_GetError() << "\n";
            return false;
        }

        // Create a dedicated track for background music
        musictrack = MIX_CreateTrack(musicmixer);
        return musictrack != nullptr;
    }
    void AudioSystem::Shutdown()
    {
     
    }
    bool AudioSystem::LoadAudio(const std::string& name, const std::string& filepath,bool sfx) {
        MIX_Audio* audio = MIX_LoadAudio(musicmixer, filepath.c_str(), sfx);
        if (!audio) {
            if (!audio) {
                std::cout << "Failed to load " << filepath << ": " << SDL_GetError() << "\n";
                return false;
            }
        }
        audiomap[name] = audio;
        return true;
    }
  


    void AudioSystem::PlaySoundEffect(const std::string& name) {
        auto sound = audiomap.find(name);
        if (sound != audiomap.end()) {
         
            MIX_PlayAudio(musicmixer, sound->second);
            return;
        }

    }

    void AudioSystem::PlayBackgroundMusic(const std::string& name, float volume)
    {
        auto sound = audiomap.find(name);
        if (sound == audiomap.end()) {
            std::cout << "Cannot find the music\n";
            return;
        }
        MIX_SetTrackAudio(musictrack, sound->second);
        MIX_SetTrackGain(musictrack, volume);

        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1); // -1 means it will loop forever
        MIX_PlayTrack(musictrack, props);
        SDL_DestroyProperties(props);
    }
  
}
