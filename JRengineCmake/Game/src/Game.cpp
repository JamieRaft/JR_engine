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
        worldDef.gravity = { 0,9.8 };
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
           auto Physics= grassObj->AddComponent<JR::PhysicsComp>();
           Physics->type = b2_staticBody;
            transform->x += i * transform->scaleX;
            transform->y = 500;
            physics.InitalisePhysicsBody(worldid, *transform, *Physics);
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
        physics.Update(worldid, seconds);
        previousTime_ = currentTime_;
        currentTime_ += seconds;
        auto sonictransform = obj.GetComponent<JR::TransformComp>();
        auto sonicphysics = obj.GetComponent<JR::PhysicsComp>();
        b2Vec2 pos = b2Body_GetPosition(sonicphysics->bodyid);
        sonictransform->x = pos.x;
        sonictransform->y = pos.y;

    }

    void DemoGame::Render(JR::JREngine& engine) {
        moving = false;

        auto sonictex = obj.GetComponent<JR::TextureComp>();
        auto sonictransform = obj.GetComponent<JR::TransformComp>();
        auto sonicphysics = obj.GetComponent<JR::PhysicsComp>();
      auto velocity =  b2Body_GetLinearVelocity(sonicphysics->bodyid);

      if (keyboard.checkAction("MoveRight", JR::Hold)) {
      
          velocity.x = 50; 
          moving = true;
      }
      else if (keyboard.checkAction("MoveLeft", JR::Hold) ) {
        
              velocity.x = -50;
              moving = true;
  
      }
      if(moving == false){

          velocity.x = 0;
      }
      std::cout << velocity.x << "" << velocity.y << std::endl;
      b2Body_SetLinearVelocity(sonicphysics->bodyid, velocity);
   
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
