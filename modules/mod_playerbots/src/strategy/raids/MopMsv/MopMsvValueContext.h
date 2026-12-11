/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - the values behind the triggers (shape of dungeons/MopMsp/MopMspValueContext.h):
// one CalculatedValue per question, so triggers, actions and multipliers read one cached answer.

#ifndef PLAYERBOTS_MOPMSVVALUECONTEXT_H
#define PLAYERBOTS_MOPMSVVALUECONTEXT_H

#include "MopMsvShared.h"
#include "NamedObjectContext.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Unit.h"
#include "Value.h"

// "mop msv hazard": where this bot has to go right now (Cobalt Mine, Amethyst Pool, Jasper Chains partner).
class MopMsvHazardValue : public CalculatedValue<MopMsv::Hazard>
{
public:
    MopMsvHazardValue(PlayerbotAI* botAI) : CalculatedValue<MopMsv::Hazard>(botAI, "mop msv hazard", 250) {}

protected:
    MopMsv::Hazard Calculate() override
    {
        MopMsv::Hazard hazard;
        MopMsv::ComputeHazard(bot, hazard);
        return hazard;
    }
};

// "mop msv tank plan": the Stone Guard guardian (Elegon Celestial Protector, Qin-Xi / Jan-Xi) this tank must hold,
// and where to drag it.
class MopMsvTankPlanValue : public CalculatedValue<MopMsv::TankPlan>
{
public:
    MopMsvTankPlanValue(PlayerbotAI* botAI) : CalculatedValue<MopMsv::TankPlan>(botAI, "mop msv tank plan", 500) {}

protected:
    MopMsv::TankPlan Calculate() override { return MopMsv::ComputeTankPlan(bot); }
};

// "mop msv focus target": the unit the DPS should hit (Stone Guard: a guardian in True Form; Gara'jal: a spirit
// world minion or the totem; Spirit Kings: a Pinning Arrow; Elegon: a protector off the platform, an Energy Charge,
// an Empyreal Focus; Will of the Emperor: Emperor's Rage).
class MopMsvFocusTargetValue : public CalculatedValue<ObjectGuid>
{
public:
    MopMsvFocusTargetValue(PlayerbotAI* botAI) : CalculatedValue<ObjectGuid>(botAI, "mop msv focus target", 1000) {}

protected:
    ObjectGuid Calculate() override { return MopMsv::ComputeFocusTarget(bot); }
};

// "mop msv exclusions": units no target picker may choose (Gara'jal's Spirit Totem unless this bot's team is ready,
// Meng during a strong Cowardice, an Elegon Celestial Protector on the platform or dying).
class MopMsvExclusionsValue : public CalculatedValue<GuidVector>
{
public:
    MopMsvExclusionsValue(PlayerbotAI* botAI) : CalculatedValue<GuidVector>(botAI, "mop msv exclusions", 500) {}

protected:
    GuidVector Calculate() override { return MopMsv::ComputeExclusions(bot); }
};

class MopMsvValueContext : public NamedObjectContext<UntypedValue>
{
public:
    MopMsvValueContext()
    {
        creators["mop msv hazard"] = &MopMsvValueContext::mop_msv_hazard;
        creators["mop msv tank plan"] = &MopMsvValueContext::mop_msv_tank_plan;
        creators["mop msv focus target"] = &MopMsvValueContext::mop_msv_focus_target;
        creators["mop msv exclusions"] = &MopMsvValueContext::mop_msv_exclusions;
    }

private:
    static UntypedValue* mop_msv_hazard(PlayerbotAI* botAI) { return new MopMsvHazardValue(botAI); }
    static UntypedValue* mop_msv_tank_plan(PlayerbotAI* botAI) { return new MopMsvTankPlanValue(botAI); }
    static UntypedValue* mop_msv_focus_target(PlayerbotAI* botAI) { return new MopMsvFocusTargetValue(botAI); }
    static UntypedValue* mop_msv_exclusions(PlayerbotAI* botAI) { return new MopMsvExclusionsValue(botAI); }
};

#endif
