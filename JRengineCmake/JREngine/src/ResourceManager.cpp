#include "ResourceManager.h"
#include "ResourceManager.h"
#include "Renderer.h"
#include <SDL3_mixer/SDL_mixer.h>
#include <stdexcept>
#include <iostream>
namespace JR {
	ResourceManager::ResourceManager(Renderer& renderer, MIX_Mixer* mixer) : renderer_(renderer), musicmixer(mixer)
	{
	}
	ResourceManager::~ResourceManager() {
		UnloadAll();
	}
	Texture* JR::ResourceManager::GetTexture(const std::string& path)
	{
		auto i = textures_.find(path);
		if (i != textures_.end()) {
			return i->second.get();
		}

		std::unique_ptr<Texture> tex = renderer_.LoadTexture(path);
	
		if (!tex) {

			throw std::runtime_error(std::string("Failed to create texture: ") + path + " - " + SDL_GetError());
		}



		Texture* texptr = tex.get();
		textures_[path] = std::move(tex);
		return texptr;
	}

	MIX_Audio* JR::ResourceManager::LoadAudio(const std::string& name, const std::string& path, bool sfx)
	{
		MIX_Audio* audio = MIX_LoadAudio(musicmixer, path.c_str(), sfx);
		if (!audio) {
			if (!audio) {
				std::cout << "Failed to load " << path << ": " << SDL_GetError() << "\n";
				return nullptr;
			}
		}
		audiomap[name] = audio;
		return audio;
	}
	MIX_Audio* ResourceManager::GetAudio(const std::string& name) const {
		auto it = audiomap.find(name);
		if (it != audiomap.end()) {
			return  it->second;
		}
		return nullptr;
	}
	void ResourceManager::UnloadAll() {
		textures_.clear(); 

		for (auto& audio : audiomap) {
			if (audio.second) {
				MIX_DestroyAudio(audio.second);
			}
		}
		audiomap.clear();
	}
}