#include "PhysicsSystem.h"
#include "PhysicsSystem.h"
#include "GameObject.h"
#include "Components/CollisionComponent.h"
namespace JR {

	void JR::PhysicsSystem::InitalisePhysicsBody(b2WorldId world, TransformComp& transform, PhysicsComp& physics,GameObject* owner)
	{
		b2BodyDef body = b2DefaultBodyDef();
		body.type = physics.type;
		body.position = { transform.x,transform.y };
		body.userData = owner;
		physics.bodyid = b2CreateBody(world, &body);
		if (body.type == b2_dynamicBody) {
			b2Body_SetAwake(physics.bodyid, true);
		}
		
		b2Polygon hitbox = b2MakeBox(transform.scaleX * 0.5, transform.scaleY * 0.5);
		b2ShapeDef shape = b2DefaultShapeDef();
		shape.density = physics.density;
		shape.material.friction = physics.friction;
		shape.enableContactEvents = physics.collisionevents;
		shape.enableSensorEvents = physics.sensorevents;
		shape.isSensor = physics.isSensor;
		b2CreatePolygonShape(physics.bodyid, &shape, &hitbox);

	}



	void JR::PhysicsSystem::Update(b2WorldId& world, float time)
	{
		accumulator += time;
		while (accumulator >= FixedTime) {
			b2World_Step(world, FixedTime, 4);
			accumulator -= FixedTime;

		}
		// Poll collisions immediately after each physics step
		b2ContactEvents contactEvents = b2World_GetContactEvents(world);
		b2SensorEvents sensorevents = b2World_GetSensorEvents(world);

		for (int i = 0; i < sensorevents.beginCount; ++i) {
			b2SensorBeginTouchEvent* sensor = &sensorevents.beginEvents[i];

			auto firstBody = b2Shape_GetBody(sensor->sensorShapeId);
			auto secondBody = b2Shape_GetBody(sensor->visitorShapeId);

	
			auto ent1 = static_cast<JR::GameObject*>(b2Body_GetUserData(firstBody));
			auto ent2 = static_cast<JR::GameObject*>(b2Body_GetUserData(secondBody));

		

				//Check if the two entities that are touching have the CollisionResponseComponent			if (registry.any_of<CollisionResponseComponent>(ent1) && registry.any_of<CollisionResponseComponent>(ent2))
			
				//This is where the collision response happens.
				//In this case we get the health components and apply damage.
			


				if (ent1->GetComponent<JR::CollisonComp>() && ent2->GetComponent<JR::CollisonComp>() && ent1 != ent2)
				{
					//This is where the collision response happens.
					//In this case we get the health components and apply damage.
					auto* collision1 = ent1->GetComponent<JR::CollisonComp>();
					auto* collision2 = ent2->GetComponent<JR::CollisonComp>();
				
				
					collision1->m_entities_touching_this_frame.insert(std::make_pair(ent2, collision2->m_myType));
					collision2->m_entities_touching_this_frame.insert(std::make_pair(ent1, collision1->m_myType));
				}


			
		}



		for (int i = 0; i < contactEvents.beginCount; ++i) {
			b2ContactBeginTouchEvent* beginEvent = contactEvents.beginEvents + i;

			b2BodyId bodyA = b2Shape_GetBody(beginEvent->shapeIdA);
			b2BodyId bodyB = b2Shape_GetBody(beginEvent->shapeIdB);
			auto ent1 = static_cast<JR::GameObject*>(b2Body_GetUserData(bodyA));
			auto ent2 = static_cast<JR::GameObject*>(b2Body_GetUserData(bodyB));

			if ((ent1->GetComponent<JR::CollisonComp>() && ent2->GetComponent<JR::CollisonComp>()) && ent1 != ent2) {
				auto* collison1 = ent1->GetComponent<JR::CollisonComp>();
				auto* collison2 = ent2->GetComponent<JR::CollisonComp>();

				collison1->m_entities_touching_this_frame.insert(std::make_pair(ent2, collison2->m_myType));
				collison2->m_entities_touching_this_frame.insert(std::make_pair(ent1, collison1->m_myType));
			}
			  

		}
		for (int i = 0; i < contactEvents.endCount; ++i)
		{
			b2ContactEndTouchEvent* contact = &contactEvents.endEvents[i];

			//Get two touching bodies 
			auto bodyA = b2Shape_GetBody(contact->shapeIdA);
			auto bodyB = b2Shape_GetBody(contact->shapeIdB);


			//Important: Get the two entities from the touching b2Bodies
			// Note here we get cast the void* into a uintptr_t and finally into an entt::entity
			// The entt entity ID (32bits) is easily stored in the void pointer, saving us from pointing to a memory location (64 bits) 
			auto ent1 = static_cast<JR::GameObject*>(b2Body_GetUserData(bodyA));
			auto ent2 = static_cast<JR::GameObject*>(b2Body_GetUserData(bodyB));

			
				//Check if the two entities that are touching have the CollisionResponseComponent AND a health component
			if (ent1->GetComponent<JR::CollisonComp>() && ent2->GetComponent<JR::CollisonComp>() && ent1 != ent2)
			{
				//This is where the collision response happens.
				//In this case we get the health components and apply damage.
				auto* collision1 = ent1->GetComponent<JR::CollisonComp>();
				auto* collision2 = ent2->GetComponent<JR::CollisonComp>();

				collision1->m_entities_touching_this_frame.erase(ent2);

				collision2->m_entities_touching_this_frame.erase(ent1);


			}
		}
		for (int i = 0; i < sensorevents.endCount; ++i)
		{
			b2SensorEndTouchEvent* sensor = &sensorevents.endEvents[i];

			//Get two touching bodies 
			auto firstBody = b2Shape_GetBody(sensor->sensorShapeId);
			auto secondBody = b2Shape_GetBody(sensor->visitorShapeId);



			//Important: Get the two entities from the touching b2Bodies
			// Note here we get cast the void* into a uintptr_t and finally into an entt::entity
			// The entt entity ID (32bits) is easily stored in the void pointer, saving us from pointing to a memory location (64 bits) 
			auto ent1 = static_cast<JR::GameObject*>(b2Body_GetUserData(firstBody));
			auto ent2 = static_cast<JR::GameObject*>(b2Body_GetUserData(secondBody));


			//Check if the two entities that are touching have the CollisionResponseComponent AND a health component
			if (ent1->GetComponent<JR::CollisonComp>() && ent2->GetComponent<JR::CollisonComp>() && ent1 != ent2)
			{
				//This is where the collision response happens.
				//In this case we get the health components and apply damage.
				auto* collision1 = ent1->GetComponent<JR::CollisonComp>();
				auto* collision2 = ent2->GetComponent<JR::CollisonComp>();

				collision1->m_entities_touching_this_frame.erase(ent2);

				collision2->m_entities_touching_this_frame.erase(ent1);


			}
		}
	}

}

