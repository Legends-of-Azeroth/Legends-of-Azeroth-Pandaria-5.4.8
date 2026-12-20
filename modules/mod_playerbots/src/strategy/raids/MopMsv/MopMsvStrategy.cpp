/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults (map 1008) strategy "mop-msv". See MopMsvShared.h for the mechanics and ids.

#include "MopMsvStrategy.h"
#include "MopMsvMultipliers.h"
#include "Playerbots.h"

void MopMsvStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // --- The Stone Guard ---
    // Everybody: leave Cobalt Mines and Amethyst Pools, walk to the Jasper Chains partner.
    triggers.push_back(new TriggerNode("mop msv cobalt mine",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop msv amethyst pool",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 4), nullptr)));
    triggers.push_back(new TriggerNode("mop msv jasper chains",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_RAID + 5), nullptr)));

    // Tanks: hold the assigned guardians (main tank: the petrifying one + a partner; off-tanks: the rest, apart).
    triggers.push_back(new TriggerNode("mop msv stone guard pick up",
        NextAction::array(0, new NextAction("mop msv stone guard pick up", ACTION_RAID + 4), nullptr)));
    triggers.push_back(new TriggerNode("mop msv stone guard separate",
        NextAction::array(0, new NextAction("mop msv stone guard separate", ACTION_RAID + 3), nullptr)));

    // DPS: hit a guardian in True Form (health is shared; Solid Stone takes almost no damage).
    triggers.push_back(new TriggerNode("mop msv focus target",
        NextAction::array(0, new NextAction("mop msv focus target", ACTION_RAID + 1), nullptr)));

    // --- Feng the Accursed ---
    // Everybody: on Feng during Arcane Velocity, far out during Epicenter, out of the Lightning Charge lanes, the
    // Wildfire Spark target away from the group, out of the fire, apart from Arcane Resonance.
    triggers.push_back(new TriggerNode("mop msv feng velocity",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv feng epicenter",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv feng fist",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop msv feng spark target",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 3), nullptr)));
    triggers.push_back(new TriggerNode("mop msv feng wildfire",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 4), nullptr)));
    triggers.push_back(new TriggerNode("mop msv feng resonance",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_RAID + 5), nullptr)));

    // Tanks: swap at FENG_SWAP_STACKS of the phase debuff (no taunting otherwise, see MopMsvFengTauntMultiplier).
    triggers.push_back(new TriggerNode("mop msv feng tank swap",
        NextAction::array(0, new NextAction("mop msv feng tank swap", ACTION_RAID + 4), nullptr)));

    // --- Gara'jal the Spiritbinder ---
    // The totem team walks onto the Spirit Totem (and kills it once all are there, see the focus value); everybody
    // else keeps away from it. Over in the spirit world: kill the Shadowy Minions (focus), then Return Soul.
    triggers.push_back(new TriggerNode("mop msv garajal totem gather",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_RAID + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv garajal totem keep out",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_RAID + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv garajal return soul",
        NextAction::array(0, new NextAction("mop msv garajal return soul", ACTION_RAID + 7), nullptr)));

    // Tanks: the free tank takes Gara'jal while the other one is banished (no taunting otherwise).
    triggers.push_back(new TriggerNode("mop msv garajal tank swap",
        NextAction::array(0, new NextAction("mop msv garajal tank swap", ACTION_RAID + 4), nullptr)));

    // --- The Spirit Kings ---
    // Everybody: out of Annihilate and Volley cones and the Flanking Mogu lanes; the fixated player kites its
    // Undying Shadow and the others keep out of shadows and their pools. DPS free pinned players (focus value) and
    // stop hitting Meng during a strong Cowardice (exclusions value).
    triggers.push_back(new TriggerNode("mop msv sk annihilate",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv sk volley",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv sk flanking",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop msv sk shadow kite",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 3), nullptr)));
    triggers.push_back(new TriggerNode("mop msv sk shadow",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 2), nullptr)));

    // --- Elegon ---
    // Everybody: off the centre once the floor is gone, out of a dying protector's Total Annihilation, out of the
    // walls of lightning; non-tanks out of Celestial Breath. The first off-tank drags each Celestial Protector off the
    // platform ("mop msv tank plan"), the DPS kill it there, then Energy Charges and the Empyreal Foci in pairs
    // ("mop msv focus target"); the protector is excluded while shielded on the platform.
    triggers.push_back(new TriggerNode("mop msv el floorless",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 8), nullptr)));
    triggers.push_back(new TriggerNode("mop msv el annihilation",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv el breath",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop msv el wall",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 4), nullptr)));

    // --- Will of the Emperor ---
    // Everybody out of a winding-up Devastating Arc; everybody but its target out of Energizing Smash. The main tank
    // holds Qin-Xi and the first off-tank Jan-Xi ("mop msv tank plan"); the DPS kill Emperor's Rage first.
    triggers.push_back(new TriggerNode("mop msv we arc",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop msv we smash",
        NextAction::array(0, new NextAction("mop msv escape", ACTION_EMERGENCY + 5), nullptr)));
}

void MopMsvStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new MopMsvHazardMultiplier(botAI));
    multipliers.push_back(new MopMsvStoneGuardTargetMultiplier(botAI));
    multipliers.push_back(new MopMsvFengTauntMultiplier(botAI));
}

// Gara'jal: nobody picks the Spirit Totem except its team once every member stands on it.
void MopMsvStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType /*type*/)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    auto const& excluded = AI_VALUE_REF(GuidVector, "mop msv exclusions");
    exclusions.insert(excluded.begin(), excluded.end());
}
