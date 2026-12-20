/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear (map 1009) strategy "mop-hof". See MopHofShared.h for the mechanics and ids.

#include "MopHofStrategy.h"
#include "MopHofMultipliers.h"
#include "Playerbots.h"

void MopHofStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // --- Imperial Vizier Zor'lok ---
    // Everybody: off the gassed floor onto Zor'lok's platform, into the assigned Noise Cancelling zone for Force and
    // Verve, and out of the way of Attenuation's Sonic Rings.
    triggers.push_back(new TriggerNode("mop hof zl pheromones",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop hof zl noise zone",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop hof zl sonic ring",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 4), nullptr)));

    // --- Blade Lord Ta'yak ---
    // Everybody keeps out of the Tempest Slash tornadoes; the non-tanks stack on the Unseen Strike target.
    triggers.push_back(new TriggerNode("mop hof ty tornado",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop hof ty unseen stack",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_RAID + 5), nullptr)));

    // --- Garalon ---
    // Everybody keeps out from under him and off the Pheromone Trail; melee DPS hit his legs ("mop hof focus target").
    triggers.push_back(new TriggerNode("mop hof gl underneath",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop hof gl trail",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 4), nullptr)));
    triggers.push_back(new TriggerNode("mop hof focus target",
        NextAction::array(0, new NextAction("mop hof focus target", ACTION_RAID + 2), nullptr)));

    // --- Wind Lord Mel'jarak ---
    // Everybody off the Whirling Blade line, away from Wind Bombs and Corrosive Resin pools; the DPS clear the adds in
    // order (the "mop hof focus target" trigger above).
    triggers.push_back(new TriggerNode("mop hof mj blade",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop hof mj wind bomb",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop hof mj resin",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 4), nullptr)));

    // --- Amber-Shaper Un'sok ---
    // Everybody away from the Amber Scalpel and out of Burning Amber pools.
    triggers.push_back(new TriggerNode("mop hof us scalpel",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 5), nullptr)));
    triggers.push_back(new TriggerNode("mop hof us burning amber",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 4), nullptr)));

    // --- Grand Empress Shek'zeer ---
    // Cry of Terror: into a Dissonance Field; non-tanks out of Consuming Terror; a Visions of Demise target spreads.
    triggers.push_back(new TriggerNode("mop hof sz cry of terror",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 3), nullptr)));
    triggers.push_back(new TriggerNode("mop hof sz consuming terror",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 6), nullptr)));
    triggers.push_back(new TriggerNode("mop hof sz vision",
        NextAction::array(0, new NextAction("mop hof escape", ACTION_EMERGENCY + 4), nullptr)));
}

void MopHofStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new MopHofHazardMultiplier(botAI));
}
