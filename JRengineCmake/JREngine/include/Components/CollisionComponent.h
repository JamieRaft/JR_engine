#pragma once
#include "Components.h"
#include <unordered_map>
namespace JR {
    class GameObject;
    enum class EntType {
        Player,
        Floor,
        Checkpoint,
        ENDGOAL
    };


    class CollisonComp : public Component {

        public:

        std::unordered_map<GameObject*, EntType> m_entities_touching_this_frame;
        EntType m_myType;


    };

}