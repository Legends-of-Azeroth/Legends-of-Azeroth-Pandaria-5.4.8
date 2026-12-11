/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - multipliers.

#ifndef PLAYERBOTS_MOPHOFMULTIPLIERS_H
#define PLAYERBOTS_MOPHOFMULTIPLIERS_H

#include "Multiplier.h"

// While a hazard is active, only "mop hof escape" may move the bot (no chasing or reaching for range).
class MopHofHazardMultiplier : public Multiplier
{
public:
    MopHofHazardMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "mop hof hazard") {}
    float GetValue(Action* action) override;
};

#endif
