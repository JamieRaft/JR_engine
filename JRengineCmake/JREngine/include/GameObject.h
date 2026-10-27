#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Components/Components.h"
namespace JR {
	class GameObject;

	class GameObject {
	

	private:
	
		std::vector<std::string, std::unique_ptr<JR::Component>> components;
	public:
		template<class T>
		T* AddComponent() {
			T* component = new T();
			components.push_back(component);
		
			return component;
		}
		template<class T>
		T* GetComponent() noexcept {
			static_assert(std::is_base_of_v<Component, T>);
			for (const auto& component : components_) {
				if (auto* match = dynamic_cast<T*>(component.get()))
					return match;
			}
			return nullptr;
		}
	};
}