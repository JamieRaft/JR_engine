#include <Game.h>
#include <SceneSerializer.h>
#include <algorithm>
#include "Components/TransformComp.h"
#include "Components/TextureComp.h"
#include "Components/PhysicsComp.h"
#include "Keyboard_Input.h"
#include <cmath>
#include "box2d/box2d.h"

namespace JRgame {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        : red_(red), green_(green), blue_(blue) {

        b2WorldDef worldDef = b2DefaultWorldDef();
        worldDef.gravity = { 0,100 };
        worldid = b2CreateWorld(&worldDef);
        audio.Init();
        
        keyboard.setAction(JR::Keys::D, "MoveRight");
        keyboard.setAction(JR::Keys::S, "MoveDown");
        keyboard.setAction(JR::Keys::W, "MoveUp");
        keyboard.setAction(JR::Keys::A, "MoveLeft");
        keyboard.setAction(JR::Keys::SpaceBar, "JUMP");

    }

    bool DemoGame::Start(JR::JREngine& engine) {
        resources = std::make_unique<JR::ResourceManager>(*engine.GetRenderer(), audio.GetMixer());
        _Scene = SceneSerializer::FromJson(
           "Resources/Scenes/Example.json",physics,worldid,audio,camera,*resources);
        previousTime_ = currentTime_ = 0.0f;
    

     
      JR::GameObject& player=  _Scene.SearchbyNameObject("Player");
     auto sonicphysics = player.GetComponent<JR::PhysicsComp>();
        playerMovement = std::make_unique<PlayerMovementSystem>(sonicphysics, &keyboard);
        audio.PlayBackgroundMusic("background", 0.5f,*resources);
        engine.GetRenderer()->SetCamera(&camera);
        return true;
    }

    void DemoGame::FixedUpdate(JR::JREngine& engine, float seconds) {
        JR::GameObject& player = _Scene.SearchbyNameObject("Player");
        if (auto* transform = player.GetComponent<JR::TransformComp>()) {
            // Offset by half sprite size (e.g., 32.0f) if transform->x/y is top-left
            SDL_FPoint playerCenter = { transform->x + 32.0f, transform->y + 32.0f };
            camera.Update(seconds, playerCenter);
        }
        playerMovement->Update(&audio, &camera,*resources);

        keyboard.Update();
        physics.Update(worldid, seconds);
        _Scene.FixedUpdate(engine, seconds);
        previousTime_ = currentTime_;
        currentTime_ += seconds;

   
   
       
        
       

    

    }

    void DemoGame::Render(JR::JREngine& engine) {

     
        const float time = previousTime_ + (currentTime_ - previousTime_);
       
        const int glow = static_cast<int>(16.0f * (1.0f + std::sin(time)));
        auto renderer = engine.GetRenderer();
        renderer->Clear(red_, green_, static_cast<std::uint8_t>(std::min(255, int(blue_) + glow)));
        _Scene.Render(engine);
   
  
  
        renderer->PresentFrame();
    } 

    void DemoGame::Stop(JR::JREngine&) {
        if (resources) {
            resources->UnloadAll();
            resources.reset();
        }
    }

}
