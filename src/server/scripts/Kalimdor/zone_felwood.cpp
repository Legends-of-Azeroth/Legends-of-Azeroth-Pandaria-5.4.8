/*
* This file is part of the Pandaria 5.4.8 Project. See THANKS file for Copyright information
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

/* ScriptData
SDName: Felwood
SD%Complete: 95
SDComment: Quest support:
SDCategory: Felwood
EndScriptData */

/* ContentData
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "TemporarySummon.h"
#include "MotionMaster.h"
#include <set>

enum q28288
{
    NPC_JADEFIRE_IMP = 47369,
};

 // Terrifying Rainbow - 89620
class spell_terrifyng_rainbow : public SpellScript
{
    PrepareSpellScript(spell_terrifyng_rainbow);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([=](WorldObject* obj) { return obj->GetEntry() != NPC_JADEFIRE_IMP; });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_terrifyng_rainbow::FilterTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// http://www.wowhead.com/quest=27989/ruumbo-demands-honey
enum QuestRuumboDemandsHoney
{
    SPELL_SWIPE_HONEY        = 88254,
    SPELL_BEES_BEES          = 88425,

    ITEM_DEADWOOD_HONEY_GLOB = 62820,

    SAY_BEES                 = 0
};

struct npc_felwood_honey_bunny : public ScriptedAI
{
    npc_felwood_honey_bunny(Creature* creature) : ScriptedAI(creature) { }

    void SpellHit(Unit* caster, const SpellInfo* spell) override
    {
        if (spell->Id == SPELL_SWIPE_HONEY)
        {
            if (Player* player = caster->ToPlayer())
            {
                player->AddItem(ITEM_DEADWOOD_HONEY_GLOB, 1);
                if ((rand() % 10) < 4) // Random chance 40%
                {
                    me->AI()->Talk(SAY_BEES, player);
                    me->CastSpell(caster, SPELL_BEES_BEES, true);
                }
                me->DespawnOrUnsummon();
            }
        }
    }
};

enum q27995
{
    QUEST_DANCE_FOR_RUUMBO = 27995,
                           
    NPC_FERLI              = 47558,
    NPC_DRIZLE             = 47556,
    NPC_RUMBO_DANCE_CREDIT = 47555,
};

const Position fulborogsLeavePos[4] =
{
    { 3834.64f, -1338.99f, 205.77f, 0.81f }, // ferli
    { 3841.56f, -1290.68f, 210.03f, 4.95f },
    { 3847.89f, -1322.69f, 210.73f, 2.06f }, // spawn
    { 3852.09f, -1320.37f, 211.61f, 2.68f },
};

// Ferli 47558, Drizzle 47556
struct npc_feelwood_ferli_drizzle : public ScriptedAI
{
    npc_feelwood_ferli_drizzle(Creature* creature) : ScriptedAI(creature) { }

    TaskScheduler scheduler;
    bool hasDance;
    bool canAchieve;
    ObjectGuid ownerGUID;
    ObjectGuid ferliGUID;
    uint32 delay;

    void IsSummonedBy(Unit* summoner) override
    {
        me->ToTempSummon()->SetPrivateObjectOwner(summoner->GetGUID());
        ownerGUID = summoner->GetGUID();
        hasDance   = false;
        canAchieve = false;
        ferliGUID = ObjectGuid::Empty;

        // Ferli is controller
        if (me->GetEntry() == NPC_FERLI)
            return;

        uint32 delay = 1000;
        scheduler
            .Schedule(Milliseconds(delay), [this](TaskContext context)
        {
            Talk(0);
        });

        scheduler
            .Schedule(Milliseconds(delay += 3000), [this](TaskContext context)
        {
            if (Player* owner = ObjectAccessor::GetPlayer(*me, ownerGUID))
            {
                std::list<TempSummon*> fulborgs;
                owner->GetSummons(fulborgs, NPC_FERLI);

                if (!fulborgs.empty())
                {
                    fulborgs.front()->AI()->Talk(0);
                    ferliGUID = fulborgs.front()->GetGUID();
                }
            }
        });

        scheduler
            .Schedule(Milliseconds(delay += 2500), [this](TaskContext context)
        {
            Talk(1);
            canAchieve = true;

            if (Creature* ferli = ObjectAccessor::GetCreature(*me, ferliGUID))
                ferli->AI()->DoAction(0);
        });
    }

    void DoAction(int32 actionId) override
    {
        switch (actionId)
        {
            case 0:
                canAchieve = true;
                break;
            case 1:
                if (me->GetEntry() == NPC_DRIZLE)
                {
                    me->GetMotionMaster()->MovePoint(0, fulborogsLeavePos[1]);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
                else
                {
                    Talk(1);

                    scheduler
                        .Schedule(Milliseconds(delay += 2000), [this](TaskContext context)
                    {
                        me->GetMotionMaster()->MovePoint(0, fulborogsLeavePos[0]);
                        me->DespawnOrUnsummon(me->GetSplineDuration());
                    });
                }
                break;
        }
    }

    void ReceiveEmote(Player* player, uint32 uiTextEmote) override
    {
        if (uiTextEmote == TEXT_EMOTE_DANCE && !hasDance && canAchieve)
        {
            hasDance = true;
            player->KilledMonsterCredit(NPC_RUMBO_DANCE_CREDIT);

            std::list<TempSummon*> fulborgs;
            player->GetSummons(fulborgs, me->GetEntry() == NPC_FERLI ? NPC_DRIZLE : NPC_FERLI);

            if (!fulborgs.empty())
                fulborgs.front()->AI()->DoAction(1);

            DoAction(1);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
    }
};

// Totem of Ruumbo 206585
class go_totem_of_ruumbo : public GameObjectScript
{
    public:
        go_totem_of_ruumbo() : GameObjectScript("go_totem_of_ruumbo") { }

        bool OnQuestAccept(Player* player, GameObject* go, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_DANCE_FOR_RUUMBO)
            {
                player->SummonCreature(NPC_FERLI, fulborogsLeavePos[2], TEMPSUMMON_MANUAL_DESPAWN, Milliseconds(60 * IN_MILLISECONDS));
                player->SummonCreature(NPC_DRIZLE, fulborogsLeavePos[3], TEMPSUMMON_MANUAL_DESPAWN, Milliseconds(60 * IN_MILLISECONDS));
            }

            return true;
        }
};

/*######
## Squirrely Clean (28361)
######*/

enum SquirrelyClean
{
    SPELL_SQUIRREL_SCRUBBER_VEHICLE_AURA    = 90102,    // the spellclick: for 3 s the clicker is stunned and carries vehicle kit 1328
    SPELL_SQUIRREL_SCRUBBER_FORCECAST       = 90104,    // the clicker makes the squirrel cast Squirrel Gets Scrubbed 90103 (the ride, 3 s)

    EVENT_SQUIRREL_GRABBED                  = 1,
    EVENT_SQUIRREL_SCRUBBED                 = 2
};

// 48457 - Tainted Squirrel
// The player grabs it (90102, the spellclick of both TDBs), it rides in the player's hands (90104 -> 90103) and is scrubbed when both auras run out.
// The credit and the despawn at that moment are ours: no source has them. The credit does not depend on the ride.
struct npc_felwood_tainted_squirrel : public ScriptedAI
{
    npc_felwood_tainted_squirrel(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _events.Reset();
        _playerGUID.Clear();
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }

    void OnSpellClick(Unit* clicker, bool& result) override
    {
        Player* player = clicker->ToPlayer();
        if (!result || !player || _playerGUID)
            return;

        _playerGUID = player->GetGUID();
        me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        me->StopMoving();

        _events.ScheduleEvent(EVENT_SQUIRREL_GRABBED, Milliseconds(100));
        _events.ScheduleEvent(EVENT_SQUIRREL_SCRUBBED, Milliseconds(3500));
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID);

            switch (eventId)
            {
                case EVENT_SQUIRREL_GRABBED:
                    if (player && player->HasAura(SPELL_SQUIRREL_SCRUBBER_VEHICLE_AURA))
                        player->CastSpell(me, SPELL_SQUIRREL_SCRUBBER_FORCECAST, true);
                    break;
                case EVENT_SQUIRREL_SCRUBBED:
                    if (player)
                        player->KilledMonsterCredit(me->GetEntry());
                    me->DespawnOrUnsummon();
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _playerGUID;
};

/*######
## Nature and Nurture (28229), Buzzers for Baby (28219), Seeking Soil (28220), These Roots Were Made For Stompin' (28221),
## Singin' in the Sun (28222), The Last Protector (28224), Rejoining the Forest (28228): the protector that follows the player
######*/

enum IrontreeProtector
{
    QUEST_BUZZERS_FOR_BABY                  = 28219,
    QUEST_SEEKING_SOIL                      = 28220,
    QUEST_THESE_ROOTS                       = 28221,
    QUEST_SINGIN_IN_THE_SUN                 = 28222,
    QUEST_THE_LAST_PROTECTOR                = 28224,
    QUEST_REJOINING_THE_FOREST              = 28228,
    QUEST_NATURE_AND_NURTURE                = 28229,

    NPC_SEEDLING_PROTECTOR                  = 48032,
    NPC_SAPLING_PROTECTOR                   = 48042,
    NPC_FLOURISHING_PROTECTOR               = 48044,
    NPC_IRONTREE_SOIL_CREDIT                = 48164,
    NPC_SUNBEAM_CREDIT                      = 48200,

    GO_RICH_IRONTREE_SOIL                   = 206963,
    GO_SHAFT_OF_SUNLIGHT                    = 207063,

    SPELL_IRONTREE_WOODS_GUARDIAN_AURA      = 89362,    // reward spell of Nature and Nurture: a dummy on the player
    SPELL_RICH_SOIL                         = 89545,    // visual, the seedling on itself
    SPELL_BATHED_IN_LIGHT                   = 89590,    // visual, the sapling on itself

    POINT_PROTECTOR_SPOT                    = 1,
    POINT_PROTECTOR_ROOT                    = 2,

    EVENT_PROTECTOR_CHECK                   = 1,
    EVENT_PROTECTOR_AT_SPOT                 = 2,
    EVENT_PROTECTOR_FOLLOW                  = 3,
    EVENT_PROTECTOR_AT_ROOT                 = 4,
    EVENT_PROTECTOR_FAREWELL                = 5,

    ACTION_PROTECTOR_FOLLOW                 = 1,
    ACTION_PROTECTOR_TAKE_ROOT              = 2,

    TALK_FLOURISHING_THE_SPOT               = 0,
    TALK_FLOURISHING_FAREWELL               = 1
};

namespace
{
    uint32 const ProtectorEntries[] = { NPC_SEEDLING_PROTECTOR, NPC_SAPLING_PROTECTOR, NPC_FLOURISHING_PROTECTOR };

    // Where the dormant Flourishing Protector 48241 stands
    Position const ProtectorRootPos = { 6220.98f, -1152.32f, 382.445f, 1.18682f };

    // Left behind by a teleport or a fall: put back beside the player
    float const ProtectorLeash = 40.0f;

    // Both gameobjects are traps of size 5 whose own spells (89374, 89572) are not in the client data
    float const ProtectorSpotRange = 5.0f;

    // The stage the player's quests call for, 0 for none. Each stage ends when both of its quests are turned in (28219 and 28220, 28221 and
    // 28222: both of a pair have the same reward spell in the Cataclysm Classic TDB). A quest of a later stage already taken counts too.
    uint32 GetWantedProtector(Player const* player)
    {
        if (!player->IsQuestRewarded(QUEST_NATURE_AND_NURTURE) || player->IsQuestRewarded(QUEST_REJOINING_THE_FOREST))
            return 0;

        if ((player->IsQuestRewarded(QUEST_THESE_ROOTS) && player->IsQuestRewarded(QUEST_SINGIN_IN_THE_SUN))
            || player->GetQuestStatus(QUEST_THE_LAST_PROTECTOR) != QUEST_STATUS_NONE
            || player->GetQuestStatus(QUEST_REJOINING_THE_FOREST) != QUEST_STATUS_NONE)
            return NPC_FLOURISHING_PROTECTOR;

        if ((player->IsQuestRewarded(QUEST_BUZZERS_FOR_BABY) && player->IsQuestRewarded(QUEST_SEEKING_SOIL))
            || player->GetQuestStatus(QUEST_THESE_ROOTS) != QUEST_STATUS_NONE
            || player->GetQuestStatus(QUEST_SINGIN_IN_THE_SUN) != QUEST_STATUS_NONE)
            return NPC_SAPLING_PROTECTOR;

        return NPC_SEEDLING_PROTECTOR;
    }

    // Not one that is being removed, nor one that takes root (it has no npcflags any more)
    bool IsActiveProtector(TempSummon const* protector)
    {
        return !protector->IsDestroyedObject() && protector->GetUInt32Value(UNIT_FIELD_NPC_FLAGS) != 0;
    }

    void DismissProtector(TempSummon* protector)
    {
        protector->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
        protector->UnSummon();
    }

    // One protector of the wanted stage beside the player. Retail's summon spells (89338, 89356, 89357) have SummonProperties 2991, a critter in
    // the quest slot; this core gives a critter the player's battle pet slot and stats, so the protector is summoned without them.
    void UpdateProtector(Player* player)
    {
        if (!player->IsInWorld() || player->IsBeingTeleported())
            return;

        uint32 const wanted = GetWantedProtector(player);
        bool found = false;

        float x, y, z;
        player->GetClosePoint(x, y, z, player->GetObjectSize(), PET_FOLLOW_DIST, player->GetFollowAngle());

        for (uint32 entry : ProtectorEntries)
        {
            std::list<TempSummon*> protectors;
            player->GetSummons(protectors, entry);

            for (TempSummon* protector : protectors)
            {
                if (!IsActiveProtector(protector))
                    continue;

                bool const present = protector->IsInWorld() && protector->IsAlive() && protector->IsInMap(player);

                if (!found && present && entry == wanted)
                {
                    found = true;
                    if (!protector->IsWithinDist(player, ProtectorLeash) && player->IsAlive() && !player->IsInFlight())
                    {
                        protector->NearTeleportTo(x, y, z, player->GetOrientation());
                        protector->AI()->DoAction(ACTION_PROTECTOR_FOLLOW);
                    }
                    continue;
                }

                // It grows where it stands
                if (present && protector->IsWithinDist(player, ProtectorLeash))
                    protector->GetPosition(x, y, z);

                DismissProtector(protector);
            }
        }

        if (found || !wanted || !player->IsAlive() || player->IsInFlight())
            return;

        // The owner makes it keep up with the player's speed; its faction stays its own, as it gives quests
        if (TempSummon* protector = player->SummonCreature(wanted, x, y, z, player->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN))
            protector->SetOwnerGUID(player->GetGUID());
    }
}

// 48032 - Seedling Protector, 48042 - Sapling Protector, 48044 - Flourishing Protector
// The player's own (spell_felwood_irontree_woods_guardian_aura); a spawn without a summoner only gives its quests. They give and end their quests
// wherever the player is. The seedling drinks a Rich Irontree Soil it is led to and uses it up, the sapling basks in each Shaft of Sunlight once.
// Sourced: "Just run to each bit of soil and the seedling protector will do it's thing", "it will run around in circles kicking up dust", "it will
// use up the soil" (Wowhead comments on 28220); the visuals 89545 and 89590. Ours: the times, the circle's size, and that a shaft is not used up.
struct npc_felwood_irontree_protector : public ScriptedAI
{
    npc_felwood_irontree_protector(Creature* creature) : ScriptedAI(creature), _busy(false), _leaving(false) { }

    void IsSummonedBy(Unit* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGUID = player->GetGUID();
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        Follow(player);
        _events.ScheduleEvent(EVENT_PROTECTOR_CHECK, Milliseconds(250));
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void AttackStart(Unit* /*who*/) override { }
    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (!_playerGUID || _leaving)
            return;

        switch (action)
        {
            case ACTION_PROTECTOR_FOLLOW:
                _events.CancelEvent(EVENT_PROTECTOR_AT_SPOT);
                _events.CancelEvent(EVENT_PROTECTOR_FOLLOW);
                _busy = false;
                Follow(ObjectAccessor::GetPlayer(*me, _playerGUID));
                break;
            case ACTION_PROTECTOR_TAKE_ROOT:
                _leaving = true;
                _events.Reset();
                me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_PROTECTOR_ROOT, ProtectorRootPos);
                _events.ScheduleEvent(EVENT_PROTECTOR_AT_ROOT, Milliseconds(10000));
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_PROTECTOR_SPOT && _busy && !_leaving)
            _events.RescheduleEvent(EVENT_PROTECTOR_AT_SPOT, Milliseconds(1));
        else if (id == POINT_PROTECTOR_ROOT && _leaving)
            _events.RescheduleEvent(EVENT_PROTECTOR_AT_ROOT, Milliseconds(1));
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_playerGUID)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID);
            if (!player)
            {
                me->DespawnOrUnsummon();
                return;
            }

            switch (eventId)
            {
                case EVENT_PROTECTOR_CHECK:
                    if (!_busy)
                        FindSpot(player);
                    _events.ScheduleEvent(EVENT_PROTECTOR_CHECK, Milliseconds(250));
                    break;
                case EVENT_PROTECTOR_AT_SPOT:
                    UseSpot(player);
                    break;
                case EVENT_PROTECTOR_FOLLOW:
                    _busy = false;
                    Follow(player);
                    break;
                case EVENT_PROTECTOR_AT_ROOT:
                    me->SetFacingTo(ProtectorRootPos.GetOrientation());
                    Talk(TALK_FLOURISHING_THE_SPOT, player);
                    _events.ScheduleEvent(EVENT_PROTECTOR_FAREWELL, Milliseconds(4000));
                    break;
                case EVENT_PROTECTOR_FAREWELL:
                    Talk(TALK_FLOURISHING_FAREWELL, player);
                    me->DespawnOrUnsummon(4 * IN_MILLISECONDS);
                    break;
                default:
                    break;
            }
        }
    }

private:
    void Follow(Player* player)
    {
        if (!player)
            return;

        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, me->GetFollowAngle());
    }

    void FindSpot(Player* player)
    {
        uint32 spotEntry = 0;
        if (me->GetEntry() == NPC_SEEDLING_PROTECTOR && player->GetQuestStatus(QUEST_SEEKING_SOIL) == QUEST_STATUS_INCOMPLETE)
            spotEntry = GO_RICH_IRONTREE_SOIL;
        else if (me->GetEntry() == NPC_SAPLING_PROTECTOR && player->GetQuestStatus(QUEST_SINGIN_IN_THE_SUN) == QUEST_STATUS_INCOMPLETE)
            spotEntry = GO_SHAFT_OF_SUNLIGHT;

        if (!spotEntry)
            return;

        std::list<GameObject*> spots;
        me->GetGameObjectListWithEntryInGrid(spots, spotEntry, ProtectorSpotRange);

        for (GameObject* spot : spots)
        {
            if (!spot->isSpawned() || _basked.count(spot->GetGUID()))
                continue;

            _busy = true;
            _spotGUID = spot->GetGUID();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(POINT_PROTECTOR_SPOT, spot->GetPositionX(), spot->GetPositionY(), spot->GetPositionZ());
            _events.RescheduleEvent(EVENT_PROTECTOR_AT_SPOT, Milliseconds(3000));
            return;
        }
    }

    void UseSpot(Player* player)
    {
        _events.RescheduleEvent(EVENT_PROTECTOR_FOLLOW, Milliseconds(3000));

        GameObject* spot = ObjectAccessor::GetGameObject(*me, _spotGUID);
        if (!spot || !spot->isSpawned())
            return;

        if (spot->GetEntry() == GO_RICH_IRONTREE_SOIL)
        {
            DoCastSelf(SPELL_RICH_SOIL, true);
            player->KilledMonsterCredit(NPC_IRONTREE_SOIL_CREDIT);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveCirclePath(spot->GetPositionX(), spot->GetPositionY(), spot->GetPositionZ(), 1.5f, true, 8);
            spot->ForcedDespawn();
        }
        else
        {
            DoCastSelf(SPELL_BATHED_IN_LIGHT, true);
            player->KilledMonsterCredit(NPC_SUNBEAM_CREDIT);
            _basked.insert(spot->GetGUID());
        }
    }

    EventMap _events;
    ObjectGuid _playerGUID;
    ObjectGuid _spotGUID;
    std::set<ObjectGuid> _basked;
    bool _busy;
    bool _leaving;
};

// 89362 - Irontree Woods Guardian Aura
// Cast as Nature and Nurture is rewarded, and by spell_area whenever the player comes back to Irontree Woods, until Rejoining the Forest is
// rewarded: "as soon as I got back into the area, he showed up again" (Wowhead comments on 28220). It checks every 2 s for the protector (ours).
class spell_felwood_irontree_woods_guardian_aura : public AuraScript
{
    PrepareAuraScript(spell_felwood_irontree_woods_guardian_aura);

    void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        // At login a saved aura comes back before the player is in the world: the first periodic tick does it then
        if (Player* player = GetTarget()->ToPlayer())
            UpdateProtector(player);
    }

    void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        bool const takesRoot = player->IsInWorld() && player->IsQuestRewarded(QUEST_REJOINING_THE_FOREST);

        for (uint32 entry : ProtectorEntries)
        {
            std::list<TempSummon*> protectors;
            player->GetSummons(protectors, entry);

            for (TempSummon* protector : protectors)
            {
                if (!IsActiveProtector(protector))
                    continue;

                if (takesRoot && entry == NPC_FLOURISHING_PROTECTOR && protector->IsInWorld() && protector->IsAlive())
                    protector->AI()->DoAction(ACTION_PROTECTOR_TAKE_ROOT);
                else
                    DismissProtector(protector);
            }
        }
    }

    void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 2 * IN_MILLISECONDS;
    }

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Player* player = GetTarget()->ToPlayer())
            UpdateProtector(player);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_felwood_irontree_woods_guardian_aura::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_felwood_irontree_woods_guardian_aura::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_felwood_irontree_woods_guardian_aura::CalcPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_felwood_irontree_woods_guardian_aura::OnPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

// 28228 - Rejoining the Forest
// spell_area does not follow quest changes in this core: the aura goes, and the protector takes root, as the quest is rewarded. The other stages
// change with the aura's own check.
class quest_felwood_rejoining_the_forest : public QuestScript
{
public:
    quest_felwood_rejoining_the_forest() : QuestScript("quest_felwood_rejoining_the_forest") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_REWARDED || !player->IsInWorld())
            return;

        player->RemoveAurasDueToSpell(SPELL_IRONTREE_WOODS_GUARDIAN_AURA);
        player->UpdateAreaDependentAuras(player->GetAreaId());  // the dormant protector: quest invisibility detection
    }
};

/*######
## Feronas Sindweller's visions of Illidan: A Destiny of Flame and Sorrow (28218), The Skull of Gul'dan (28256), The Fall of Tichondrius (28257)
######*/

enum VisionsOfIllidan
{
    QUEST_A_DESTINY_OF_FLAME_AND_SORROW     = 28218,
    QUEST_THE_SKULL_OF_GULDAN               = 28256,
    QUEST_THE_FALL_OF_TICHONDRIUS           = 28257,

    NPC_VISION_ARTHAS                       = 47733,
    NPC_VISION_ILLIDAN                      = 47735,
    NPC_VISION_DOOMGUARD                    = 47795,
    NPC_VISION_FELHOUND                     = 47800,
    NPC_VISION_INFERNAL                     = 47802,
    NPC_VISION_SKULL_OF_GULDAN              = 47812,
    NPC_VISION_ILLIDAN_DEMON                = 47819,
    NPC_VISION_TICHONDRIUS                  = 47917,
    NPC_VISION_MALFURION                    = 48134,
    NPC_VISION_TYRANDE                      = 48135,

    SPELL_VISION_MOCKING_BLOW               = 21008,    // Illidan, both forms
    SPELL_VISION_CLEAVE                     = 85625,    // Illidan
    SPELL_VISION_ILLIDAN_TRANSFORM          = 88967,    // the model of 47819
    SPELL_VISION_DEATH_COIL                 = 79903,    // Arthas
    SPELL_VISION_HOWLING_BLAST              = 79896,
    SPELL_VISION_CARRION_SWARM              = 37624,    // Tichondrius
    SPELL_VISION_MIND_BLAST                 = 13860,

    DATA_VISION_QUEST                       = 1,

    ACTION_VISION_END                       = 1,        // Illidan: the quest was abandoned
    ACTION_VISION_FOE_BEATEN                = 2,        // Illidan: Arthas was brought down far enough
    ACTION_VISION_FOE_YIELD                 = 3,        // Arthas: stops fighting

    EVENT_VISION_STEP                       = 1,
    EVENT_VISION_WATCH                      = 2,
    EVENT_VISION_SPELL_1                    = 3,
    EVENT_VISION_SPELL_2                    = 4,

    POINT_VISION_SKULL                      = 1,
    POINT_VISION_LEAVE                      = 2,

    TALK_ILLIDAN_FREE                       = 0,
    TALK_ILLIDAN_REEK_OF_DEATH              = 1,
    TALK_ILLIDAN_LIKE_THIS_FOREVER          = 2,
    TALK_ILLIDAN_WHY                        = 3,
    TALK_ILLIDAN_THE_SKULL                  = 4,
    TALK_ILLIDAN_CORRUPT_NO_LONGER          = 5,
    TALK_ILLIDAN_POWER_SHOULD_BE_MINE       = 6,
    TALK_ILLIDAN_COMPLETE                   = 7,

    TALK_ARTHAS_ARE_YOU_CERTAIN             = 0,
    TALK_ARTHAS_EVENLY_MATCHED              = 1,
    TALK_ARTHAS_TICHONDRIUS                 = 2,
    TALK_ARTHAS_NO_LOVE                     = 3,

    TALK_DEMON_ILLIDAN_DREADLORD            = 0,
    TALK_DEMON_ILLIDAN_IT_IS_I              = 1,
    TALK_DEMON_ILLIDAN_DESTROYED            = 2,
    TALK_DEMON_ILLIDAN_SO_BE_IT             = 3,

    TALK_TICHONDRIUS_WHO_ARE_YOU            = 0,
    TALK_MALFURION_FOUL_DEMON               = 0,
    TALK_MALFURION_BEGONE                   = 1,
    TALK_TYRANDE_HOW_COULD_YOU              = 0
};

namespace
{
    // The former static spawns of the visions' creatures at Sindweller's Rise; the demons' are the first points of their former paths
    Position const VisionIllidanPos         = { 6435.91f, -946.681f, 423.232f, 3.08923f };
    Position const VisionIllidanSkullPos    = { 6435.84f, -947.493f, 423.232f, 0.994838f };     // facing the skull, and Tichondrius
    Position const VisionArthasPos          = { 6444.12f, -946.594f, 423.232f, 3.15905f };
    Position const VisionSkullPos           = { 6445.14f, -934.521f, 423.232f, 4.04916f };
    Position const VisionTichondriusPos     = { 6441.37f, -938.175f, 423.232f, 4.11898f };
    Position const VisionMalfurionPos       = { 6427.09f, -955.266f, 423.232f, 0.837758f };
    Position const VisionTyrandePos         = { 6431.17f, -958.717f, 423.232f, 0.907571f };

    // Ours: two yards before the skull, from where Illidan stands
    Position const VisionAtSkullPos         = { 6443.97f, -936.15f, 423.232f, 0.947f };

    struct VisionDemon
    {
        uint8 wave;
        uint32 entry;
        Position pos;
    };

    uint8 const VisionDemonWaves = 3;

    VisionDemon const VisionDemons[] =
    {
        { 0, NPC_VISION_FELHOUND,  { 6451.60f, -944.399f, 423.175f, 3.2927f  } },
        { 0, NPC_VISION_FELHOUND,  { 6436.00f, -931.703f, 423.225f, 4.75412f } },
        { 0, NPC_VISION_FELHOUND,  { 6444.08f, -937.203f, 423.175f, 4.02993f } },
        { 1, NPC_VISION_INFERNAL,  { 6441.52f, -932.726f, 423.175f, 4.37452f } },
        { 1, NPC_VISION_INFERNAL,  { 6448.97f, -937.853f, 423.175f, 3.74957f } },
        { 2, NPC_VISION_DOOMGUARD, { 6451.44f, -936.812f, 423.175f, 3.72063f } },
        { 2, NPC_VISION_DOOMGUARD, { 6439.44f, -930.189f, 423.225f, 4.54687f } }
    };

    uint32 const VisionIllidanEntries[] = { NPC_VISION_ILLIDAN, NPC_VISION_ILLIDAN_DEMON };

    // A player who goes further away than this has left the vision
    float const VisionRange = 90.0f;

    // Arthas stops the duel here
    int32 const VisionArthasYieldPct = 20;

    void EndVisions(Player* player)
    {
        for (uint32 entry : VisionIllidanEntries)
        {
            std::list<TempSummon*> illidans;
            player->GetSummons(illidans, entry);

            for (TempSummon* illidan : illidans)
                if (!illidan->IsDestroyedObject() && illidan->IsAIEnabled)
                    illidan->AI()->DoAction(ACTION_VISION_END);
        }
    }

    void StartVision(Player* player, uint32 questId)
    {
        if (!player->IsInWorld() || player->GetMapId() != 1 || !player->IsWithinDist3d(&VisionIllidanPos, VisionRange))
            return;

        uint32 const entry = questId == QUEST_THE_FALL_OF_TICHONDRIUS ? NPC_VISION_ILLIDAN_DEMON : NPC_VISION_ILLIDAN;
        Position const& pos = questId == QUEST_A_DESTINY_OF_FLAME_AND_SORROW ? VisionIllidanPos : VisionIllidanSkullPos;

        if (TempSummon* illidan = player->SummonCreature(entry, pos, TEMPSUMMON_MANUAL_DESPAWN, Milliseconds(0), 0, player->GetGUID()))
            illidan->AI()->SetData(DATA_VISION_QUEST, questId);
    }
}

// 47733 - Arthas, 47917 - Tichondrius
// They fight Illidan, and the player who helps him. Summoned by Illidan, who directs the vision. Arthas yields, Tichondrius dies.
struct npc_felwood_vision_foe : public ScriptedAI
{
    npc_felwood_vision_foe(Creature* creature) : ScriptedAI(creature), _yielded(false) { }

    void IsSummonedBy(Unit* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }       // Illidan's watch makes it fight again

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        _events.RescheduleEvent(EVENT_VISION_SPELL_1, Milliseconds(5000));
        _events.RescheduleEvent(EVENT_VISION_SPELL_2, Milliseconds(10000));
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_VISION_FOE_YIELD)
            return;

        _yielded = true;
        _events.Reset();
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (me->GetEntry() != NPC_VISION_ARTHAS)
            return;

        if (!_yielded && me->HealthBelowPctDamaged(VisionArthasYieldPct, damage))
        {
            _yielded = true;
            if (TempSummon* arthas = me->ToTempSummon())
                if (Creature* illidan = arthas->GetSummonerCreatureBase())
                    if (illidan->IsAIEnabled)
                        illidan->AI()->DoAction(ACTION_VISION_FOE_BEATEN);
        }

        if (_yielded && damage >= me->GetHealth())
            damage = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_yielded || me->HasReactState(REACT_PASSIVE) || !UpdateVictim())
            return;

        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        bool const arthas = me->GetEntry() == NPC_VISION_ARTHAS;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_VISION_SPELL_1:
                    DoCastVictim(arthas ? SPELL_VISION_DEATH_COIL : SPELL_VISION_MIND_BLAST);
                    _events.ScheduleEvent(EVENT_VISION_SPELL_1, Milliseconds(10000));
                    break;
                case EVENT_VISION_SPELL_2:
                    DoCastVictim(arthas ? SPELL_VISION_HOWLING_BLAST : SPELL_VISION_CARRION_SWARM);
                    _events.ScheduleEvent(EVENT_VISION_SPELL_2, Milliseconds(16000));
                    break;
                default:
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap _events;
    bool _yielded;
};

// 47735 - Illidan Stormrage, 47819 - Illidan Stormrage (after the skull)
// Each player who takes one of the three quests gets an own vision, seen by that player and the group. Illidan directs it.
// Sourced: the lines and their order, the three waves of demons, that the player can help, that the quest fails if Illidan dies and completes
// after the last lines (Wowhead comments on 28218, 28256 and 28257); that it may be won without help (a comment of 2012 on 28218); who stands where
// and the waves (the former static spawns and their paths); the spells (creature_template and the Wowhead ability lists).
// Ours: all times, Arthas' yield at 20%, that the vision's own creatures only do half damage to Illidan (so that he does not lose by himself), and
// that leaving fails the quest.
struct npc_felwood_vision_illidan : public ScriptedAI
{
    npc_felwood_vision_illidan(Creature* creature) : ScriptedAI(creature), _summons(creature), _questId(0), _step(0), _wave(0), _fighting(false), _ended(false) { }

    void IsSummonedBy(Unit* summoner) override
    {
        _playerGUID = summoner->GetGUID();
        me->SetReactState(REACT_PASSIVE);
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type != DATA_VISION_QUEST || _questId)
            return;

        _questId = data;

        switch (_questId)
        {
            case QUEST_A_DESTINY_OF_FLAME_AND_SORROW:
                SummonActor(NPC_VISION_ARTHAS, VisionArthasPos);
                break;
            case QUEST_THE_SKULL_OF_GULDAN:
                SummonActor(NPC_VISION_SKULL_OF_GULDAN, VisionSkullPos);
                break;
            case QUEST_THE_FALL_OF_TICHONDRIUS:
                SummonActor(NPC_VISION_TICHONDRIUS, VisionTichondriusPos);
                break;
            default:
                break;
        }

        _events.ScheduleEvent(EVENT_VISION_STEP, Milliseconds(2000));
        _events.ScheduleEvent(EVENT_VISION_WATCH, Milliseconds(1000));
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    // Also when the player logs out or changes the map
    void Unsummoned() override
    {
        _ended = true;
        _summons.DespawnAll();
    }

    void DoAction(int32 action) override
    {
        if (_ended)
            return;

        switch (action)
        {
            case ACTION_VISION_END:
                End();
                break;
            case ACTION_VISION_FOE_BEATEN:
                FoesBeaten();
                break;
            default:
                break;
        }
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }
    void EnterEvadeMode(EvadeReason /*why*/) override { }       // his watch makes him fight again

    void DamageTaken(Unit* attacker, uint32& damage) override
    {
        if (attacker && attacker->GetPrivateObjectOwner() == _playerGUID)
            damage /= 2;
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_ended)
            return;

        _ended = true;
        _summons.DespawnAll();
        me->DespawnOrUnsummon(3 * IN_MILLISECONDS);
        Fail();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_questId || _ended)
            return;

        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_VISION_STEP:
                {
                    uint8 const step = _step++;
                    if (uint32 delay = Step(step))
                        _events.RescheduleEvent(EVENT_VISION_STEP, Milliseconds(delay));
                    break;
                }
                case EVENT_VISION_WATCH:
                    _events.ScheduleEvent(EVENT_VISION_WATCH, Milliseconds(1000));
                    Watch();
                    break;
                case EVENT_VISION_SPELL_1:
                    if (_fighting && me->GetVictim())
                        DoCastVictim(SPELL_VISION_MOCKING_BLOW);
                    _events.ScheduleEvent(EVENT_VISION_SPELL_1, Milliseconds(12000));
                    break;
                case EVENT_VISION_SPELL_2:
                    if (_fighting && me->GetVictim())
                        DoCastVictim(SPELL_VISION_CLEAVE);
                    _events.ScheduleEvent(EVENT_VISION_SPELL_2, Milliseconds(8000));
                    break;
                default:
                    break;
            }

            if (_ended)
                return;
        }

        if (_fighting && UpdateVictim())
            DoMeleeAttackIfReady();
    }

private:
    Player* GetVisionPlayer() const
    {
        return ObjectAccessor::GetPlayer(*me, _playerGUID);
    }

    static bool IsFoeEntry(uint32 entry)
    {
        switch (entry)
        {
            case NPC_VISION_ARTHAS:
            case NPC_VISION_TICHONDRIUS:
            case NPC_VISION_DOOMGUARD:
            case NPC_VISION_FELHOUND:
            case NPC_VISION_INFERNAL:
                return true;
            default:
                return false;
        }
    }

    Creature* SummonActor(uint32 entry, Position const& pos)
    {
        if (IsFoeEntry(entry))
            return me->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, Milliseconds(5000), 0, _playerGUID);

        return me->SummonCreature(entry, pos, TEMPSUMMON_MANUAL_DESPAWN, Milliseconds(0), 0, _playerGUID);
    }

    Creature* GetActor(uint32 entry) const
    {
        for (ObjectGuid const& guid : _summons)
            if (Creature* actor = ObjectAccessor::GetCreature(*me, guid))
                if (actor->GetEntry() == entry)
                    return actor;

        return nullptr;
    }

    void ActorTalk(uint32 entry, uint8 group)
    {
        if (Creature* actor = GetActor(entry))
            actor->AI()->Talk(group, GetVisionPlayer());
    }

    void FaceActor(uint32 entry)
    {
        if (Creature* actor = GetActor(entry))
            me->SetFacingToObject(actor);
    }

    void StartFight()
    {
        _fighting = true;
        me->SetReactState(REACT_AGGRESSIVE);
        _events.RescheduleEvent(EVENT_VISION_SPELL_1, Milliseconds(5000));
        if (me->GetEntry() == NPC_VISION_ILLIDAN)
            _events.RescheduleEvent(EVENT_VISION_SPELL_2, Milliseconds(3000));
        KeepFighting();
    }

    void StopFight()
    {
        _fighting = false;
        _events.CancelEvent(EVENT_VISION_SPELL_1);
        _events.CancelEvent(EVENT_VISION_SPELL_2);
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();

        if (Creature* arthas = GetActor(NPC_VISION_ARTHAS))
        {
            arthas->AI()->DoAction(ACTION_VISION_FOE_YIELD);
            arthas->SetFacingToObject(me);
            me->SetFacingToObject(arthas);
        }
    }

    // Makes everybody fight who does not, and returns how many foes are left
    uint32 KeepFighting()
    {
        uint32 foes = 0;

        for (ObjectGuid const& guid : _summons)
        {
            Creature* foe = ObjectAccessor::GetCreature(*me, guid);
            if (!foe || !foe->IsAlive() || !IsFoeEntry(foe->GetEntry()))
                continue;

            ++foes;

            if (!foe->GetVictim())
            {
                foe->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                foe->SetReactState(REACT_AGGRESSIVE);
                foe->AI()->AttackStart(me);
                AddThreat(me, 10.0f, foe);
            }

            if (!me->GetVictim())
                AttackStart(foe);

            AddThreat(foe, 1.0f);
        }

        return foes;
    }

    void FoesBeaten()
    {
        if (!_fighting)
            return;

        _fighting = false;
        _events.RescheduleEvent(EVENT_VISION_STEP, Milliseconds(100));
    }

    void Watch()
    {
        Player* player = GetVisionPlayer();
        if (!player || !player->IsWithinDist3d(&VisionIllidanPos, VisionRange))
        {
            End();
            Fail();
            return;
        }

        if (_fighting && !KeepFighting())
            FoesBeaten();
    }

    void SummonWave()
    {
        for (VisionDemon const& demon : VisionDemons)
            if (demon.wave == _wave)
                SummonActor(demon.entry, demon.pos);

        ++_wave;
        StartFight();
    }

    void Complete()
    {
        if (Player* player = GetVisionPlayer())
            player->AreaExploredOrEventHappens(_questId);
    }

    void Fail()
    {
        if (Player* player = GetVisionPlayer())
            if (player->GetQuestStatus(_questId) == QUEST_STATUS_INCOMPLETE)
                player->FailQuest(_questId);
    }

    void End()
    {
        _ended = true;
        _summons.DespawnAll();
        me->DespawnOrUnsummon();
    }

    // Each step returns the time until the next one, 0 if a fight comes first or the vision is over
    uint32 Step(uint8 step)
    {
        switch (_questId)
        {
            case QUEST_A_DESTINY_OF_FLAME_AND_SORROW:
                return StepArthas(step);
            case QUEST_THE_SKULL_OF_GULDAN:
                return StepSkull(step);
            case QUEST_THE_FALL_OF_TICHONDRIUS:
                return StepTichondrius(step);
            default:
                return 0;
        }
    }

    uint32 StepArthas(uint8 step)
    {
        switch (step)
        {
            case 0:
                Talk(TALK_ILLIDAN_FREE, GetVisionPlayer());
                return 9000;
            case 1:
                ActorTalk(NPC_VISION_ARTHAS, TALK_ARTHAS_ARE_YOU_CERTAIN);
                return 5000;
            case 2:
                FaceActor(NPC_VISION_ARTHAS);
                Talk(TALK_ILLIDAN_REEK_OF_DEATH, GetVisionPlayer());
                return 5000;
            case 3:
                ActorTalk(NPC_VISION_ARTHAS, TALK_ARTHAS_EVENLY_MATCHED);
                return 4000;
            case 4:
                StartFight();
                return 0;
            case 5:
                StopFight();
                return 2000;
            case 6:
                Talk(TALK_ILLIDAN_LIKE_THIS_FOREVER, GetVisionPlayer());
                return 5000;
            case 7:
                ActorTalk(NPC_VISION_ARTHAS, TALK_ARTHAS_TICHONDRIUS);
                return 11000;
            case 8:
                Talk(TALK_ILLIDAN_WHY, GetVisionPlayer());
                return 5000;
            case 9:
                ActorTalk(NPC_VISION_ARTHAS, TALK_ARTHAS_NO_LOVE);
                return 7000;
            case 10:
                Complete();
                return 4000;
            default:
                End();
                return 0;
        }
    }

    uint32 StepSkull(uint8 step)
    {
        switch (step)
        {
            case 0:
                Talk(TALK_ILLIDAN_THE_SKULL, GetVisionPlayer());
                return 6000;
            case 1:
                SummonWave();
                return 0;
            case 2:
                // The next wave, after a pause
                if (_wave < VisionDemonWaves)
                {
                    _step = 1;
                    return 2000;
                }
                StopFight();
                me->GetMotionMaster()->MovePoint(POINT_VISION_SKULL, VisionAtSkullPos);
                return 5000;
            case 3:
                FaceActor(NPC_VISION_SKULL_OF_GULDAN);
                Talk(TALK_ILLIDAN_CORRUPT_NO_LONGER, GetVisionPlayer());
                return 9000;
            case 4:
                Talk(TALK_ILLIDAN_POWER_SHOULD_BE_MINE, GetVisionPlayer());
                return 4000;
            case 5:
                DoCastSelf(SPELL_VISION_ILLIDAN_TRANSFORM, true);
                _summons.DespawnEntry(NPC_VISION_SKULL_OF_GULDAN);
                return 2000;
            case 6:
                Talk(TALK_ILLIDAN_COMPLETE, GetVisionPlayer());
                Complete();
                return 6000;
            default:
                End();
                return 0;
        }
    }

    uint32 StepTichondrius(uint8 step)
    {
        switch (step)
        {
            case 0:
                ActorTalk(NPC_VISION_TICHONDRIUS, TALK_TICHONDRIUS_WHO_ARE_YOU);
                return 4000;
            case 1:
                Talk(TALK_DEMON_ILLIDAN_DREADLORD, GetVisionPlayer());
                return 4000;
            case 2:
                StartFight();
                return 0;
            case 3:
                StopFight();
                return 3000;
            case 4:
                SummonActor(NPC_VISION_MALFURION, VisionMalfurionPos);
                SummonActor(NPC_VISION_TYRANDE, VisionTyrandePos);
                return 2000;
            case 5:
                ActorTalk(NPC_VISION_MALFURION, TALK_MALFURION_FOUL_DEMON);
                return 5000;
            case 6:
                FaceActor(NPC_VISION_MALFURION);
                Talk(TALK_DEMON_ILLIDAN_IT_IS_I, GetVisionPlayer());
                return 5000;
            case 7:
                ActorTalk(NPC_VISION_TYRANDE, TALK_TYRANDE_HOW_COULD_YOU);
                return 4000;
            case 8:
                Talk(TALK_DEMON_ILLIDAN_DESTROYED, GetVisionPlayer());
                return 6000;
            case 9:
                ActorTalk(NPC_VISION_MALFURION, TALK_MALFURION_BEGONE);
                return 8000;
            case 10:
                Talk(TALK_DEMON_ILLIDAN_SO_BE_IT, GetVisionPlayer());
                Complete();
                return 3000;
            case 11:
                me->GetMotionMaster()->MovePoint(POINT_VISION_LEAVE, VisionSkullPos);
                return 4000;
            default:
                End();
                return 0;
        }
    }

    EventMap _events;
    SummonList _summons;
    ObjectGuid _playerGUID;
    uint32 _questId;
    uint8 _step;
    uint8 _wave;
    bool _fighting;
    bool _ended;
};

// 28218 - A Destiny of Flame and Sorrow, 28256 - The Skull of Gul'dan, 28257 - The Fall of Tichondrius
// The vision starts as the quest is taken. A failed quest, or one whose vision was cut short by a logout, is abandoned and taken again.
class quest_felwood_visions_of_illidan : public QuestScript
{
public:
    quest_felwood_visions_of_illidan() : QuestScript("quest_felwood_visions_of_illidan") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_NONE && newStatus != QUEST_STATUS_INCOMPLETE)
            return;

        EndVisions(player);

        if (newStatus == QUEST_STATUS_INCOMPLETE)
            StartVision(player, quest->GetQuestId());
    }
};

void AddSC_felwood()
{
    new spell_script<spell_terrifyng_rainbow>("spell_terrifyng_rainbow");
    new creature_script<npc_felwood_honey_bunny>("npc_felwood_honey_bunny");
    new creature_script<npc_feelwood_ferli_drizzle>("npc_feelwood_ferli_drizzle");
    new go_totem_of_ruumbo();
    new creature_script<npc_felwood_tainted_squirrel>("npc_felwood_tainted_squirrel");
    new creature_script<npc_felwood_irontree_protector>("npc_felwood_irontree_protector");
    new aura_script<spell_felwood_irontree_woods_guardian_aura>("spell_felwood_irontree_woods_guardian_aura");
    new quest_felwood_rejoining_the_forest();
    new creature_script<npc_felwood_vision_foe>("npc_felwood_vision_foe");
    new creature_script<npc_felwood_vision_illidan>("npc_felwood_vision_illidan");
    new quest_felwood_visions_of_illidan();
}
