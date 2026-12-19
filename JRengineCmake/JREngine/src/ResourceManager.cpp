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
		// checks if the texture has already been loaded and returns the texture if it has 
		auto i = textures_.find(path);
		if (i != textures_.end()) {
			return i->second.get();
		}
		// loads the desired texture and throws a runtime error if it fails
		std::unique_ptr<Texture> tex = renderer_.LoadTexture(path);
	
		if (!tex) {

			throw std::runtime_error(std::string("Failed to create texture: ") + path + " - " + SDL_GetError());
		}


		// makes a pointer to the texture and moves it to the map for all the textures
		Texture* texptr = tex.get();
		textures_[path] = std::move(tex);
		return texptr;
	}

	MIX_Audio* JR::ResourceManager::LoadAudio(const std::string& name, const std::string& path, bool sfx)
	{
		// checks if the audio already is loaded if it is just returns the audio
		MIX_Audio* audio = GetAudio(name);
		if (audio) {
			return audio;
		}
		// if the audio hasnt been loaded already load the audio by giving the function the mixer the path and whether or not its a sfx
		 audio = MIX_LoadAudio(musicmixer, path.c_str(), sfx);
		 // if audio still isnt loaded print out an error
		if (!audio) {
			if (!audio) {
				std::cout << "Failed to load " << path << ": " << SDL_GetError() << "\n";
				return nullptr;
			}
		}
		// add the audio to the map
		audiomap[name] = audio;
		return audio;
	}
	MIX_Audio* ResourceManager::GetAudio(const std::string& name) const {
		// check if audio is in the map and return the audio if it is or return nullptr if it isnt
		auto it = audiomap.find(name);
		if (it != audiomap.end()) {
			return  it->second;
		}
		return nullptr;
	}
	void ResourceManager::UnloadAll() {
		//clear all the textures and destroy all the audios
		textures_.clear(); 

		for (auto& audio : audiomap) {
			if (audio.second) {
				MIX_DestroyAudio(audio.second);
			}
		}
		audiomap.clear();
	}
}