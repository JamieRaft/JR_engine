#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "Texture.h"

struct MIX_Mixer;
struct MIX_Audio;

namespace JR {
    class Renderer;

    class ResourceManager {
    public:
        ResourceManager(Renderer& renderer, MIX_Mixer* mixer);
        ~ResourceManager();

      
        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        // Textures
        Texture* GetTexture(const std::string& path);

        MIX_Audio* LoadAudio(const std::string& name, const std::string& path, bool sfx);
        MIX_Audio* GetAudio(const std::string& name) const;

   
        void UnloadAll();

    private:
        Renderer& renderer_;
        MIX_Mixer* musicmixer = nullptr;
        // maps that store all the textures and audios with their names
        std::unordered_map<std::string, std::unique_ptr<Texture>> textures_;
        std::unordered_map<std::string, MIX_Audio*> audiomap;
    };
}