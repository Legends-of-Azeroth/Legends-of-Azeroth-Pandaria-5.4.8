/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - action context.

#ifndef PLAYERBOTS_MOPMSVACTIONCONTEXT_H
#define PLAYERBOTS_MOPMSVACTIONCONTEXT_H

#include "Action.h"
#include "AiObjectContext.h"
#include "MopMsvActions.h"
#include "NamedObjectContext.h"

class MopMsvActionContext : public NamedObjectContext<Action>
{
public:
    MopMsvActionContext()
    {
        creators["mop msv escape"] = &MopMsvActionContext::mop_msv_escape;
        creators["mop msv stone guard pick up"] = &MopMsvActionContext::mop_msv_stone_guard_pick_up;
        creators["mop msv stone guard separate"] = &MopMsvActionContext::mop_msv_stone_guard_separate;
        creators["mop msv focus target"] = &MopMsvActionContext::mop_msv_focus_target;
        creators["mop msv feng tank swap"] = &MopMsvActionContext::mop_msv_feng_tank_swap;
        creators["mop msv garajal return soul"] = &MopMsvActionContext::mop_msv_garajal_return_soul;
        creators["mop msv garajal tank swap"] = &MopMsvActionContext::mop_msv_garajal_tank_swap;
    }

private:
    static Action* mop_msv_escape(PlayerbotAI* botAI) { return new MopMsvEscapeAction(botAI); }
    static Action* mop_msv_stone_guard_pick_up(PlayerbotAI* botAI) { return new MopMsvStoneGuardPickUpAction(botAI); }
    static Action* mop_msv_stone_guard_separate(PlayerbotAI* botAI) { return new MopMsvStoneGuardSeparateAction(botAI); }
    static Action* mop_msv_focus_target(PlayerbotAI* botAI) { return new MopMsvFocusAction(botAI); }
    static Action* mop_msv_feng_tank_swap(PlayerbotAI* botAI) { return new MopMsvFengTankSwapAction(botAI); }
    static Action* mop_msv_garajal_return_soul(PlayerbotAI* botAI) { return new MopMsvGarajalReturnSoulAction(botAI); }
    static Action* mop_msv_garajal_tank_swap(PlayerbotAI* botAI) { return new MopMsvGarajalTankSwapAction(botAI); }
};

#endif
