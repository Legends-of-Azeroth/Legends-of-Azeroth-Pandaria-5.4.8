/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Terrace of Endless Spring strategy "mop-toes" - multipliers.

#ifndef PLAYERBOTS_MOPTOESMULTIPLIERS_H
#define PLAYERBOTS_MOPTOESMULTIPLIERS_H

#include "Multiplier.h"

// While a hazard is active, only "mop toes escape" may move the bot (no chasing or reaching for range).
class MopToesHazardMultiplier : public Multiplier
{
public:
    MopToesHazardMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "mop toes hazard") {}
    float GetValue(Action* action) override;
};

#endif
