#include "SitAction.h"

#include "Action.h"

#include "physics/Physics.h"

#include "game/Game.h"
#include "game/player/Player.h"
#include "game/entity/Entity.h"


void InitSitAction(Action* action, Player* player)
{
	InitAction(action, ACTION_TYPE_SIT);

	action->rightAnimName = "sit";
	action->rightAnimMoveset = player->bodyModel;
	action->overrideRightWeapon = true;
	action->rightWeapon = nullptr;

	action->leftAnimName = "sit";
	action->leftAnimMoveset = player->bodyModel;
	action->overrideLeftWeapon = true;
	action->leftWeapon = nullptr;

	action->bodyAnimName = "sit";
	action->bodyAnimMoveset = nullptr;

	action->duration = 10;
	action->fullBodyAnim = true;
	action->lockPlayerRotation = true;
}

void StartSitAction(Action* action, Player* player)
{
}

void StopSitAction(Action* action, Player* player)
{
}

void UpdateSitAction(Action* action, Player* player)
{
}
