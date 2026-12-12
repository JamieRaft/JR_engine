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
   
        
        keyboard.setAction(JR::Keys::D, "MoveRight");
        keyboard.setAction(JR::Keys::S, "MoveDown");
        keyboard.setAction(JR::Keys::W, "MoveUp");
        keyboard.setAction(JR::Keys::A, "MoveLeft");
        keyboard.setAction(JR::Keys::SpaceBar, "JUMP");

    }

    bool DemoGame::Start(JR::JREngine& engine) {
     
        _Scene = SceneSerializer::FromJson(
           "Resources/Scenes/Example.json",physics,worldid);
        previousTime_ = currentTime_ = 0.0f;
    

        audio.LoadAudio("jump", "Resources/Sounds/SonicJump.wav",true);
        audio.LoadAudio("background", "Resources/Sounds/Sonic_Background.mp3", false);
      JR::GameObject& player=  _Scene.SearchbyNameObject("Player");
     auto sonicphysics = player.GetComponent<JR::PhysicsComp>();
        playerMovement = std::make_unique<PlayerMovementSystem>(sonicphysics, &keyboard);
        audio.PlayBackgroundMusic("background", 0.5f);
        return true;
    }

    void DemoGame::FixedUpdate(JR::JREngine& engine, float seconds) {
     
        physics.Update(worldid, seconds);
        playerMovement->Update(&audio);
        keyboard.Update();
        previousTime_ = currentTime_;
        currentTime_ += seconds;

   
        _Scene.FixedUpdate(engine, seconds);
    

    }

    void DemoGame::Render(JR::JREngine& engine) {

     
        const float time = previousTime_ + (currentTime_ - previousTime_);
       
        const int glow = static_cast<int>(16.0f * (1.0f + std::sin(time)));
        auto renderer = engine.GetRenderer();
        renderer->Clear(red_, green_, static_cast<std::uint8_t>(std::min(255, int(blue_) + glow)));
        _Scene.Render(engine);
   
  
  
        renderer->PresentFrame();
    } 

    void DemoGame::Stop(JR::JREngine&) {}

}
