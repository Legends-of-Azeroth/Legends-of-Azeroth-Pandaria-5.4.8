/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopMsvTriggers.h"
#include "AiObjectContext.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"

bool MopMsvHazardTrigger::IsActive()
{
    auto const& hazard = AI_VALUE_REF(MopMsv::Hazard, "mop msv hazard");
    return hazard.kind == _kind;
}

bool MopMsvStoneGuardPickUpTrigger::IsActive()
{
    auto const& plan = AI_VALUE_REF(MopMsv::TankPlan, "mop msv tank plan");
    if (plan.target.IsEmpty() || plan.separate)
        return false;

    Unit* target = botAI->GetUnit(plan.target);
    if (!target)
        return false;

    Unit* current = AI_VALUE(Unit*, "current target");
    return current != target || target->GetVictim() != bot;
}

bool MopMsvStoneGuardSeparateTrigger::IsActive()
{
    auto const& plan = AI_VALUE_REF(MopMsv::TankPlan, "mop msv tank plan");
    return plan.separate;
}

bool MopMsvFocusTrigger::IsActive()
{
    if (!bot->IsInCombat() || PlayerBotSpec::IsTank(bot) || PlayerBotSpec::IsHeal(bot))
        return false;

    ObjectGuid const focus = AI_VALUE(ObjectGuid, "mop msv focus target");
    if (focus.IsEmpty())
        return false;

    Unit* current = AI_VALUE(Unit*, "current target");
    return !current || current->GetGUID() != focus;
}

bool MopMsvFengTankSwapTrigger::IsActive()
{
    if (!MopMsv::FengShouldTaunt(bot))
        return false;

    Unit* current = AI_VALUE(Unit*, "current target");
    return !current || current->GetEntry() != MopMsv::MSV_NPC_FENG;
}

bool MopMsvGarajalReturnSoulTrigger::IsActive() { return MopMsv::ShouldReturnSoul(bot); }

bool MopMsvGarajalTankSwapTrigger::IsActive()
{
    if (!MopMsv::GarajalShouldTaunt(bot))
        return false;

    Unit* current = AI_VALUE(Unit*, "current target");
    return !current || current->GetEntry() != MopMsv::MSV_NPC_GARAJAL;
}
