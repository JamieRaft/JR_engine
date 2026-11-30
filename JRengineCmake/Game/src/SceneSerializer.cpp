#include <SceneSerializer.h>
#include <Components/TransformComp.h>
#include <Components/TextureComp.h>
#include <Components/PhysicsComp.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

namespace JRgame {
        using json = nlohmann::json;

 

        JR::Scene SceneSerializer::FromJson( const std::string& filename, JR::PhysicsSystem& physicsSystem,
            b2WorldId worldid) {
            std::ifstream file(filename);
            if (!file) throw std::runtime_error("Cannot open file: " + filename);
            const auto data = json::parse(file);
       
            JR::Scene scene(data.at("name").get<std::string>());

            for (const auto& item : data["objects"]) {
                auto& object = scene.CreateObject(item["name"].get<std::string>());
                for (const auto& comp : item["components"]) {
                    std::string type = comp["type"];
                    if (type == "Transform") {
                        auto* transform = object.AddComponent<JR::TransformComp>();
                        transform->x = comp.value("x", 0.0f);
                        transform->y = comp.value("y", 0.0f);
                    }
                    else if (type == "Texture") {
                        std::string texturepath = comp.value("texture", "");
                        auto* texture = object.AddComponent<JR::TextureComp>(texturepath);
                        texture->texturePath = texturepath;
                        
                    }
                    else if (type == "Physics") {
                        auto* physics = object.AddComponent<JR::PhysicsComp>();

                        std::string bodyId = comp.value("b2BodyId", "");
                        physics->density = comp.value("density", 0.0f);
               
                    std::string bodyTypeStr = comp.value("b2BodyType", "");
                    if (bodyTypeStr == "staticBody") {
                        physics->type = b2_staticBody;
                    } else if (bodyTypeStr == "dynamicBody") {
                        physics->type = b2_dynamicBody;
           
                    } else {
                        throw std::runtime_error("Invalid b2BodyType value: " + bodyTypeStr);
                    }
                    
                    }
          
                }
            }
            scene.Start( physicsSystem, worldid);
            return scene;
        }
    }

//    std::string SceneSerializer::ToJson(const JR::Scene& scene) {
//        json data = { {"name", scene.Name()}, {"objects", json::array()} };
//        for (const auto& object : scene.Objects()) {
//            json item = {
//                {"name", object->Name()},
//                {"components", json::array()}
//            };
//            for (const auto& component : object->Components()) {
//                if (const auto* transform = dynamic_cast<const JR::TransformComp*>(component.get())) {
//                    item["components"].push_back({ {"type", "Transform"},
//                        {"x", transform->position.x}, {"y", transform->position.y} });
//                }
//                else if (const auto* sprite = dynamic_cast<const JR::TextureComp *>(component.get())) {
//                    item["components"].push_back({
//                            {"type", "Sprite"},
//                            {"texture", sprite->texturePath},
//                            {"width", sprite->size.x},
//                            {"height", sprite->size.y}
//                        });
//                }
//                else {
//                    throw std::runtime_error("Scene contains an unsupported component");
//                }
//            }
//            data["objects"].push_back(std::move(item));
//        }
//        return data.dump(2); //The 2 here just specifies the indentation level the JSON output.
//    }
//
//    void SceneSerializer::Save(const JR::Scene& scene, const std::filesystem::path& path) {
//        std::ofstream file(path);
//        if (!file)
//            throw std::runtime_error("Cannot open scene for writing: " + path.string());
//        file << ToJson(scene) << '\n';
//        if (!file)
//            throw std::runtime_error("Cannot write scene: " + path.string());
//    }
//}
