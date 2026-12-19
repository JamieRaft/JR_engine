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
        //Checks if the device running the program has audio exits if not

        if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            std::cout << "SDL_InitSubSystem failed: " << SDL_GetError() << "\n";
            return false;
        }
        //checks if it can initalise a mixer and if it can it creates a mixer
        
        if (!MIX_Init()) {
            std::cout << "MIX_init failed" << SDL_GetError() << "\n";
        }
       
        musicmixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (!musicmixer) {
            std::cerr << "MIX_CreateMixerDevice failed: " << SDL_GetError() << "\n";
            return false;
        }

        // Creates a dedicated track for background music
        musictrack = MIX_CreateTrack(musicmixer);
        // if everything initalises correctly audio is on
        Audio = true;
        return musictrack != nullptr;
    }

   


    void AudioSystem::PlaySoundEffect(const std::string& name,JR::ResourceManager& resources) {
       // in Resource manager find the correct audio then if audio and the sound exist play it
        auto sound = resources.GetAudio(name);
        if (sound && Audio) {
         
            MIX_PlayAudio(musicmixer, sound);
            return;
        }

    }

    void AudioSystem::PlayBackgroundMusic(const std::string& name, float volume, JR::ResourceManager& resources,int loops)
    {
        // finds the audio from the resource manager then sets it to the mixer with the desired volume and how many times you want it to loop(to loop infinetly use -1)
        auto sound = resources.GetAudio(name);
        if (!sound || !Audio) {
            std::cout << "Cannot find the music\n";
            return;
        }
        MIX_SetTrackAudio(musictrack, sound);
        MIX_SetTrackGain(musictrack, volume);

        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, loops); 
        MIX_PlayTrack(musictrack, props);
        SDL_DestroyProperties(props);
    }
  
}
