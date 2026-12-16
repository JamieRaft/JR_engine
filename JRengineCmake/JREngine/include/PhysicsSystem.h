#pragma once
#include "box2d/box2d.h"
#include "Components/TransformComp.h"
#include "Components/PhysicsComp.h"
#include "GameObject.h"
namespace JR {

	class PhysicsSystem {
	public:

		void InitalisePhysicsBody(b2WorldId world, TransformComp& transform, PhysicsComp& physics,GameObject* owner);

		void Update(b2WorldId& world, float time);
		
	private:
		static constexpr float FixedTime = 1.f / 60.f;
		float accumulator = 0;
		

	};


}
