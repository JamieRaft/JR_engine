#pragma once
#include "Components.h"
#include "Renderer.h"
#include <TextureSDL.h>
#include <string>
#include "../JREngine.h"
#include "ResourceManager.h"

namespace JR {

    class TextureComp : public Component {
    private:
   
    public:

        Texture* comptex = {};
        std::string texturePath = "";
    
        TextureComp(const std::string& path)
            : texturePath(path) {
        }
       void init(JR::ResourceManager& resources) {
             comptex = resources.GetTexture(texturePath);
         
        }
       void DrawSprite(JR::JREngine& engine,JR::TransformComp* transform) {
           auto renderer = engine.GetRenderer();
           JR::Rect rect = { transform->x, transform->y, transform->scaleX,  transform->scaleY };
           renderer->DrawSpriteImmediate(*comptex, rect);
       }

  
    };

}