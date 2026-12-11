/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopMsvMultipliers.h"
#include "AiObjectContext.h"
#include "AttackersValue.h"
#include "ChooseTargetActions.h"
#include "MopMsvActions.h"
#include "MopMsvShared.h"
#include "MovementActions.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"

float MopMsvHazardMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) && !dynamic_cast<CastReachTargetSpellAction*>(action))
        return 1.0f;

    if (dynamic_cast<MopMsvMoveAction*>(action))
        return 1.0f;

    auto const& hazard = AI_VALUE_REF(MopMsv::Hazard, "mop msv hazard");
    if (hazard.kind != MopMsv::HazardKind::None)
        return 0.0f;

    if (PlayerBotSpec::IsTank(bot))
    {
        auto const& plan = AI_VALUE_REF(MopMsv::TankPlan, "mop msv tank plan");
        if (plan.separate)
            return 0.0f;
    }

    return 1.0f;
}

float MopMsvStoneGuardTargetMultiplier::GetValue(Action* action)
{
    bool const picker = dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<DpsAoeAction*>(action) ||
                        dynamic_cast<TankAssistAction*>(action);
    bool const drop = !picker && dynamic_cast<DropTargetAction*>(action) != nullptr;
    if (!picker && !drop)
        return 1.0f;

    if (!bot->IsInCombat() || PlayerBotSpec::IsHeal(bot))
        return 1.0f;

    ObjectGuid wanted;
    if (PlayerBotSpec::IsTank(bot))
        wanted = AI_VALUE_REF(MopMsv::TankPlan, "mop msv tank plan").target;
    else
        wanted = AI_VALUE(ObjectGuid, "mop msv focus target");

    if (wanted.IsEmpty())
        return 1.0f;

    if (!drop)
        return 0.0f;

    // keep the wanted target even if the generic code wants to drop it, but drop a dead / invalid one
    Unit* current = AI_VALUE(Unit*, "current target");
    if (!current || current->GetGUID() != wanted || !current->IsAlive() || !AttackersValue::IsValidTarget(current, bot))
        return 1.0f;

    return 0.0f;
}

namespace
{
// The class taunts by action name: covers the Monk's Provoke, which EncounterHelpers::IsTauntAction lacks.
bool IsTaunt(Action* action)
{
    static char const* const names[] = {"taunt", "growl", "dark command", "death grip", "hand of reckoning",
                                        "provoke", "challenging roar", "righteous defense"};
    std::string const name = action->getName();
    for (char const* taunt : names)
        if (name == taunt)
            return true;

    return false;
}
}

float MopMsvFengTauntMultiplier::GetValue(Action* action)
{
    if (!PlayerBotSpec::IsTank(bot) || !IsTaunt(action))
        return 1.0f;

    return MopMsv::FengBlockTaunt(bot) || MopMsv::GarajalBlockTaunt(bot) ? 0.0f : 1.0f;
}
