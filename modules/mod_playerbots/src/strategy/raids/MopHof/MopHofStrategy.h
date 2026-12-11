/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear (map 1009) raid strategy "mop-hof". Bosses covered: Imperial Vizier Zor'lok, Blade Lord Ta'yak, Garalon,
// Wind Lord Mel'jarak, Amber-Shaper Un'sok, Grand Empress Shek'zeer.

#ifndef PLAYERBOTS_MOPHOFSTRATEGY_H
#define PLAYERBOTS_MOPHOFSTRATEGY_H

#include "Strategy.h"

class MopHofStrategy : public Strategy
{
public:
    MopHofStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "mop-hof"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    void InitMultipliers(std::vector<Multiplier*>& multipliers) override;
};

#endif
