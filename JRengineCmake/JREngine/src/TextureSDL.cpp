#include <Neo/TextureSDL.h>
#include <SDL3/SDL.h>

namespace neo {

    TextureSDL::TextureSDL(SDL_Texture* texture)
        : texture_(texture)
    {
        width_ = texture->w;
		height_ = texture->h;
    }

    TextureSDL::~TextureSDL()
    {
        if (texture_)
        {
            SDL_DestroyTexture(texture_);
        }
    }

    int TextureSDL::Width() const noexcept
    {
        return width_;
    }

    int TextureSDL::Height() const noexcept
    {
        return height_;
    }

    SDL_Texture* TextureSDL::NativeTexture() const noexcept
    {
        return texture_;
    }

}