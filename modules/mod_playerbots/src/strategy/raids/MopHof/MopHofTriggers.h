/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - triggers.

#ifndef PLAYERBOTS_MOPHOFTRIGGERS_H
#define PLAYERBOTS_MOPHOFTRIGGERS_H

#include "MopHofShared.h"
#include "Trigger.h"

// Active while the "mop hof hazard" value says the bot's current hazard is `kind`.
class MopHofHazardTrigger : public Trigger
{
public:
    MopHofHazardTrigger(PlayerbotAI* botAI, std::string const name, MopHof::HazardKind kind)
        : Trigger(botAI, name), _kind(kind)
    {
    }

    bool IsActive() override;

private:
    MopHof::HazardKind const _kind;
};

// DPS: "mop hof focus target" names a unit the bot is not attacking yet.
class MopHofFocusTrigger : public Trigger
{
public:
    MopHofFocusTrigger(PlayerbotAI* botAI) : Trigger(botAI, "mop hof focus target") {}
    bool IsActive() override;
};

#endif
