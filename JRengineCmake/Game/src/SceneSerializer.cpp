#include <SceneSerializer.h>
#include <Components/TransformComp.h>
#include <Components/TextureComp.h>
#include <Components/PhysicsComp.h>
#include <Components/CollisionComponent.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>
#include <filesystem>

namespace JRgame {
        using json = nlohmann::json;

 

        JR::Scene SceneSerializer::FromJson( const std::string& filename, JR::PhysicsSystem& physicsSystem,
            b2WorldId worldid, JR::AudioSystem& audio, JR::CameraSystem& camera,JR::ResourceManager& resources) {
            std::ifstream file(filename);
            if (!file) throw std::runtime_error("Cannot open file: " + filename);
            const auto data = json::parse(file);
   
            JR::Scene scene(data.at("name").get<std::string>());
            if (data.contains("tilemap")) {
                const auto& tm = data["tilemap"];
                int tileSize = tm.value("tileSize", 64);
                float startX = tm.value("startX", 0.0f);
                float startY = tm.value("startY", 0.0f);
            
         
                const auto& tiles = tm.at("tiles");
                const auto& grid = tm.at("grid");
              
                for (size_t row = 0; row < grid.size(); ++row) {
                    for (size_t col = 0; col < grid[row].size(); ++col) {
                        int tileId = grid[row][col].get<int>();
                        if (tileId == 0) continue; 

                        std::string key = std::to_string(tileId);
                        if (!tiles.contains(key)) continue;

                        const auto& blueprint = tiles[key];
                        std::string baseName = blueprint.value("name", "Tile");
                        auto& tileObj = scene.CreateObject(baseName + "_" + std::to_string(row) + "_" + std::to_string(col));
                  
                      
                      
        

                        for (const auto& comp : blueprint["components"]) {
                            std::string type = comp["type"];
                            if (type == "Transform") {
                                auto* transform = tileObj.AddComponent<JR::TransformComp>();
                                transform->x = startX + (col * tileSize);
                     
                                transform->scaleX = comp.value("width", 0.f);
                                transform->scaleY = comp.value("height", 0.f);
                                transform->y = startY + (row * tileSize - transform->scaleY);
                            }
                            if (type == "Texture") {
                                std::string texturepath = comp.value("texture", "");
                                auto* texture = tileObj.AddComponent<JR::TextureComp>(texturepath);
                             
                            
                          
                                texture->texturePath = texturepath;
                            }
                            else if (type == "Collision") {
                                auto* collision = tileObj.AddComponent<JR::CollisonComp>();
                                std::string coltype = comp.value("CollisionType", "");
                                if (coltype == "Player") {
                                    collision->m_myType = JR::EntType::Player;
                                }
                                else  if (coltype == "Floor") {
                                    collision->m_myType = JR::EntType::Floor;
                                }
                                
                                else  if (coltype == "CheckPoint") {
                                    collision->m_myType = JR::EntType::Checkpoint;
                                }
                                else  if (coltype == "ENDGOAL") {
                                    collision->m_myType = JR::EntType::ENDGOAL;
                                    
                                }

                            }
                            else if (type == "Physics") {
                                auto* physics = tileObj.AddComponent<JR::PhysicsComp>();
                                physics->density = comp.value("density", 0.0f);
                                physics->collisionevents = comp["collisionevents"];
                                physics->sensorevents = comp["sensorevents"];
                                physics->isSensor = comp["issensor"];
                                std::string bodyTypeStr = comp.value("b2BodyType", "");
                                if (bodyTypeStr == "staticBody") {
                                    physics->type = b2_staticBody;
                                }
                                else if (bodyTypeStr == "dynamicBody") {
                                    physics->type = b2_dynamicBody;
                                }
                                else {
                                    throw std::runtime_error("Invalid b2BodyType value: " + bodyTypeStr);
                                }
                            }
                        }
                    }
                }
            }

            for (const auto& item : data["objects"]) {
        
                auto& object = scene.CreateObject(item["name"].get<std::string>());
    
                for (const auto& comp : item["components"]) {
                    std::string type = comp["type"];
                    if (type == "Transform") {
                        auto* transform = object.AddComponent<JR::TransformComp>();
                        transform->x = comp.value("x", 0.0f);
                        transform->y = comp.value("y", 0.0f);
                        transform->scaleX = comp.value("width", 0.f);
                        transform->scaleY = comp.value("height", 0.f);
                    }
                    else if (type == "Texture") {
                        std::string texturepath = comp.value("texture", "");
                        auto* texture = object.AddComponent<JR::TextureComp>(texturepath);
                        texture->texturePath = texturepath;
                      
                    }
                    else if (type == "Collision") {
                        auto* collision = object.AddComponent<JR::CollisonComp>();
                        std::string coltype = comp.value("CollisionType","");
                        if (coltype == "Player") {
                            collision->m_myType = JR::EntType::Player;
                        }
                        else  if (coltype == "Floor") {
                            collision->m_myType = JR::EntType::Floor;
                        }
                        else  if (coltype == "CheckPoint") {
                            collision->m_myType = JR::EntType::Checkpoint;
                        }
                        else  if (coltype == "ENDGOAL") {
                            collision->m_myType = JR::EntType::ENDGOAL;

                        }

                        
                    }
                    else if (type == "Physics") {
                        auto* physics = object.AddComponent<JR::PhysicsComp>();

                        std::string bodyId = comp.value("b2BodyId", "");
                        physics->density = comp.value("density", 0.0f);
                        physics->collisionevents = comp["collisionevents"];
                        physics->sensorevents = comp["sensorevents"];
                        physics->isSensor = comp["issensor"];
                        std::string bodyTypeStr = comp.value("b2BodyType", "");
                     if (bodyTypeStr == "staticBody") {
                        physics->type = b2_staticBody;
                        } 
                     else if (bodyTypeStr == "dynamicBody") {
                        physics->type = b2_dynamicBody;
           
                        } 
                     else {
                        throw std::runtime_error("Invalid b2BodyType value: " + bodyTypeStr);
                        }
                    
                    }
          
                }
            }
            if (data.contains("audio")) {
                std::cout << "contains audio";
                for (const auto& item : data["audio"]) {
                    std::string name = item["name"];
                    std::string filepath = item["path"];
                    bool sfx = item["sfx"];
                    resources.LoadAudio(name, filepath, sfx);
                }
            }
            if (data.contains("Camera")) {
                for (const auto& item : data["Camera"]) {

                    if (item.contains("position")) {
                        float posX = item["position"][0].get<float>();
                        float posy = item["position"][1].get<float>();
                        camera.setCameraPosition(posX, posy);
                    }
                    if (item.contains("ScreenDimensions")) {
                        float posX = item["ScreenDimensions"][0].get<float>();
                        float posy = item["ScreenDimensions"][1].get<float>();
                        camera.SetScreenDimensions(posX, posy);
                    }
                    if (item.contains("LevelDimensions")) {
                        float posX = item["LevelDimensions"][0].get<float>();
                        float posy = item["LevelDimensions"][1].get<float>();
                        camera.SetLevelDimensions(posX, posy);
                    }
                    if (item.contains("type")) {
                        std::string type = item.value("type", "");
                        if (type == "AutoScroller") {
                            camera.SetCameraType(JR::CameraType::AutoScroller);
                        }
                        else if (type == "PlayerLock") {
                            camera.SetCameraType(JR::CameraType::PlayerLock);
                        }
                    }
                    if (item.contains("velocity")) {
                        float velocity = item.value("velocity", 0.f);
                        camera.SetScrollVelocity(velocity);
                    }


                }
            }

            
            scene.Start( physicsSystem, worldid,resources);
            return scene;
        }
    

    std::string SceneSerializer::ToJson(const JR::Scene& scene, JR::CameraSystem& camera) {
        json data = {
      {"name", scene.Name()},
      {"objects", json::array()},
      {"audio", json::array()},
        {"Camera", json::array({
                {
                    {"position", { camera.GetPosition().x, camera.GetPosition().y}}
                }
            })}
        };

        for (const auto& object : scene.Objects()) {
            json item = {
                {"name", object->GetName()},
                {"components", json::array()}
            };

 
                if (const auto* transform = object->GetComponent<JR::TransformComp>()) {
                    item["components"].push_back({
                        {"type", "Transform"},
                        {"x", transform->x},
                        {"y", transform->y},
                        { "width", transform->scaleX },
                         { "height", transform->scaleY },
                        });
                }
                if (const auto* texture = object->GetComponent<JR::TextureComp>()) {
                    item["components"].push_back({
                        {"type", "Texture"},
                        {"texture", texture->texturePath}
                        });
                }
                 if (const auto* collision = object->GetComponent<JR::CollisonComp>()) {
                    std::string colType = "";
                    if (collision->m_myType == JR::EntType::Player) colType = "Player";
                    else if (collision->m_myType == JR::EntType::Floor) colType = "Floor";
                    else if (collision->m_myType == JR::EntType::Checkpoint) colType = "CheckPoint";
                    else if (collision->m_myType == JR::EntType::ENDGOAL) colType = "ENDGOAL";
                    item["components"].push_back({
                        {"type", "Collision"},
                        {"CollisionType", colType}
                        });
                }
                if (const auto* physics = object->GetComponent<JR::PhysicsComp>()) {
                    std::string bodyTypeStr = (physics->type == b2_dynamicBody) ? "dynamicBody" : "staticBody";

                    item["components"].push_back({
                        {"type", "Physics"},
                        {"density", physics->density},
                        {"collisionevents", physics->collisionevents},
                        {"sensorevents", physics->sensorevents},
                        {"issensor", physics->isSensor},
                        {"b2BodyType", bodyTypeStr}
                        });
                }
            
            data["objects"].push_back(std::move(item));
        }
        return data.dump(2);
    }

    void SceneSerializer::Save(const JR::Scene& scene, const std::string& path, JR::CameraSystem& camera) {
        std::ofstream file(path);
     
        if (!file)
            throw std::runtime_error("Cannot open scene for writing: " + path);
        file << ToJson(scene,camera) << '\n';
        if (!file)
            throw std::runtime_error("Cannot write scene: " + path);
    }
}

