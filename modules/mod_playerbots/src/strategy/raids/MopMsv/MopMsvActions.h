/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - actions.

#ifndef PLAYERBOTS_MOPMSVACTIONS_H
#define PLAYERBOTS_MOPMSVACTIONS_H

#include "Action.h"
#include "AttackActions.h"
#include "MovementActions.h"

// Shared walk: the point first, then shorter and slightly turned steps so a wall on the line does not leave the bot
// standing still (same fan as dungeons/MopMsp/MopMspActions.cpp).
class MopMsvMoveAction : public MovementAction
{
public:
    MopMsvMoveAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    bool MoveToward(float x, float y);
};

// Walks to the point the "mop msv hazard" value computed.
class MopMsvEscapeAction : public MopMsvMoveAction
{
public:
    MopMsvEscapeAction(PlayerbotAI* botAI) : MopMsvMoveAction(botAI, "mop msv escape") {}
    bool Execute(Event event) override;
};

// Stone Guard tank: attacks the assigned guardian; the class "lose aggro" taunt then pulls it off the other tank.
class MopMsvStoneGuardPickUpAction : public AttackAction
{
public:
    MopMsvStoneGuardPickUpAction(PlayerbotAI* botAI) : AttackAction(botAI, "mop msv stone guard pick up") {}
    bool Execute(Event event) override;
};

// Stone Guard off-tank: walks its guardians away from the main tank's pair.
class MopMsvStoneGuardSeparateAction : public MopMsvMoveAction
{
public:
    MopMsvStoneGuardSeparateAction(PlayerbotAI* botAI) : MopMsvMoveAction(botAI, "mop msv stone guard separate") {}
    bool Execute(Event event) override;
};

// Stone Guard DPS: attacks the guardian named by "mop msv focus target".
class MopMsvFocusAction : public AttackAction
{
public:
    MopMsvFocusAction(PlayerbotAI* botAI) : AttackAction(botAI, "mop msv focus target") {}
    bool Execute(Event event) override;
};

// Feng tank swap: target Feng; the class "lose aggro" taunt then takes him (MopMsvFengTauntMultiplier lets it through).
class MopMsvFengTankSwapAction : public AttackAction
{
public:
    MopMsvFengTankSwapAction(PlayerbotAI* botAI) : AttackAction(botAI, "mop msv feng tank swap") {}
    bool Execute(Event event) override;
};

// Gara'jal: casts Return Soul to leave the spirit world.
class MopMsvGarajalReturnSoulAction : public Action
{
public:
    MopMsvGarajalReturnSoulAction(PlayerbotAI* botAI) : Action(botAI, "mop msv garajal return soul") {}
    bool Execute(Event event) override;
};

// Gara'jal tank swap: target him; the class "lose aggro" taunt then takes him.
class MopMsvGarajalTankSwapAction : public AttackAction
{
public:
    MopMsvGarajalTankSwapAction(PlayerbotAI* botAI) : AttackAction(botAI, "mop msv garajal tank swap") {}
    bool Execute(Event event) override;
};

#endif
