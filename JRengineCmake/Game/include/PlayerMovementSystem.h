#pragma once
#include "Components/PhysicsComp.h"
#include "Keyboard_Input.h"
#include "AudioSystem.h"
#include "CameraSystem.h"
#include "GameObject.h"
class PlayerMovementSystem {
public:
    PlayerMovementSystem(JR::PhysicsComp* physics, JR::Keyboard_Input* keyboard)
        : physics_(physics), keyboard_(keyboard) {
    }

    void Update(JR::AudioSystem* audio,JR::CameraSystem* camera,JR::ResourceManager& resources,JR::GameObject* gameobject);

private:
    JR::PhysicsComp* physics_;
    
    JR::Keyboard_Input* keyboard_;
    const float jumpImpulse_ = 500000.0f;
    const float moveForce_ = 500000.0f;
};