#include "Components.h"

namespace JR {

    class TransformComp : public Component {
    public:
        float x, y;
        float rotation;
        float scaleX, scaleY;

        TransformComp()
            : x(0.0f), y(0.0f), rotation(0.0f), scaleX(1.0f), scaleY(1.0f) {
        }
    };

}