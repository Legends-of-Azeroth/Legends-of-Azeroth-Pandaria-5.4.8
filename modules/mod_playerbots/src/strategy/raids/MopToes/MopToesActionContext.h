/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Terrace of Endless Spring strategy "mop-toes" - action context.

#ifndef PLAYERBOTS_MOPTOESACTIONCONTEXT_H
#define PLAYERBOTS_MOPTOESACTIONCONTEXT_H

#include "Action.h"
#include "AiObjectContext.h"
#include "MopToesActions.h"
#include "NamedObjectContext.h"

class MopToesActionContext : public NamedObjectContext<Action>
{
public:
    MopToesActionContext()
    {
        creators["mop toes escape"] = &MopToesActionContext::mop_toes_escape;
        creators["mop toes focus target"] = &MopToesActionContext::mop_toes_focus_target;
        creators["mop toes heal tsulong"] = &MopToesActionContext::mop_toes_heal_tsulong;
    }

private:
    static Action* mop_toes_escape(PlayerbotAI* botAI) { return new MopToesEscapeAction(botAI); }
    static Action* mop_toes_focus_target(PlayerbotAI* botAI) { return new MopToesFocusAction(botAI); }
    static Action* mop_toes_heal_tsulong(PlayerbotAI* botAI) { return new MopToesHealTsulongAction(botAI); }
};

#endif
