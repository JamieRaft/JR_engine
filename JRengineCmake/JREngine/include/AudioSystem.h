#pragma once
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
namespace JR {

    class AudioSystem {
    public:
        AudioSystem() = default;
        ~AudioSystem();

        bool Init(int poolSize = 16);
        void Shutdown();

        bool LoadAudio(const std::string& name, const std::string& filepath, bool Sfx);
       

        void PlaySoundEffect(const std::string& name);
        void PlayBackgroundMusic(const std::string& name, float volume);


    private:
        MIX_Mixer* musicmixer;
        MIX_Track* musictrack;
        std::unordered_map<std::string, MIX_Audio*> audiomap;
    };
}



