#pragma once


#include <JREngine.h>
#include "GameObject.h"
#include <Scene.h>
#include <AudioSystem.h>
#include "Keyboard_Input.h"
#include "PhysicsSystem.h"
#include "PlayerMovementSystem.h"
#include "CameraSystem.h"
#include "ResourceManager.h"
#include <cstdint>
#include <vector>

namespace JRgame {

    //Extends from the Engine's Application class.
    class DemoGame final : public JR::Application {
    public:
        DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;

        bool Start(JR::JREngine& engine) override;
        void FixedUpdate(JR::JREngine& engine, float seconds) override;
        void Render(JR::JREngine& engine) override;
        void Stop(JR::JREngine& engine) override;
        void ReloadScene();

    private:
        std::unique_ptr<JR::ResourceManager> resources;
        JR::Scene _Scene;
        JR::PhysicsSystem physics;
        JR::AudioSystem audio;
        JR::CameraSystem camera;
        std::vector<std::unique_ptr<JR::GameObject>> gameobjects;
        JR::Keyboard_Input keyboard;
        b2WorldId worldid;
        std::uint8_t red_;
        std::uint8_t green_ = 10;
        std::uint8_t blue_;
        std::unique_ptr<PlayerMovementSystem> playerMovement;
        float previousTime_ = 0.0f;
        float currentTime_ = 0.0f;
        bool moving = false;
        bool saved = false;
        bool finished = false;
       
     
    };

}
