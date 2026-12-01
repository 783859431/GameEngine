#include "PhysicWorld.h"

b2WorldId PhysicWorld::CreateWorld()
{
    if (b2World_IsValid(worldId))
    {
        return worldId;
    }
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = { 0,5 };
    worldId = b2CreateWorld(&worldDef);
    return worldId;
}

void PhysicWorld::DestroyWorld()
{
    if (b2World_IsValid(worldId))
    {
        b2DestroyWorld(worldId);
    }
}


