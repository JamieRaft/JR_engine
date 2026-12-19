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
        // unordered map that stores the gameobjects colliding with this entity and what entity type they all are
        std::unordered_map<GameObject*, EntType> m_entities_touching_this_frame;
        EntType m_myType;


    };

}