/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - multipliers.

#ifndef PLAYERBOTS_MOPMSVMULTIPLIERS_H
#define PLAYERBOTS_MOPMSVMULTIPLIERS_H

#include "Multiplier.h"

// While the bot has a hazard to leave, or an off-tank is dragging its guardians away, no other movement may pull it
// back (shape of dungeons/MopMsp/MopMspMultipliers.cpp MopMspHazardMultiplier).
class MopMsvHazardMultiplier : public Multiplier
{
public:
    MopMsvHazardMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "mop msv hazard") {}
    float GetValue(Action* action) override;
};

// Stone Guard: the generic target pickers must not undo the tank assignment or the DPS focus
// (shape of MopMspFocusMultiplier).
class MopMsvStoneGuardTargetMultiplier : public Multiplier
{
public:
    MopMsvStoneGuardTargetMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "mop msv stone guard target") {}
    float GetValue(Action* action) override;
};

// Feng and Gara'jal: a tank may taunt the boss only when a swap is due, so the two tanks do not fight over him.
class MopMsvFengTauntMultiplier : public Multiplier
{
public:
    MopMsvFengTauntMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "mop msv feng taunt") {}
    float GetValue(Action* action) override;
};

#endif
