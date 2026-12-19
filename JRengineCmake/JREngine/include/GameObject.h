#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Components/Components.h"
namespace JR {

	class GameObject {


	private:
		std::string Name;
		std::vector<std::unique_ptr<JR::Component>> components;
	public:
		GameObject::GameObject(std::string name) : Name(std::move(name)) {
		}
		std::string GetName() { return Name; }
		template<class T, class ... Args>

		T* AddComponent(Args&&... args) {

			auto component = std::make_unique<T>(std::forward<Args>(args)...); // Create a unique_ptr for the component
			T* componentPtr = component.get();      // Get the raw pointer before transferring ownership
			components.push_back(std::move(component)); // Move the unique_ptr into the vector
			return componentPtr;
		}
		template<class T, class ... Args>
		// searches through all the objects components until it finds the desired component returns null if it doesnt have the component
		T* GetComponent(Args&&... args) noexcept {

			for (const auto& component : components) {
				if (auto* match = dynamic_cast<T*>(component.get()))
					return match;
			}
			return nullptr;
		}
		// Checks if the gameobject has a component or nor
		template<class T>
		bool HasComponent() {
			for (const auto& component : components) {
				if (dynamic_cast<T*> (component.get()) != nullptr){
					return true;
				}
		
			}
			return false;
		}
	};
}