#include "JREngine.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>

namespace JR {
    namespace {
        constexpr double fixedStepTime = 1.0 / 60.0;
    }

    // Define the implementation details of the JREngine.
    // You can see that we are specifically using SDL here without exposing it in the header file.
    struct JREngine::Impl {
        struct WindowDeleter {
            void operator()(SDL_Window* window) const noexcept { SDL_DestroyWindow(window); }
        };
        struct RendererDeleter {
            void operator()(SDL_Renderer* renderer) const noexcept { SDL_DestroyRenderer(renderer); }
        };

        std::unique_ptr<SDL_Window, WindowDeleter> window;
        std::unique_ptr<SDL_Renderer, RendererDeleter> renderer;
        bool sdlInitialised = false;
        bool quit = false;
        bool vsyncEnabled = false;

        ~Impl() { Shutdown(); }

        void Shutdown() noexcept {
            renderer.reset();
            window.reset();
            if (sdlInitialised)
                SDL_Quit();
            sdlInitialised = false;
        }

        void PollEvents() {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                    quit = true;
                }
            }
        }
    };

    JREngine::JREngine() : impl_(std::make_unique<Impl>()) {}
    JREngine::~JREngine() = default;

    //This is mostly SDL boilerplate. Don't worry about it too much.
    bool JREngine::Initialise(const char* title, int width, int height) {
        if (impl_->sdlInitialised || !title || width <= 0 || height <= 0)
            
            return false;
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
            return false;
        }
        impl_->sdlInitialised = true;
        impl_->window.reset(SDL_CreateWindow(title, width, height, 0));
        if (!impl_->window) {
            std::fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
            impl_->Shutdown();
            return false;
        }
        impl_->renderer.reset(SDL_CreateRenderer(impl_->window.get(), nullptr));
        if (!impl_->renderer) {
            std::fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
            impl_->Shutdown();
            return false;
        }

        impl_->vsyncEnabled = SDL_SetRenderVSync(impl_->renderer.get(), 1);
        return true;
    }

    // This is the main loop of the engine. It handles events, updates, and rendering.
    // Note that it calls the Application's Start, FixedUpdate, Render, and Stop methods. 
    // This is where the engine and the application interact.
    int JREngine::Run(Application& application) {
        if (!impl_->renderer) return 1;
        impl_->quit = false;
        using Clock = std::chrono::steady_clock;
        auto previousTime = Clock::now();
        double accumulator = 0.0;
        int result = 0;

        try {
            if (!application.Start(*this)) {
                std::fputs("Application start failed\n", stderr);
                result = 1;
            }
            while (result == 0 && !impl_->quit) {
            
                impl_->PollEvents();
                if (impl_->quit) break;

                const auto now = Clock::now();
                const double elapsed = std::chrono::duration<double>(now - previousTime).count();
                previousTime = now;

                accumulator += elapsed;
                while (accumulator >= fixedStepTime && !impl_->quit) {
                    application.FixedUpdate(*this, static_cast<float>(fixedStepTime));
                    accumulator -= fixedStepTime;
                }
                if (impl_->quit) break;

                application.Render(*this);

                bool result = SDL_RenderPresent(impl_->renderer.get());

                //If we're not using vsync, we need to manually delay to avoid a busy loop that maxes CPU usage.
                if (!impl_->vsyncEnabled)
                    SDL_Delay(1);
            }
        }
        catch (const std::exception& error) {
            std::fprintf(stderr, "JREngine run failed: %s\n", error.what());
            result = 1;
        }

        // Stop also runs after a failed Start so partial application setup can unwind.
        try {
            application.Stop(*this);
        }
        catch (const std::exception& error) {
            std::fprintf(stderr, "Application stop failed: %s\n", error.what());
            result = 1;
        }
        return result;
    }

    void JREngine::Quit() noexcept { impl_->quit = true; }

    void JREngine::Clear(std::uint8_t red, std::uint8_t green, std::uint8_t blue) {
        if (!impl_->renderer)
            throw std::logic_error("JREngine is not initialised");
        bool result = SDL_SetRenderDrawColor(impl_->renderer.get(), red, green, blue, 255);
        result = SDL_RenderClear(impl_->renderer.get());
    }

}
