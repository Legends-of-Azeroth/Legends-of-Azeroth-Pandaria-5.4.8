/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults (map 1008) raid strategy "mop-msv". Bosses covered: The Stone Guard, Feng the Accursed, Gara'jal the Spiritbinder,
// The Spirit Kings, Elegon, Will of the Emperor.

#ifndef PLAYERBOTS_MOPMSVSTRATEGY_H
#define PLAYERBOTS_MOPMSVSTRATEGY_H

#include "Strategy.h"

class MopMsvStrategy : public Strategy
{
public:
    MopMsvStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

    std::string const getName() override { return "mop-msv"; }

    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    void InitMultipliers(std::vector<Multiplier*>& multipliers) override;

    bool HasTargetExclusions() const override { return true; }
    void AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType type) override;
};

#endif
