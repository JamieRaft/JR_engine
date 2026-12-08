#include "AudioSystem.h"

#include <iostream>
namespace JR {
    SoundClip::~SoundClip()
    {
        if (buffer) {
            SDL_free(buffer);
            buffer = nullptr;
        }
    }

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

        // Standardize on 32-bit float, stereo, 48kHz for zero-overhead stream reuse
        m_EngineSpec.format = SDL_AUDIO_F32;
        m_EngineSpec.channels = 2;
        m_EngineSpec.freq = 48000;

        m_DeviceId = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &m_EngineSpec);
        if (m_DeviceId == 0) {
            std::cout << "SDL_OpenAudioDevice failed: " << SDL_GetError() << "\n";
            return false;
        }

        // Pre-allocate and bind persistent streams
        m_StreamPool.reserve(poolSize);
        for (int i = 0; i < poolSize; ++i) {
            SDL_AudioStream* stream = SDL_CreateAudioStream(&m_EngineSpec, &m_EngineSpec);
            if (stream) {
                SDL_BindAudioStream(m_DeviceId, stream);
                m_StreamPool.push_back(stream);
            }
        }

        return !m_StreamPool.empty();
    }
    void AudioSystem::Shutdown()
    {
        for (SDL_AudioStream* stream : m_StreamPool) {
            if (stream) {
                SDL_DestroyAudioStream(stream);
            }
        }
        m_StreamPool.clear();
        m_Clips.clear();

        if (m_DeviceId != 0) {
            SDL_CloseAudioDevice(m_DeviceId);
            m_DeviceId = 0;
        }

        if (SDL_WasInit(SDL_INIT_AUDIO)) {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
        }
    }
    bool AudioSystem::LoadWav(const std::string& name, const std::string& filepath) {
        SDL_AudioSpec wavSpec{};
        Uint8* wavBuffer = nullptr;
        Uint32 wavLength = 0;

        if (!SDL_LoadWAV(filepath.c_str(), &wavSpec, &wavBuffer, &wavLength)) {
            std::cerr << "Failed to load WAV (" << filepath << "): " << SDL_GetError() << "\n";
            return false;
        }

        auto clip = std::make_unique<SoundClip>();
        int dstLen = 0;

        // Convert WAV into the engine's standard audio format once on load
        if (!SDL_ConvertAudioSamples(&wavSpec, wavBuffer, static_cast<int>(wavLength),
            &m_EngineSpec, &clip->buffer, &dstLen)) {
            std::cerr << "Failed to convert WAV (" << filepath << "): " << SDL_GetError() << "\n";
            SDL_free(wavBuffer);
            return false;
        }

        SDL_free(wavBuffer);
        clip->length = static_cast<Uint32>(dstLen);
        m_Clips[name] = std::move(clip);
        return true;
    }
    void AudioSystem::UnloadSound(const std::string& name) {
        m_Clips.erase(name);
    }


    void AudioSystem::PlaySound(const std::string& name, float volume, float pitch) {
        auto it = m_Clips.find(name);
        if (it == m_Clips.end()) return;

        SoundClip* clip = it->second.get();

        for (SDL_AudioStream* stream : m_StreamPool) {
            // Find a stream that has finished playing all queued bytes
            if (SDL_GetAudioStreamAvailable(stream) == 0) {
                SDL_ClearAudioStream(stream); // Reset any leftover flushed state
                SDL_SetAudioStreamGain(stream, volume);
                SDL_SetAudioStreamFrequencyRatio(stream, pitch);

                SDL_PutAudioStreamData(stream, clip->buffer, static_cast<int>(clip->length));
                SDL_FlushAudioStream(stream);
                return;
            }
        }
    }
    void AudioSystem::StopAll() {
        for (SDL_AudioStream* stream : m_StreamPool) {
            SDL_ClearAudioStream(stream);
        }
    }
    void AudioSystem::SetMasterVolume(float volume) {
        if (m_DeviceId != 0) {
            SDL_SetAudioDeviceGain(m_DeviceId, volume);
        }
    }
}
