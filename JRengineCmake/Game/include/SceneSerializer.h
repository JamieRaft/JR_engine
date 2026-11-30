#pragma once
#include <Scene.h>
#include <PhysicsSystem.h>
#include <filesystem>
#include <string>

namespace JRgame {
    // The JSON format belongs to the game. The engine scene does not depend on JSON.
    class SceneSerializer final {
    public:
        static JR::Scene FromJson(const std::string& text, JR::PhysicsSystem& physicsSystem,
            b2WorldId worldid);
 /*       static std::string ToJson(const JR::Scene& scene);
        static void Save(const JR::Scene& scene, const std::filesystem::path& path);*/
    };
}
