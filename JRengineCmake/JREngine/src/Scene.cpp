#include "Scene.h"

#include <Components/TransformComp.h>
#include <Components/TextureComp.h>
#include <Components/PhysicsComp.h>
#include <Components/CollisionComponent.h>
namespace JR {

    Scene::Scene(std::string name) : name_(std::move(name)) {
    }

    GameObject& Scene::CreateObject(std::string name) {
        // create an object and add it to the map of objects
        std::unique_ptr<GameObject> object = std::make_unique<GameObject>(std::move(name));
        GameObject& result = *object;
        objects_.push_back(std::move(object));
        return result;
    }
    GameObject* Scene::SearchbyNameObject(std::string name)
    {
        // for all the objects check if the object with a specific name exisits and return it if it does
        for (auto& obj : objects_) {
            
            if (obj->GetName() == name) {
                return obj.get();
            }
       
      }
        return nullptr;
    
    }
    void Scene::Start(JR::PhysicsSystem& physicsSystem,b2WorldId worldid, JR::ResourceManager& resources) {
        for (auto& object: objects_) {
            // for any object that exists with a texture component load the texture
            auto* tex = object->GetComponent<JR::TextureComp>();
            if (tex) {
                tex->init(resources);
            }
            // for any object that exists with a transform and physics component load create the physics body
            auto* transform = object->GetComponent<JR::TransformComp>();
            auto* physics = object->GetComponent<JR::PhysicsComp>();
            if (transform && physics) {
                physicsSystem.InitalisePhysicsBody(worldid, *transform, *physics,object.get());
            }
        }
       
    }
    void Scene::FixedUpdate(JREngine& engine, float dt) {
        for (auto& Obj : objects_) {
            // for every object with a physcis and transform component update the transform position to the physics position
            if (Obj->GetComponent<JR::TransformComp>() && Obj->GetComponent<JR::PhysicsComp>()) {
                auto transform = Obj->GetComponent<JR::TransformComp>();
                auto physics = Obj->GetComponent<JR::PhysicsComp>();
                b2Vec2 pos = b2Body_GetPosition(physics->bodyid);

                transform->x = pos.x;
                transform->y = pos.y;
            }

        }
    }
    void Scene::Render(JREngine& engine) {
        for (auto& Obj : objects_) {
            // for every object with a  transform and texture component draw the sprite
            if (Obj->GetComponent<JR::TransformComp>() && Obj->GetComponent<JR::TextureComp>()) {
                auto tex = Obj->GetComponent<JR::TextureComp>();
                auto transform = Obj->GetComponent<JR::TransformComp>();

                tex->DrawSprite(engine, transform);
            }

        }

    }
}
