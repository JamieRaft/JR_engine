#include <Game.h>

#include <algorithm>
#include "Components/TransformComp.h"
#include "Components/TextureComp.h"
#include "Keyboard_Input.h"
#include <cmath>

namespace JRgame {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        : red_(red), green_(green), blue_(blue) {
        obj.AddComponent<JR::TransformComp>();
        obj.AddComponent<JR::TextureComp>("Resources/Sonic.png");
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
    
 
       
           
        sonictex->DrawSprite(engine, sonictransform);
        
        renderer->PresentFrame();
    }

    void DemoGame::Stop(JR::JREngine&) {}

}
