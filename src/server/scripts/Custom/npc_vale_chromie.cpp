// SPDX-License-Identifier: GPL-2.0-only

/*
 * Vale of Eternal Blossoms phase toggle NPC.
 *
 * Chromie (entry 73691) stands near the Seat of Knowledge. She offers a
 * gossip option that switches the player between the pre-5.4 (restored) and
 * the 5.4 (destroyed) Vale of Eternal Blossoms.
 *
 * The actual state is stored as a hidden rewarded quest (entry 900001) so it
 * persists in `character_queststatus_rewarded`. `Player::ApplyValePhase` reads
 * that marker at login and adds/removes the phases directly; it is deliberately
 * not driven by `phase_area`, so leaving the zone cannot reset the choice.
 * Phase 3402 applies terrain swap 2000 (the base 5.0 ADTs); phase 3403 keeps
 * the default 5.4 terrain.
 */

#include "ScriptPCH.h"
#include "Player.h"
#include "ScriptedGossip.h"

enum ValeChromie
{
    ACTION_RESTORE_VALE      = 1001,
    ACTION_SHOW_DESTROYED    = 1002,
};

struct npc_vale_chromie : public ScriptedAI
{
    npc_vale_chromie(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        // The menu is DB-driven (menu 15958, conditions pick the option that
        // matches the current Vale state). In this code base
        // GetGossipOptionAction() returns the row's OptionType (GOSSIP_OPTION_GOSSIP,
        // i.e. 1), so read the action stored in ActionMenuID instead.
        GossipMenuItemData const* itemData =
            player->PlayerTalkClass->GetGossipMenu().GetItemData(gossipListId);
        uint32 const action = itemData ? itemData->GossipActionMenuId : 0;

        switch (action)
        {
            case ACTION_RESTORE_VALE:
                player->SetValeDestroyed(false);
                player->GetSession()->SendNotification("The Vale of Eternal Blossoms is restored.");
                CloseGossipMenuFor(player);
                return true;
            case ACTION_SHOW_DESTROYED:
                player->SetValeDestroyed(true);
                player->GetSession()->SendNotification("The Vale of Eternal Blossoms is scarred by the Horde.");
                CloseGossipMenuFor(player);
                return true;
            default:
                break;
        }

        return false;
    }
};

void AddSC_npc_vale_chromie()
{
    RegisterCreatureAI(npc_vale_chromie);
}
