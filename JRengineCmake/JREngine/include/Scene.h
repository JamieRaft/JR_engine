#pragma once
#include <GameObject.h>
#include <memory>
#include <string>
#include <vector>
#include <PhysicsSystem.h>
#include <ResourceManager.h>

namespace JR {
    class JREngine;

    class Scene final {
    public:
        Scene(std::string name = "Untitled");
        Scene(Scene&&) = default;
        Scene& operator=(Scene&&) = default;
        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        const std::string& Name() const noexcept { return name_; }
        GameObject& CreateObject(std::string name);
        GameObject& SearchbyNameObject(std::string name);
        const std::vector<std::unique_ptr<GameObject>>& Objects() const noexcept { return objects_; }
        void Start(JR::PhysicsSystem& physicsSystem,
            b2WorldId worldid,JR::ResourceManager& resources);
        void FixedUpdate(JREngine& engine, float dt);
        void Render(JREngine& engine);

    private:
        std::string name_;
        std::uint64_t nextId_ = 1; // IDs are unique within this scene, including after loading.
        std::vector<std::unique_ptr<GameObject>> objects_;
    };
}
