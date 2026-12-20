/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - triggers.

#ifndef PLAYERBOTS_MOPMSVTRIGGERS_H
#define PLAYERBOTS_MOPMSVTRIGGERS_H

#include "MopMsvShared.h"
#include "Trigger.h"

// Active while the "mop msv hazard" value says the bot's current hazard is `kind`.
class MopMsvHazardTrigger : public Trigger
{
public:
    MopMsvHazardTrigger(PlayerbotAI* botAI, std::string const name, MopMsv::HazardKind kind)
        : Trigger(botAI, name), _kind(kind)
    {
    }

    bool IsActive() override;

private:
    MopMsv::HazardKind const _kind;
};

// Stone Guard tank: a guardian assigned to this tank is not on it yet.
class MopMsvStoneGuardPickUpTrigger : public Trigger
{
public:
    MopMsvStoneGuardPickUpTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop msv stone guard pick up") {}
    bool IsActive() override;
};

// Stone Guard off-tank: its guardians stand too close to the main tank's pair (they would gain energy).
class MopMsvStoneGuardSeparateTrigger : public Trigger
{
public:
    MopMsvStoneGuardSeparateTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop msv stone guard separate") {}
    bool IsActive() override;
};

// Stone Guard DPS: not attacking the guardian in True Form.
class MopMsvFocusTrigger : public Trigger
{
public:
    MopMsvFocusTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop msv focus target") {}
    bool IsActive() override;
};

// Feng: this tank should take Feng now (the other tank has FENG_SWAP_STACKS of the phase debuff) and is not on him.
class MopMsvFengTankSwapTrigger : public Trigger
{
public:
    MopMsvFengTankSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop msv feng tank swap") {}
    bool IsActive() override;
};

// Gara'jal: over in the spirit world with nothing left to kill: go back.
class MopMsvGarajalReturnSoulTrigger : public Trigger
{
public:
    MopMsvGarajalReturnSoulTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop msv garajal return soul", 1000) {}
    bool IsActive() override;
};

// Gara'jal: this tank should take him (the tank holding him is banished) and is not on him.
class MopMsvGarajalTankSwapTrigger : public Trigger
{
public:
    MopMsvGarajalTankSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop msv garajal tank swap") {}
    bool IsActive() override;
};

#endif
