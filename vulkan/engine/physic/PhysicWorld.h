#pragma once
#include <box2d/box2d.h>
class PhysicWorld
{
public:
	static PhysicWorld& Inst() {
		static PhysicWorld world;
		return world;
	}
	b2WorldId worldId;
	b2WorldId CreateWorld();
	void DestroyWorld();
};

