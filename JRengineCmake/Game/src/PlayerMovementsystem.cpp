#include "PlayerMovementSystem.h"

#include <iostream>
#include <box2d/box2d.h>
#include "Components/CollisionComponent.h"

void PlayerMovementSystem::Update(JR::AudioSystem* audio,JR::CameraSystem* camera,JR::ResourceManager& resources, JR::GameObject* gameobject) {
    bool moving = false;
    bool grounded = false;
    b2Vec2 force = { 0.0f, 0.0f };
  // check if any of the player movement actions are happening and if so move the player else dont move the player
    if (keyboard_->checkAction("MoveRight", JR::Hold)) {
        force.x = moveForce_;
        moving = true;
    }
    if (keyboard_->checkAction("MoveLeft", JR::Hold)) {
        force.x = -moveForce_;
        moving = true;
    } 
    if (keyboard_->checkAction("JUMP", JR::Press)) {
        // only jump if the player is colliding with any piece of the floor
        auto collisions = gameobject->GetComponent<JR::CollisonComp>();
        for (auto objects : collisions->m_entities_touching_this_frame) {
            if (objects.second == JR::EntType::Floor) {
                grounded = true;
                break;
            }
        }
        if (grounded == true) {
          
            b2Vec2 impulse = { 0.0f, -jumpImpulse_ }; 
            audio->PlaySoundEffect("jump", resources);
            b2Body_ApplyLinearImpulseToCenter(physics_->bodyid, impulse, true);

            moving = true;
        }
   
    }


    if (moving && force.x != 0.0f) {
        b2Body_ApplyForceToCenter (physics_->bodyid, force, true);
    }
    else {
        // if not moving stop the player from  moving
        b2Vec2 zeroVel = { 0.0f, b2Body_GetLinearVelocity(physics_->bodyid).y };
        b2Body_SetLinearVelocity(physics_->bodyid, zeroVel);
    }
  
        SDL_FPoint camPos = camera->GetPosition();
        SDL_FPoint viewSize = camera->GetViewportDimensions();
 
        const float PlayerWidth = 64.0f;
        // make sure the player can never go off screen with each camera
        float minX = camPos.x;
        float maxX = camPos.x + viewSize.x - PlayerWidth;

        b2Vec2 pos = b2Body_GetPosition(physics_->bodyid);
        b2Rot rot = b2Body_GetRotation(physics_->bodyid);

        if (pos.x < minX || pos.x > maxX) {
            pos.x = std::max(minX, std::min(pos.x, maxX));
            b2Body_SetTransform(physics_->bodyid, pos, rot);

         
        }
      
    
}