/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopMsvActions.h"
#include "AiObjectContext.h"
#include "MopMsvShared.h"
#include "Playerbots.h"
#include <cmath>

bool MopMsvMoveAction::MoveToward(float x, float y)
{
    if (IsWaitingForLastMove(MovementPriority::MOVEMENT_COMBAT))
        return false;

    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();
    float const bz = bot->GetPositionZ();
    float const dist = std::hypot(x - bx, y - by);
    if (dist < 0.5f)
        return false;

    float const baseAngle = std::atan2(y - by, x - bx);
    static float const turns[] = {0.0f, 0.6f, -0.6f, 1.2f, -1.2f};
    static float const scales[] = {1.0f, 0.7f, 1.4f, 0.45f};
    for (float const turn : turns)
    {
        for (float const scale : scales)
        {
            float const angle = baseAngle + turn;
            float dx = bx + std::cos(angle) * dist * scale;
            float dy = by + std::sin(angle) * dist * scale;
            float dz = bz;
            if (!bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bx, by, bz, dx, dy, dz))
                continue;

            if (MoveTo(bot->GetMapId(), dx, dy, dz, false, false, true, true, MovementPriority::MOVEMENT_COMBAT))
                return true;
        }
    }

    return false;
}

bool MopMsvEscapeAction::Execute(Event /*event*/)
{
    MopMsv::Hazard const hazard = AI_VALUE(MopMsv::Hazard, "mop msv hazard");
    if (hazard.kind == MopMsv::HazardKind::None)
        return false;

    return MoveToward(hazard.x, hazard.y);
}

bool MopMsvStoneGuardPickUpAction::Execute(Event /*event*/)
{
    MopMsv::TankPlan const plan = AI_VALUE(MopMsv::TankPlan, "mop msv tank plan");
    Unit* target = botAI->GetUnit(plan.target);
    if (!target || !target->IsAlive())
        return false;

    if (AI_VALUE(Unit*, "current target") == target)
        return false;  // already on it: the class "lose aggro" trigger taunts

    return Attack(target);
}

bool MopMsvStoneGuardSeparateAction::Execute(Event /*event*/)
{
    MopMsv::TankPlan const plan = AI_VALUE(MopMsv::TankPlan, "mop msv tank plan");
    if (!plan.separate)
        return false;

    return MoveToward(plan.x, plan.y);
}

bool MopMsvFocusAction::Execute(Event /*event*/)
{
    Unit* target = botAI->GetUnit(AI_VALUE(ObjectGuid, "mop msv focus target"));
    if (!target || AI_VALUE(Unit*, "current target") == target)
        return false;

    return Attack(target);
}

bool MopMsvFengTankSwapAction::Execute(Event /*event*/)
{
    Creature* feng = bot->FindNearestCreature(MopMsv::MSV_NPC_FENG, 100.0f);
    if (!feng || !feng->IsAlive() || AI_VALUE(Unit*, "current target") == feng)
        return false;

    return Attack(feng);
}

bool MopMsvGarajalReturnSoulAction::Execute(Event /*event*/)
{
    if (!MopMsv::ShouldReturnSoul(bot))
        return false;

    // Return Soul is the extra-action button of the spirit world; triggered so a bot needs no button
    bot->CastSpell(bot, MopMsv::MSV_SPELL_RETURN_SOUL, true);
    return true;
}

bool MopMsvGarajalTankSwapAction::Execute(Event /*event*/)
{
    Creature* garajal = bot->FindNearestCreature(MopMsv::MSV_NPC_GARAJAL, 120.0f);
    if (!garajal || !garajal->IsAlive() || AI_VALUE(Unit*, "current target") == garajal)
        return false;

    return Attack(garajal);
}
