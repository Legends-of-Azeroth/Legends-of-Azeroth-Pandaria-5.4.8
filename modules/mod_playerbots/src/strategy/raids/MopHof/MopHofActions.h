/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - actions.

#ifndef PLAYERBOTS_MOPHOFACTIONS_H
#define PLAYERBOTS_MOPHOFACTIONS_H

#include "AttackActions.h"
#include "MovementActions.h"

// Walks to the point the "mop hof hazard" value computed: the point first, then shorter and slightly turned steps so
// a wall on the line does not leave the bot standing still (same fan as raids/MopMsv/MopMsvActions.cpp).
class MopHofEscapeAction : public MovementAction
{
public:
    MopHofEscapeAction(PlayerbotAI* botAI) : MovementAction(botAI, "mop hof escape") {}
    bool Execute(Event event) override;
};

// Attacks the unit named by "mop hof focus target".
class MopHofFocusAction : public AttackAction
{
public:
    MopHofFocusAction(PlayerbotAI* botAI) : AttackAction(botAI, "mop hof focus target") {}
    bool Execute(Event event) override;
};

#endif
