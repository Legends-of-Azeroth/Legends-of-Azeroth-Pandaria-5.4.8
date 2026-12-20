/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Terrace of Endless Spring (map 996) raid strategy "mop-toes". Bosses covered: Protectors of the Endless.

#ifndef PLAYERBOTS_MOPTOESSTRATEGY_H
#define PLAYERBOTS_MOPTOESSTRATEGY_H

#include "Strategy.h"

class MopToesStrategy : public Strategy
{
public:
    MopToesStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "mop-toes"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    void InitMultipliers(std::vector<Multiplier*>& multipliers) override;
};

#endif
