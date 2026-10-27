#pragma once
namespace JR {
	class Component {
	public:
		virtual ~Component() = default;

		virtual void init() {}
		virtual void update(float deltaTime) {}
	};
}
