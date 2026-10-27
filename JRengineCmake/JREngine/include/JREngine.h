#pragma once

#include <cstdint>
#include <memory>
#include <Renderer.h>
namespace JR {

    class JREngine;

    // Application is what the end developer builds to use your engine.
    // Its lifetime is managed by the engine. The end developer respondes to the calls to Start, Render, etc
    class Application {
    public:
        virtual ~Application() = default;
        virtual bool Start(JREngine& engine) = 0;
        virtual void FixedUpdate(JREngine& engine, float dt) = 0;
        virtual void Render(JREngine& engine) = 0;
        virtual void Stop(JREngine& engine) = 0;
    };

    // Owns SDL's video lifetime, window, and renderer. PImpl keeps SDL types private.
    class JREngine final {
    public:
        JREngine();
        ~JREngine();

        //We do not want to allow copying or moving of the engine, as it manages resources that should not be duplicated or transferred.
        JREngine(const JREngine&) = delete;
        JREngine& operator=(const JREngine&) = delete;
        JREngine(JREngine&&) = delete;
        JREngine& operator=(JREngine&&) = delete;
   
        JR::Renderer* GetRenderer() { return renderer_.get(); }
        bool    Initialise(const char* title, int width = 1000, int height = 780);
        int     Run(Application& application);
        void    Quit() noexcept;

        // We don't have a renderer yet, so we'll just clear here.
     

    private:
        // The specifics of our engine implementation are hidden in Impl. 
        // This is useful for managing dependencies, which we don't want to expose in our header files.
        // https://en.cppreference.com/cpp/language/pimpl
        struct Impl;
        std::unique_ptr<Impl> impl_;
        std::unique_ptr<JR::Renderer> renderer_;
        
    };

}
