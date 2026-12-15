#include "PlayerMovementSystem.h"

#include <iostream>
#include <box2d/box2d.h>

void PlayerMovementSystem::Update(JR::AudioSystem* audio,JR::CameraSystem* camera,JR::ResourceManager& resources) {
    bool moving = false;
    b2Vec2 force = { 0.0f, 0.0f };
    
    if (keyboard_->checkAction("MoveRight", JR::Hold)) {
        force.x = moveForce_;
        moving = true;
    }
    if (keyboard_->checkAction("MoveLeft", JR::Hold)) {
        force.x = -moveForce_;
        moving = true;
    } 
    if (keyboard_->checkAction("JUMP", JR::Press)) {
 
        force.y = -moveForce_;
        b2Vec2 impulse = { 0.0f, -jumpImpulse_ }; // Negative Y for upward jump
        audio->PlaySoundEffect("jump",resources);
        b2Body_ApplyLinearImpulseToCenter(physics_->bodyid, impulse, true);

        moving = true;
    }

    if (moving && force.x != 0.0f) {
        b2Body_ApplyForceToCenter(physics_->bodyid, force, true);
    }
    else {
        b2Vec2 zeroVel = { 0.0f, b2Body_GetLinearVelocity(physics_->bodyid).y };
        b2Body_SetLinearVelocity(physics_->bodyid, zeroVel);
    }
    if (camera->GetCameraType() == JR::CameraType::AutoScroller) {
        SDL_FPoint camPos = camera->GetPosition();
        SDL_FPoint viewSize = camera->GetViewportDimensions();

        // Adjust if your Box2D world uses a pixel-to-meter scale (e.g., divide by 32.0f)
        const float PlayerWidth = 64.0f;
        float minX = camPos.x;
        float maxX = camPos.x + viewSize.x - PlayerWidth;

        b2Vec2 pos = b2Body_GetPosition(physics_->bodyid);
        b2Rot rot = b2Body_GetRotation(physics_->bodyid);

        if (pos.x < minX || pos.x > maxX) {
            pos.x = std::max(minX, std::min(pos.x, maxX));
            b2Body_SetTransform(physics_->bodyid, pos, rot);

            // Prevent horizontal velocity from pushing into the edge
            b2Vec2 vel = b2Body_GetLinearVelocity(physics_->bodyid);
            b2Body_SetLinearVelocity(physics_->bodyid, { 0.0f, vel.y });
        }
      
    }
}