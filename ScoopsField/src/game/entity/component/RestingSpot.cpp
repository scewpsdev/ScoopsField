#include "RestingSpot.h"

#include "game/player/action/Action.h"


void InitRestingSpot(RestingSpot* restingSpot, vec3 position, quat rotation)
{
	InitEntity((Entity*)restingSpot, ENTITY_TYPE_RESTING_SPOT);
	restingSpot->position = position;
	restingSpot->rotation = rotation;
	restingSpot->model = GetModel("entities/object/carpet/carpet.glb");

	InitRigidBody(&restingSpot->body, RIGID_BODY_STATIC, restingSpot->position, rotation, restingSpot);

	AABB boundingBox = restingSpot->model->boundingBox;
	vec3 size = boundingBox.max - boundingBox.min;
	vec3 center = (boundingBox.min + boundingBox.max) * 0.5f;
	size = max(size, vec3(0.02f));
	AddBoxCollider(&restingSpot->body, size, center, quat::Identity, ENTITY_FILTER_INTERACTABLE, 0, false);
}

void DestroyRestingSpot(RestingSpot* restingSpot)
{
	DestroyRigidBody(&restingSpot->body);
}

bool InteractRestingSpot(RestingSpot* restingSpot, Entity* by)
{
	Action action = {};
	InitSitAction(&action, &game->player);
	QueueAction(game->player.actions, action, game->player);
	return true;
}

void UpdateRestingSpot(RestingSpot* restingSpot)
{
}

void RenderRestingSpot(RestingSpot* restingSpot)
{
	RenderModel(&game->renderer, restingSpot->model, nullptr, ModelMatrix((Entity*)restingSpot));
}
