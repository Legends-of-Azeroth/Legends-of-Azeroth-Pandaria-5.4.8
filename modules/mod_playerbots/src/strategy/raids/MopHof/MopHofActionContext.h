/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - action context.

#ifndef PLAYERBOTS_MOPHOFACTIONCONTEXT_H
#define PLAYERBOTS_MOPHOFACTIONCONTEXT_H

#include "Action.h"
#include "AiObjectContext.h"
#include "MopHofActions.h"
#include "NamedObjectContext.h"

class MopHofActionContext : public NamedObjectContext<Action>
{
public:
    MopHofActionContext()
    {
        creators["mop hof escape"] = &MopHofActionContext::mop_hof_escape;
        creators["mop hof focus target"] = &MopHofActionContext::mop_hof_focus_target;
    }

private:
    static Action* mop_hof_escape(PlayerbotAI* botAI) { return new MopHofEscapeAction(botAI); }
    static Action* mop_hof_focus_target(PlayerbotAI* botAI) { return new MopHofFocusAction(botAI); }
};

#endif
