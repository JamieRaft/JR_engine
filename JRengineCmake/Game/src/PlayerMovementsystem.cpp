#include "PlayerMovementSystem.h"

#include <box2d/box2d.h>

void PlayerMovementSystem::Update() {
    bool moving = false;
    b2Vec2 force = { 0.0f, 0.0f };
    
    if (keyboard_->checkAction("MoveRight", JR::Hold)) {
        force.x += moveForce_;
        moving = true;
    }
    if (keyboard_->checkAction("MoveLeft", JR::Hold)) {
        force.x -= moveForce_;
        moving = true;
    }

    if (moving) {
        b2Body_ApplyForceToCenter(physics_->bodyid, force, true);
    }
    else {
        b2Vec2 zeroVel = { 0.0f, b2Body_GetLinearVelocity(physics_->bodyid).y };
        b2Body_SetLinearVelocity(physics_->bodyid, zeroVel);
    }
}