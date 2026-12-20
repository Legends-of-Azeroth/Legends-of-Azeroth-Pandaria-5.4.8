/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Terrace of Endless Spring strategy "mop-toes" - the values behind the triggers (shape of raids/MopMsv/MopMsvValueContext.h).

#ifndef PLAYERBOTS_MOPTOESVALUECONTEXT_H
#define PLAYERBOTS_MOPTOESVALUECONTEXT_H

#include "MopToesShared.h"
#include "NamedObjectContext.h"
#include "Value.h"

// "mop toes hazard": where this bot has to go right now.
class MopToesHazardValue : public CalculatedValue<MopToes::Hazard>
{
public:
    MopToesHazardValue(PlayerbotAI* botAI) : CalculatedValue<MopToes::Hazard>(botAI, "mop toes hazard", 250) {}

protected:
    MopToes::Hazard Calculate() override
    {
        MopToes::Hazard hazard;
        MopToes::ComputeHazard(bot, hazard);
        return hazard;
    }
};

// "mop toes focus target": the unit this bot's damage should go to, empty for the normal target choice.
class MopToesFocusTargetValue : public CalculatedValue<ObjectGuid>
{
public:
    MopToesFocusTargetValue(PlayerbotAI* botAI) : CalculatedValue<ObjectGuid>(botAI, "mop toes focus target", 500) {}

protected:
    ObjectGuid Calculate() override { return MopToes::ComputeFocusTarget(bot); }
};

class MopToesValueContext : public NamedObjectContext<UntypedValue>
{
public:
    MopToesValueContext()
    {
        creators["mop toes hazard"] = &MopToesValueContext::mop_toes_hazard;
        creators["mop toes focus target"] = &MopToesValueContext::mop_toes_focus_target;
    }

private:
    static UntypedValue* mop_toes_hazard(PlayerbotAI* botAI) { return new MopToesHazardValue(botAI); }
    static UntypedValue* mop_toes_focus_target(PlayerbotAI* botAI) { return new MopToesFocusTargetValue(botAI); }
};

#endif
