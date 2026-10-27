#include "Components.h"
#include "Renderer.h"
#include <TextureSDL.h>
#include <string>

namespace JR {

    class TextureComp : public Component {
    public:
        std::string texturePath = ""; // Already initialized

    
        TextureComp(const std::string& path)
            : texturePath(path) {
        }
        Texture* init(JR::JREngine& engine) {
           auto render = engine.GetRenderer();
           comptex = render->LoadTexture(texturePath);
           return comptex;
        }

    private:
        Texture* comptex;
    };

}