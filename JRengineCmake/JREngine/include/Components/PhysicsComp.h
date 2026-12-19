#pragma once
#include "Components.h"
#include <box2d/box2d.h>

namespace JR {

    class PhysicsComp : public Component {
     
     public:
         // Variables For box2d physics
            b2BodyId bodyid = b2_nullBodyId;
            b2BodyType type = b2_dynamicBody;
            float density = 1.0f;
            float friction = 0.8f;
            bool sensorevents = false;
            bool collisionevents = false;
            bool isSensor = false;

         
    };

}