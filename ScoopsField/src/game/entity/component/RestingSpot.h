#pragma once

#include "game/entity/EntityBase.h"

#include "model/Model.h"

#include "physics/RigidBody.h"


struct Entity;

struct RestingSpot : EntityBase
{
	RigidBody body;
};


void InitRestingSpot(RestingSpot* restingSpot, vec3 position, quat rotation);
void DestroyRestingSpot(RestingSpot* restingSpot);

bool InteractRestingSpot(RestingSpot* restingSpot, Entity* by);

void UpdateRestingSpot(RestingSpot* restingSpot);
void RenderRestingSpot(RestingSpot* restingSpot);
