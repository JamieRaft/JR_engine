#include "CameraSystem.h"
#include <algorithm>
#include <iostream>
void JR::CameraSystem::SetScreenDimensions(float screensizex,float screensizey)
{
    camera.ViewportDimensions = { screensizex,screensizey };
}

void JR::CameraSystem::SetLevelDimensions(float worldsizex, float worldsizey)
{
    camera.WorldDimensions = {worldsizex,worldsizey};

}
void JR::CameraSystem::setCameraPosition(float posx,float posy)
{
    camera.position = { posx,posy };
}
void JR::CameraSystem::SetCameraType(CameraType newType)
{
    camera.type = newType;
}

void JR::CameraSystem::SetScrollVelocity(float vel)
{
    camera.velocity = { vel };
}

void JR::CameraSystem::Update(float dt, SDL_FPoint playerCenter)
{
    if (camera.type == CameraType::AutoScroller) {
    
        camera.position.x += camera.velocity.x * dt;
        //camera.position.y += camera.velocity.y * dt;

    }
    else if (camera.type == CameraType::PlayerLock) {
       
        camera.position.x = playerCenter.x - (camera.ViewportDimensions.x * 0.5f);
        camera.position.y = playerCenter.y - (camera.ViewportDimensions.y * 0.5f);
    
    }

    // Clamp camera so it never scrolls past the edges of the level
    float maxX = std::max(0.0f, camera.WorldDimensions.x - camera.ViewportDimensions.x);
    float maxY = std::max(0.0f, camera.WorldDimensions.y - camera.ViewportDimensions.y);
    
    camera.position.x = std::max(0.0f, std::min(camera.position.x, maxX));
    camera.position.y = std::max(0.0f, std::min(camera.position.y, maxY));

}