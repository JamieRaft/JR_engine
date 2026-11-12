#include <Game.h>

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
        worldDef.gravity = { 0,200 };
        worldid = b2CreateWorld(&worldDef);
       
      auto* texture =  obj.AddComponent<JR::TransformComp>();
        obj.AddComponent<JR::TextureComp>("Resources/Sonic.png");
        obj.AddComponent<JR::PhysicsComp>();
        auto sonicTransform = obj.GetComponent<JR::TransformComp>();
        auto sonicphysics = obj.GetComponent<JR::PhysicsComp>();
        int numBlocks = 10; // Number of grass blocks
        physics.InitalisePhysicsBody(worldid, *sonicTransform, *sonicphysics);
        for (int i = 0; i < numBlocks; ++i) {
            auto grassObj = std::make_unique<JR::GameObject>();
            auto transform = grassObj->AddComponent<JR::TransformComp>();
            transform->x += i * transform->scaleX;
            transform->y = 500;
          
            grassObj->AddComponent<JR::TextureComp>("Resources/grass_block.png");
            grassBlocks.push_back(std::move(grassObj));
        }
        
        keyboard.setAction(JR::Keys::D, "MoveRight");
        keyboard.setAction(JR::Keys::S, "MoveDown");
        keyboard.setAction(JR::Keys::W, "MoveUp");
        keyboard.setAction(JR::Keys::A, "MoveLeft");
    }

    bool DemoGame::Start(JR::JREngine& engine) {
    
        previousTime_ = currentTime_ = 0.0f;
   
        return true;
    }

    void DemoGame::FixedUpdate(JR::JREngine&, float seconds) {
        keyboard.Update();
        previousTime_ = currentTime_;
        currentTime_ += seconds;
  /*      physics.Update(worldid,seconds);*/
    }

    void DemoGame::Render(JR::JREngine& engine) {
        auto sonictex = obj.GetComponent<JR::TextureComp>();
        auto sonictransform = obj.GetComponent<JR::TransformComp>();
   
        if (keyboard.checkAction("MoveRight",JR::Hold)) {
            sonictransform->x += 1;
        }
         if (keyboard.checkAction("MoveDown", JR::Hold)) {
            sonictransform->y += 1;
        }
        if (keyboard.checkAction("MoveUp", JR::Hold)) {
            sonictransform->y -= 1;
        }
        if (keyboard.checkAction("MoveLeft", JR::Hold)) {
            sonictransform->x -= 1;
        }
  
        sonictex->init(engine);
     
        const float time = previousTime_ + (currentTime_ - previousTime_);
       
        const int glow = static_cast<int>(16.0f * (1.0f + std::sin(time)));
        auto renderer = engine.GetRenderer();
        renderer->Clear(red_, green_, static_cast<std::uint8_t>(std::min(255, int(blue_) + glow)));
    
        for (auto& grassObj : grassBlocks) {
            auto tex = grassObj->GetComponent<JR::TextureComp>();
            auto transform = grassObj->GetComponent<JR::TransformComp>();
            tex->init(engine);
            tex->DrawSprite(engine, transform);
        }
  
        sonictex->DrawSprite(engine, sonictransform);
  
        renderer->PresentFrame();
    }

    void DemoGame::Stop(JR::JREngine&) {}

}
