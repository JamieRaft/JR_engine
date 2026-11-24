#include "PhysicsSystem.h"

namespace JR {

	void JR::PhysicsSystem::InitalisePhysicsBody(b2WorldId world, TransformComp& transform, PhysicsComp& physics)
	{
		b2BodyDef body = b2DefaultBodyDef();
		body.type = physics.type;
		body.position = { transform.x,transform.y };
		
		physics.bodyid = b2CreateBody(world, &body);
		if (body.type == b2_dynamicBody) {
			b2Body_SetAwake(physics.bodyid, true);
		}
		
		b2Polygon hitbox = b2MakeBox(transform.scaleX * 0.5, transform.scaleY * 0.5);
		b2ShapeDef shape = b2DefaultShapeDef();
		shape.density = physics.density;
		shape.material.friction = physics.friction;

		b2CreatePolygonShape(physics.bodyid, &shape, &hitbox);

	}



	void JR::PhysicsSystem::Update(b2WorldId& world, float time)
	{
		accumulator += time;
		while (accumulator >= FixedTime) {
			b2World_Step(world, FixedTime, 4);
			accumulator -= FixedTime;

		}
	}
}

