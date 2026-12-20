/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopToesActions.h"
#include "AiObjectContext.h"
#include "MopToesShared.h"
#include "Playerbots.h"
#include <cmath>

bool MopToesEscapeAction::Execute(Event /*event*/)
{
    MopToes::Hazard const hazard = AI_VALUE(MopToes::Hazard, "mop toes hazard");
    if (hazard.kind == MopToes::HazardKind::None || IsWaitingForLastMove(MovementPriority::MOVEMENT_COMBAT))
        return false;

    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();
    float const bz = bot->GetPositionZ();
    float const dist = std::hypot(hazard.x - bx, hazard.y - by);
    if (dist < 0.5f)
        return false;

    float const baseAngle = std::atan2(hazard.y - by, hazard.x - bx);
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

bool MopToesHealTsulongAction::Execute(Event /*event*/)
{
    Creature* tsulong = MopToes::TsulongToHeal(bot);
    if (!tsulong)
        return false;

    static char const* const heals[] = {"greater heal", "heal", "flash heal",                // priest
                                        "divine light", "holy light", "flash of light",      // paladin
                                        "healing touch", "nourish", "regrowth",              // druid
                                        "greater healing wave", "healing wave", "healing surge",  // shaman
                                        "surging mist", "enveloping mist"};                  // monk
    for (char const* heal : heals)
        if (botAI->CanCastSpell(heal, tsulong) && botAI->CastSpell(heal, tsulong))
            return true;

    return false;
}

bool MopToesFocusAction::Execute(Event /*event*/)
{
    Unit* target = botAI->GetUnit(AI_VALUE(ObjectGuid, "mop toes focus target"));
    if (!target || AI_VALUE(Unit*, "current target") == target)
        return false;

    return Attack(target);
}
