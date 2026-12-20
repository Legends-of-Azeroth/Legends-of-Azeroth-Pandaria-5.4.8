/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// MoP raid strategies, looked up by name from PlayerbotAI::ApplyInstanceStrategies (shape of AC
// Ai/Raid/RaidStrategyContext.h). Each raid adds its include + creator + factory line here.

#ifndef PLAYERBOTS_RAIDSTRATEGYCONTEXT_H
#define PLAYERBOTS_RAIDSTRATEGYCONTEXT_H

#include "MopHofStrategy.h"
#include "MopMsvStrategy.h"
#include "MopToesStrategy.h"
#include "NamedObjectContext.h"
#include "Strategy.h"

class RaidStrategyContext : public NamedObjectContext<Strategy>
{
public:
    RaidStrategyContext() : NamedObjectContext<Strategy>(false, true)
    {
        creators["mop-msv"] = &RaidStrategyContext::mop_msv;  // Mogu'shan Vaults (map 1008)
        creators["mop-hof"] = &RaidStrategyContext::mop_hof;  // Heart of Fear (map 1009)
        creators["mop-toes"] = &RaidStrategyContext::mop_toes;  // Terrace of Endless Spring (map 996)
        // not yet: "mop-tot" Throne of Thunder (1098), "mop-soo" Siege of Orgrimmar (1136)
    }

private:
    static Strategy* mop_msv(PlayerbotAI* botAI) { return new MopMsvStrategy(botAI); }
    static Strategy* mop_hof(PlayerbotAI* botAI) { return new MopHofStrategy(botAI); }
    static Strategy* mop_toes(PlayerbotAI* botAI) { return new MopToesStrategy(botAI); }
};

#endif
