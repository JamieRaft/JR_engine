#include <Game.h>

#include <algorithm>
#include "Components/TransformComp.h"
#include "Components/TextureComp.h"
#include "Keyboard_Input.h"
#include <cmath>

namespace JRgame {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        : red_(red), green_(green), blue_(blue) {
    }

    bool DemoGame::Start(JR::JREngine& engine) {
    
        previousTime_ = currentTime_ = 0.0f;
   
        return true;
    }

    void DemoGame::FixedUpdate(JR::JREngine&, float seconds) {
        previousTime_ = currentTime_;
        currentTime_ += seconds;
       keyboard.setAction(JR::Keys::A, "MoveLeft");
    }

    void DemoGame::Render(JR::JREngine& engine) {
        auto sonictex =  obj.AddComponent<JR::TextureComp>("Resources/Sonic.png");
        auto sonictransform = obj.AddComponent<JR::TransformComp>();
        if (keyboard.checkAction("MoveLeft")) {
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
