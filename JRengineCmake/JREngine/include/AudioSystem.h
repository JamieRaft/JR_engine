#pragma once
#include <SDL3/SDL.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
namespace JR {
    struct SoundClip {
        Uint8* buffer = nullptr;
        Uint32 length = 0;

        SoundClip() = default;
        ~SoundClip();

        // Prevent double-freeing the SDL_malloc'd buffer
        SoundClip(const SoundClip&) = delete;
        SoundClip& operator=(const SoundClip&) = delete;
    };
    class AudioSystem {
    public:
        AudioSystem() = default;
        ~AudioSystem();

        bool Init(int poolSize = 16);
        void Shutdown();

        bool LoadWav(const std::string& name, const std::string& filepath);
        void UnloadSound(const std::string& name);

        void PlaySound(const std::string& name, float volume = 1.0f, float pitch = 1.0f);
        void StopAll();
        void SetMasterVolume(float volume);

    private:
        SDL_AudioDeviceID m_DeviceId = 0;
        SDL_AudioSpec m_EngineSpec{};
        std::unordered_map<std::string, std::unique_ptr<SoundClip>> m_Clips;
        std::vector<SDL_AudioStream*> m_StreamPool;
    };
}



