#include "AudioSystem.h"



#include <iostream>
namespace JR {


    AudioSystem::~AudioSystem()
    {
       
    }

    MIX_Mixer* AudioSystem::GetMixer()
    {
        return musicmixer;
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
        Audio = true;
        return musictrack != nullptr;
    }

   


    void AudioSystem::PlaySoundEffect(const std::string& name,JR::ResourceManager& resources) {
        auto sound = resources.GetAudio(name);
        if (sound && Audio) {
         
            MIX_PlayAudio(musicmixer, sound);
            return;
        }

    }

    void AudioSystem::PlayBackgroundMusic(const std::string& name, float volume, JR::ResourceManager& resources)
    {
        auto sound = resources.GetAudio(name);
        if (!sound || !Audio) {
            std::cout << "Cannot find the music\n";
            return;
        }
        MIX_SetTrackAudio(musictrack, sound);
        MIX_SetTrackGain(musictrack, volume);

        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, -1); // -1 means it will loop forever
        MIX_PlayTrack(musictrack, props);
        SDL_DestroyProperties(props);
    }
  
}
