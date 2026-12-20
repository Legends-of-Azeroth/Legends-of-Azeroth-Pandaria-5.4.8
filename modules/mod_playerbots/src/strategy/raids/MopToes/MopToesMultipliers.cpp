/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopToesMultipliers.h"
#include "AiObjectContext.h"
#include "MopToesActions.h"
#include "MopToesShared.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"

float MopToesHazardMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<MovementAction*>(action) && !dynamic_cast<CastReachTargetSpellAction*>(action))
        return 1.0f;

    if (dynamic_cast<MopToesEscapeAction*>(action))
        return 1.0f;

    auto const& hazard = AI_VALUE_REF(MopToes::Hazard, "mop toes hazard");
    return hazard.kind == MopToes::HazardKind::None ? 1.0f : 0.0f;
}
