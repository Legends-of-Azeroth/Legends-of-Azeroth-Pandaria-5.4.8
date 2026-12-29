/*
* This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#include "GameObject.h"
#include "GossipDef.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Vehicle.h"

#include <map>
#include <set>

enum
{
    NPC_SKYFIRE_GYROCOPTER  = 66297,
    NPC_GYROCOPTER_TURRET   = 66299,
    NPC_SHIP_1_EXPLOSIVES   = 66530,
    NPC_SHIP_2_EXPLOSIVES   = 66559,
    NPC_BARRICADE_1_TARGET = 66383,
    NPC_BARRICADE_2_TARGET = 66384,
    NPC_GARROSHAR_GRUNT    = 66398,
    NPC_RELL_END           = 66407,

    GO_HORDE_BARRICADE     = 215683,
    GO_BARRICADE_BURNING   = 215693,

    QUEST_UNLEASH_HELL     = 31732,

    // Waypoint path of the pre-programmed attack run (waypoint_data.id)
    PATH_BOMBING_RUN       = 3173201,

    SPELL_SUMMON_SKYFIRE_GYROCOPTER = 130323,
    SPELL_SHIP_EXPLOSION   = 130513,
    SPELL_PARACHUTE        = 44795,
    SPELL_SKYFIRE_PARACHUTE = 130883,

    SEAT_GYROCOPTER_TURRET = 0,

    MAP_JADE_FOREST        = 870,
};

Position const SkyfireDeckPosition = { -653.568f, -1482.470f, 130.285f, 5.09636f };
Position const Ship1Center = { -974.0f, -1625.0f, 8.0f, 0.0f };
Position const Ship2Center = { -1065.0f, -1390.0f, 6.0f, 0.0f };
// Where Tester stands on the Stygian Scar deck.
Position const StygianCenter = { -1213.62f, -1490.43f, 4.91f, 0.0f };

// The gyrocopter is the moving platform the player clicks; the turret rides in
// seat 0 and provides the vehicle UI and the Torpedo Rocket spells.
class npc_gyrocopter_turret : public CreatureScript
{
public:
    npc_gyrocopter_turret() : CreatureScript("npc_gyrocopter_turret") { }

    struct npc_gyrocopter_turretAI : public ScriptedAI
    {
        npc_gyrocopter_turretAI(Creature* creature) : ScriptedAI(creature) { }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
        {
            Player* player = passenger->ToPlayer();
            if (!player)
                return;

            if (apply)
                return;

            // Leaving the turret while the attack run is in the air would drop
            // the player into the ocean, so put them back on the deck. This is
            // deferred: a teleport during the vehicle-exit event is discarded.
            if (player->IsInWorld() && player->GetMapId() == MAP_JADE_FOREST && player->GetDistance(SkyfireDeckPosition) > 40.0f)
            {
                ObjectGuid playerGuid = player->GetGUID();
                player->m_Events.AddLambdaEventAtOffset([playerGuid]()
                {
                    Player* exitingPlayer = ObjectAccessor::FindPlayer(playerGuid);
                    if (!exitingPlayer || !exitingPlayer->IsInWorld())
                        return;

                    if (exitingPlayer->GetMapId() == MAP_JADE_FOREST && exitingPlayer->GetDistance(SkyfireDeckPosition) > 40.0f)
                        exitingPlayer->TeleportTo(MAP_JADE_FOREST, SkyfireDeckPosition.GetPositionX(), SkyfireDeckPosition.GetPositionY(),
                            SkyfireDeckPosition.GetPositionZ(), SkyfireDeckPosition.GetOrientation());
                }, 500);
            }

            // Park the gyrocopter back on the deck for the next player.
            if (Creature* gyrocopter = me->GetVehicleCreatureBase())
            {
                if (gyrocopter->IsInWorld() && gyrocopter->GetDistance(SkyfireDeckPosition) > 40.0f)
                {
                    gyrocopter->GetMotionMaster()->MoveIdle();
                    gyrocopter->NearTeleportTo(SkyfireDeckPosition.GetPositionX(), SkyfireDeckPosition.GetPositionY(),
                        SkyfireDeckPosition.GetPositionZ(), SkyfireDeckPosition.GetOrientation());
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_gyrocopter_turretAI(creature);
    }
};

class npc_skyfire_gyrocopter : public CreatureScript
{
public:
    npc_skyfire_gyrocopter() : CreatureScript("npc_skyfire_gyrocopter") { }

    struct npc_skyfire_gyrocopterAI : public ScriptedAI
    {
        npc_skyfire_gyrocopterAI(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid _turretGuid;
        bool _running = false;

        void JustAppeared() override
        {
            AttachTurret();
            _running = false;
            me->GetMotionMaster()->MoveIdle();
        }

        bool HasPlayerPassenger()
        {
            Vehicle* kit = me->GetVehicleKit();
            if (!kit)
                return false;

            Unit* turret = kit->GetPassenger(SEAT_GYROCOPTER_TURRET);
            if (!turret || !turret->GetVehicleKit())
                return false;

            for (SeatMap::const_iterator itr = turret->GetVehicleKit()->Seats.begin(); itr != turret->GetVehicleKit()->Seats.end(); ++itr)
                if (Unit* passenger = ObjectAccessor::GetUnit(*me, itr->second.Passenger.Guid))
                    if (passenger->ToPlayer())
                        return true;

            return false;
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            bool hasPlayer = HasPlayerPassenger();

            if (!_running)
            {
                // Start the pre-programmed attack run as soon as someone is seated.
                if (hasPlayer)
                {
                    _running = true;
                    me->GetMotionMaster()->MovePath(PATH_BOMBING_RUN, true);
                }
                return;
            }

            // Park on the deck again after the run came back without a passenger.
            if (!hasPlayer && me->GetDistance(SkyfireDeckPosition) < 40.0f)
            {
                _running = false;
                me->GetMotionMaster()->MoveIdle();
                return;
            }

            // Safety net: if the waypoint generator is lost mid-run, restart it.
            if (hasPlayer && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != WAYPOINT_MOTION_TYPE)
                me->GetMotionMaster()->MovePath(PATH_BOMBING_RUN, true);
        }

        void OnSpellClick(Unit* clicker, bool& result) override
        {
            Player* player = clicker->ToPlayer();
            if (!player || player->GetQuestStatus(QUEST_UNLEASH_HELL) != QUEST_STATUS_INCOMPLETE)
                return;

            AttachTurret();

            Vehicle* kit = me->GetVehicleKit();
            if (!kit)
                return;

            // The turret's control seat has the vehicle UI and the Torpedo
            // Rocket spells; the gyrocopter is only the moving platform.
            Unit* turret = kit->GetPassenger(SEAT_GYROCOPTER_TURRET);
            if (!turret)
                return;

            if (!player->IsOnVehicle() && turret->GetVehicleKit() && turret->GetVehicleKit()->HasEmptySeat(0))
                player->EnterVehicle(turret, 0);

            // The click spell also phases the player and leaves a periodic dummy
            // aura behind; the bombing run does not use phase 1700 in this DB.
            player->RemoveAurasDueToSpell(SPELL_SUMMON_SKYFIRE_GYROCOPTER);

            result = true;
        }

        void AttachTurret()
        {
            Vehicle* kit = me->GetVehicleKit();
            if (!kit || kit->GetPassenger(SEAT_GYROCOPTER_TURRET))
                return;

            if (TempSummon* turret = me->SummonCreature(NPC_GYROCOPTER_TURRET, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
            {
                turret->EnterVehicle(me, SEAT_GYROCOPTER_TURRET);
                _turretGuid = turret->GetGUID();
            }
        }

        void Unsummoned() override
        {
            if (Creature* turret = ObjectAccessor::GetCreature(*me, _turretGuid))
                turret->DespawnOrUnsummon();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_skyfire_gyrocopterAI(creature);
    }
};

// Rell speaks when he finishes running in after Ga'trul.
class npc_rell_right_tool : public CreatureScript
{
public:
    npc_rell_right_tool() : CreatureScript("npc_rell_right_tool") { }

    struct npc_rell_right_toolAI : public ScriptedAI
    {
        npc_rell_right_toolAI(Creature* creature) : ScriptedAI(creature) { }

        void MovementInform(uint32 type, uint32 pointId) override
        {
            if (type == POINT_MOTION_TYPE && pointId == 0)
                Talk(0);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_rell_right_toolAI(creature);
    }
};

// Clear the bombing run when the quest is abandoned or turned in.
class quest_unleash_hell : public QuestScript
{
public:
    quest_unleash_hell() : QuestScript("quest_unleash_hell") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (quest->GetQuestId() != QUEST_UNLEASH_HELL)
            return;

        if (newStatus == QUEST_STATUS_INCOMPLETE)
        {
            // Push the objective amounts again on accept; clients can keep
            // stale 1/1 data for a quest whose objectives changed on the server.
            player->PlayerTalkClass->SendQuestQueryResponse(quest);
            return;
        }

        if (newStatus != QUEST_STATUS_NONE && newStatus != QUEST_STATUS_COMPLETE)
            return;

        player->PlayerTalkClass->SendQuestQueryResponse(quest);

        bool exitScheduled = false;
        if (Vehicle* vehicle = player->GetVehicle())
            if (Unit* base = vehicle->GetBase())
                if (base->GetEntry() == NPC_GYROCOPTER_TURRET || base->GetEntry() == NPC_SKYFIRE_GYROCOPTER)
                {
                    // Do not tear the vehicle down from inside the spell/quest update
                    // that completed the last objective.
                    ObjectGuid playerGuid = player->GetGUID();
                    player->m_Events.AddLambdaEventAtOffset([playerGuid]()
                    {
                        Player* questPlayer = ObjectAccessor::FindPlayer(playerGuid);
                        if (!questPlayer)
                            return;

                        if (Vehicle* questVehicle = questPlayer->GetVehicle())
                            if (Unit* questBase = questVehicle->GetBase())
                                if (questBase->GetEntry() == NPC_GYROCOPTER_TURRET || questBase->GetEntry() == NPC_SKYFIRE_GYROCOPTER)
                                    questPlayer->ExitVehicle();

                        // Apply the post-quest ground phase immediately.
                        questPlayer->UpdateAreaAndZonePhase();
                    }, 1);

                    exitScheduled = true;
                }

        if (!exitScheduled)
            player->UpdateAreaAndZonePhase();
    }
};

// Rell runs in after Ga'trul is confronted and speaks before the turn-in.
class quest_right_tool_for_the_job : public QuestScript
{
public:
    quest_right_tool_for_the_job() : QuestScript("quest_right_tool_for_the_job") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (quest->GetQuestId() != 31735)
            return;

        if (newStatus == QUEST_STATUS_COMPLETE)
        {
            if (Creature* rell = player->FindNearestCreature(NPC_RELL_END, 200.0f))
            {
                // Stage Rell behind the player, have him run to the end of the
                // dock, then speak once he arrives.
                Position behind = player->GetPosition();
                player->MovePosition(behind, 20.0f, player->GetAngle(-764.355f, -1696.83f));

                float ground = player->GetMap()->GetWaterOrGroundLevel(player->GetPhaseMask(), behind.GetPositionX(),
                    behind.GetPositionY(), behind.GetPositionZ());
                behind.m_positionZ = ground + 0.5f;

                rell->NearTeleportTo(behind.GetPositionX(), behind.GetPositionY(), behind.GetPositionZ(), behind.GetOrientation());
                rell->GetMotionMaster()->MovePoint(0, Position(-830.578f, -1800.87f, 4.27553f, 0.0f));
            }

            player->UpdateAreaAndZonePhase();
        }
        else if (newStatus == QUEST_STATUS_REWARDED)
            player->UpdateAreaAndZonePhase();
    }
};

// Re-send the quest data on login so a stale client quest cache is refreshed,
// and return the player to the deck when they leave the bombing-run vehicle.
class player_unleash_hell_refresh : public PlayerScript
{
public:
    player_unleash_hell_refresh() : PlayerScript("player_unleash_hell_refresh") { }

    void OnLogin(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_UNLEASH_HELL) == QUEST_STATUS_NONE)
            return;

        if (Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_UNLEASH_HELL))
            player->PlayerTalkClass->SendQuestQueryResponse(quest);
    }

    // CreatureAI is disabled while a player controls a vehicle, so the turret AI
    // never sees the exit. Detect it here instead.
    void OnUpdate(Player* player, uint32 /*diff*/) override
    {
        // Skyfire Parachute: keep the slow fall while airborne, then clear the
        // parachute auras once the player has landed.
        ObjectGuid playerGuid = player->GetGUID();
        if (player->HasAura(SPELL_PARACHUTE))
        {
            if (player->IsFalling() || player->IsInWater())
                _parachuteFalling.insert(playerGuid);
            else if (_parachuteFalling.erase(playerGuid))
            {
                player->RemoveAurasDueToSpell(SPELL_PARACHUTE);
                player->RemoveAurasDueToSpell(SPELL_SKYFIRE_PARACHUTE);
            }
        }

        if (Vehicle* vehicle = player->GetVehicle())
        {
            Unit* base = vehicle->GetBase();
            if (!base)
                return;

            Creature* gyrocopter = nullptr;
            if (base->GetEntry() == NPC_GYROCOPTER_TURRET)
                gyrocopter = base->ToCreature() ? base->ToCreature()->GetVehicleCreatureBase() : nullptr;
            else if (base->GetEntry() == NPC_SKYFIRE_GYROCOPTER)
                gyrocopter = base->ToCreature();

            if (gyrocopter)
                _bombingRunPlayers[player->GetGUID()] = gyrocopter->GetGUID();

            return;
        }

        if (_bombingRunPlayers.empty())
            return;

        auto itr = _bombingRunPlayers.find(player->GetGUID());
        if (itr == _bombingRunPlayers.end())
            return;

        ObjectGuid gyrocopterGuid = itr->second;
        _bombingRunPlayers.erase(itr);

        if (!player->IsInWorld() || player->GetMapId() != MAP_JADE_FOREST)
            return;

        if (Creature* gyrocopter = ObjectAccessor::GetCreature(*player, gyrocopterGuid))
        {
            if (gyrocopter->IsInWorld() && gyrocopter->GetDistance(SkyfireDeckPosition) > 40.0f)
            {
                gyrocopter->GetMotionMaster()->MoveIdle();
                gyrocopter->NearTeleportTo(SkyfireDeckPosition.GetPositionX(), SkyfireDeckPosition.GetPositionY(),
                    SkyfireDeckPosition.GetPositionZ(), SkyfireDeckPosition.GetOrientation());
            }
        }

        // The teleport and turret cleanup are deferred: doing them inside the
        // vehicle-exit update is silently dropped.
        player->m_Events.AddLambdaEventAtOffset([playerGuid, gyrocopterGuid]()
        {
            Player* exitingPlayer = ObjectAccessor::FindPlayer(playerGuid);
            if (!exitingPlayer || !exitingPlayer->IsInWorld() || exitingPlayer->GetMapId() != MAP_JADE_FOREST)
                return;

            // Drop the old turret so the next boarding summons a clean one.
            if (Creature* gyrocopter = ObjectAccessor::GetCreature(*exitingPlayer, gyrocopterGuid))
            {
                if (Vehicle* kit = gyrocopter->GetVehicleKit())
                {
                    if (Unit* turret = kit->GetPassenger(SEAT_GYROCOPTER_TURRET))
                    {
                        if (!turret->GetVehicleKit() || turret->GetVehicleKit()->HasEmptySeat(0))
                        {
                            turret->ExitVehicle();
                            if (Creature* turretCreature = turret->ToCreature())
                                turretCreature->DespawnOrUnsummon();
                        }
                    }
                }
            }

            if (exitingPlayer->GetDistance(SkyfireDeckPosition) > 40.0f)
                exitingPlayer->TeleportTo(MAP_JADE_FOREST, SkyfireDeckPosition.GetPositionX(),
                    SkyfireDeckPosition.GetPositionY(), SkyfireDeckPosition.GetPositionZ(), SkyfireDeckPosition.GetOrientation());
        }, 1000);
    }

private:
    std::map<ObjectGuid, ObjectGuid> _bombingRunPlayers;
    std::set<ObjectGuid> _parachuteFalling;
};

// 130629 - Shredder Round, fired by the turret's Full Autofire aura (130630).
// It is a 10 yard ground-target AoE; when the periodic trigger provides no aim
// point, use the gunner's target / nearest enemy / a point in front so the
// round always has a valid impact location.
class spell_skyfire_machine_gun : public SpellScript
{
    PrepareSpellScript(spell_skyfire_machine_gun);

    void SelectDest(SpellDestination& dest)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        // A real player-aimed destination is already good.
        if (WorldLocation const* explDest = GetExplTargetDest())
            if (explDest->GetExactDist2d(caster) > 5.0f)
                return;

        Unit* target = caster->GetVictim();
        if (!target || caster->GetDistance(target) > 60.0f)
            target = caster->SelectNearbyTarget(nullptr, 60.0f);

        if (target)
        {
            dest.Relocate(target->GetPosition());
            return;
        }

        Position pos = caster->GetPosition();
        caster->MovePosition(pos, 30.0f, caster->GetOrientation());
        dest.Relocate(pos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_skyfire_machine_gun::SelectDest, EFFECT_0, TARGET_DEST_TRAJ);
    }
};

// 130721 - Torpedo Rocket impact. A hit on a ship's explosives sets the ship
// on fire and credits Bladefist Reaper / Stygian Scar.
class spell_skyfire_torpedo : public SpellScript
{
    PrepareSpellScript(spell_skyfire_torpedo);

    bool IsObjectiveDone(Player* player, uint32 objectId)
    {
        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_UNLEASH_HELL);
        if (!quest)
            return true;

        for (QuestObjective const& objective : quest->Objectives)
            if (uint32(objective.ObjectID) == objectId)
                return player->GetQuestObjectiveCounter(objective.ID) >= uint32(objective.Amount);

        return true;
    }

    void HitShip(Player* player, WorldLocation const* dest, uint32 explosiveEntry, uint32 creditEntry, Position const& shipCenter)
    {
        std::list<Creature*> explosives;
        player->GetCreatureListWithEntryInGrid(explosives, explosiveEntry, 100.0f);

        bool hit = dest->GetExactDist2d(shipCenter) < 25.0f;
        std::list<Creature*> destroyed;
        for (Creature* explosive : explosives)
        {
            if (explosive->GetDistance(*dest) >= 25.0f)
                continue;

            hit = true;
            for (Creature* other : explosives)
                if (other->GetDistance(*dest) < 35.0f)
                    destroyed.push_back(other);
        }

        if (!hit)
            return;

        bool objectiveDone = IsObjectiveDone(player, creditEntry);

        // Blow up the barrels; their death is the ship's destruction.
        for (Creature* explosive : destroyed)
            if (explosive->IsAlive())
                player->Kill(explosive, false);

        if (!objectiveDone)
        {
            player->CastSpell(dest->GetPositionX(), dest->GetPositionY(), dest->GetPositionZ(), SPELL_SHIP_EXPLOSION, true);
            player->KilledMonsterCredit(creditEntry);
        }
    }

    void CreditShipAtCenter(Player* player, WorldLocation const* dest, Position const& center, uint32 creditEntry)
    {
        if (dest->GetExactDist2d(center) >= 25.0f)
            return;

        if (IsObjectiveDone(player, creditEntry))
            return;

        player->CastSpell(dest->GetPositionX(), dest->GetPositionY(), dest->GetPositionZ(), SPELL_SHIP_EXPLOSION, true);
        player->KilledMonsterCredit(creditEntry);
    }

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        Player* player = caster->ToPlayer();
        if (!player)
            if (Unit* owner = caster->GetCharmerOrOwnerPlayerOrPlayerItself())
                player = owner->ToPlayer();

        if (!player || player->GetQuestStatus(QUEST_UNLEASH_HELL) != QUEST_STATUS_INCOMPLETE)
            return;

        WorldLocation const* dest = GetExplTargetDest();
        if (!dest)
            return;

        HitShip(player, dest, NPC_SHIP_1_EXPLOSIVES, 66401, Ship1Center);
        HitShip(player, dest, NPC_SHIP_2_EXPLOSIVES, 66400, Ship2Center);
        CreditShipAtCenter(player, dest, StygianCenter, 66401);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_skyfire_torpedo::HandleAfterCast);
    }
};

// 130546 - Sully's Flaregun. The barricade bunnies' SmartAI listens for
// SPELLHIT on this spell, but the spell's nearby-entry target can pick other
// units. Invoke the bunny's handler directly and swap the barricade visual.
class spell_sully_flaregun : public SpellScript
{
    PrepareSpellScript(spell_sully_flaregun);

    void HandleAfterCast()
    {
        Unit* caster = GetCaster();
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (!player)
            return;

        std::list<Creature*> bunnies;
        player->GetCreatureListWithEntryInGrid(bunnies, NPC_BARRICADE_1_TARGET, 40.0f);
        player->GetCreatureListWithEntryInGridAppend(bunnies, NPC_BARRICADE_2_TARGET, 40.0f);

        Creature* target = nullptr;
        float bestDist = 41.0f;
        for (Creature* bunny : bunnies)
        {
            if (!bunny->IsAlive())
                continue;

            float dist = player->GetDistance(bunny);
            if (dist < bestDist)
            {
                bestDist = dist;
                target = bunny;
            }
        }

        if (!target)
            return;

        // Retail SmartAI SPELLHIT handler: credits 66383/66384 and casts 71495.
        if (target->IsAIEnabled)
            target->AI()->SpellHit(player, GetSpellInfo());

        std::list<GameObject*> barricades;
        player->GetGameObjectListWithEntryInGrid(barricades, GO_HORDE_BARRICADE, 40.0f);
        for (GameObject* barricade : barricades)
        {
            if (barricade->GetDistance(target) > 30.0f)
                continue;

            Position pos = barricade->GetPosition();
            barricade->SetRespawnTime(3600);
            barricade->Delete();

            player->SummonGameObject(GO_BARRICADE_BURNING, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
                pos.GetOrientation(), { }, 300000);
            break;
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_sully_flaregun::HandleAfterCast);
    }
};

void AddSC_unleash_hell()
{
    new npc_gyrocopter_turret();
    new npc_skyfire_gyrocopter();
    new npc_rell_right_tool();
    new quest_unleash_hell();
    new quest_right_tool_for_the_job();
    new player_unleash_hell_refresh();
    new spell_script<spell_skyfire_machine_gun>("spell_skyfire_machine_gun");
    new spell_script<spell_skyfire_torpedo>("spell_skyfire_torpedo");
    new spell_script<spell_sully_flaregun>("spell_sully_flaregun");
}
