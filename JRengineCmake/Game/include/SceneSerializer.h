#pragma once
#include <Scene.h>
#include <PhysicsSystem.h>
#include <filesystem>
#include <string>
#include "AudioSystem.h"
#include "CameraSystem.h"
namespace JRgame {
    // The JSON format belongs to the game. The engine scene does not depend on JSON.
    class SceneSerializer final {
    public:
        static JR::Scene FromJson(const std::string& text, JR::PhysicsSystem& physicsSystem,
            b2WorldId worldid,JR::AudioSystem& audio,JR::CameraSystem &camera,JR::ResourceManager& resources);
        static std::string ToJson(const JR::Scene& scene, JR::CameraSystem& camera_);

        static void Save(const JR::Scene& scene, const std::string& path, JR::CameraSystem& camera_);
    };
}
