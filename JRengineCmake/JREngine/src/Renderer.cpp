#include "Renderer.h"

#include <Texture.h>
#include <SDL3/SDL.h>
#include <TextureSDL.h>
#include <stdexcept>
namespace JR {

	struct Renderer::Impl {
		Impl(SDL_Window* window) {
			// Create the SDL Renderer

			// Enable vsync
			
			if (!window) {
				throw std::invalid_argument("SDL_Window pointer is null");
			}

			// Create the SDL Renderer
			SDL_Renderer* rawRenderer = SDL_CreateRenderer(window, nullptr);
			if (!rawRenderer) {
				throw std::runtime_error(SDL_GetError());
			}
			renderers.reset(rawRenderer);

			// Enable vsync (optional, check for errors)
			vsyncEnabled = SDL_SetRenderVSync(renderers.get(), 1) == 0;

		}
		// Custom deleter for SDL_Renderer
		// We can't just delete the SDL_Renderer. SDL wants us to call SDL_DestroyRenderer, so we make a custom deleter here.
		struct RendererDeleter {
			void operator()(SDL_Renderer* renderer) const noexcept { SDL_DestroyRenderer(renderer); }
		};
		std::unique_ptr<SDL_Renderer, RendererDeleter> renderers;
		bool vsyncEnabled = false;
	};

	Renderer::Renderer(SDL_Window* window) : 
		impl_(std::make_unique<Impl>(window))
	{

	}
	Renderer::~Renderer() = default;

	bool Renderer::VsyncEnabled() const noexcept
	{
		throw std::logic_error("Not implemented yet");
	}

	void Renderer::BeginFrame()
	{
		throw std::logic_error("Not implemented yet");
	}

	void Renderer::PresentFrame()
	{
		SDL_RenderPresent(impl_->renderers.get());
		
	}

	bool Renderer::GetRenderer()
	{
		bool maybe = impl_->renderers.get();
		return maybe ;
	}

	Texture* Renderer::LoadTexture(const std::string& path)
	{
		auto i = textures_.find(path);
		if (i != textures_.end()) {
			return i->second.get();
		}
		SDL_Surface* surface = SDL_LoadBMP(path.c_str());
		if (!surface) {
			throw std::runtime_error(std::string("Failed to load BMP: ") + path + " - " + SDL_GetError());
		}
		SDL_Texture* sdlTexture = SDL_CreateTextureFromSurface(impl_->renderers.get(), surface);
		if (!sdlTexture) {
			SDL_DestroySurface(surface);
			throw std::runtime_error(std::string("Failed to create texture: ") + path + " - " + SDL_GetError());
		}
		auto tex = std::make_unique<JR::TextureSDL>(sdlTexture);
	

		Texture* texptr = tex.get();
		textures_[path] = std::move(tex);
		return texptr;
	}

	void Renderer::DrawSpriteImmediate(const Texture& tex, Rect rect) {
		auto sdlTex = dynamic_cast<const JR::TextureSDL*>(&tex);
		SDL_FRect dst;
		dst.x = rect.x;
		dst.y = rect.y;
		dst.w = rect.width;
		dst.h = rect.height;
		
		SDL_RenderTexture(impl_->renderers.get(),sdlTex->NativeTexture(), nullptr, &dst);

	

	}
	void Renderer::Clear(std::uint8_t red, std::uint8_t green, std::uint8_t blue) {
		if (!impl_->renderers) {
			throw std::logic_error("JREngine is not initialised");
		}
			
	
		bool result = SDL_SetRenderDrawColor(impl_->renderers.get(), red, green, blue, 255);
		result = SDL_RenderClear(impl_->renderers.get());
	}

	void Renderer::DrawSomething()
	{
		
		SDL_FRect rect;
		rect.x = 10;
		rect.y = 5;
		rect.h = 40;
		rect.w = 10;
		SDL_SetRenderDrawColor(impl_->renderers.get(), 255.f, 0.f, 0.f, 255);
		SDL_RenderFillRect(impl_->renderers.get(), &rect);
	}
}