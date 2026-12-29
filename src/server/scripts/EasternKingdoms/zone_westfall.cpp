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

/* ScriptData
SDName: Westfall
SD%Complete: 0
SDComment:
SDCategory: Westfall
EndScriptData */

/* ContentData
EndContentData */

#include "TemporarySummon.h"
#include <array>

namespace
{
    // Creatures
    static constexpr uint32 LousPartingThoughtsTrigger = 42562;
    static constexpr uint32 Thug = 42387;
    static constexpr uint32 SmallTimeHustler = 42390;

    // Quests
    static constexpr uint32 LousPartingThoughts = 26232;

    // Spells
    static constexpr uint32 HoboInformation = 79184;

    // Events
    namespace LousPartingThoughtsEvents
    {
        static constexpr uint32 SummonThugs = 1;
        static constexpr uint32 ThugSay0 = 2;
        static constexpr uint32 ThugSay1 = 3;
        static constexpr uint32 ThugSay2 = 4;
        static constexpr uint32 ThugSay3 = 5;
        static constexpr uint32 ThugSay4 = 6;
        static constexpr uint32 ThugSay5 = 7;
        static constexpr uint32 ThugSay6 = 8;
        static constexpr uint32 ThugCredit = 9;
        static constexpr uint32 ThugShoot1 = 10;
        static constexpr uint32 ThugShoot2 = 11;
        static constexpr uint32 ThugScream = 12;
        static constexpr uint32 ThugWarning = 13;
        static constexpr uint32 HustlerSay0 = 14;
        static constexpr uint32 HustlerSay1 = 15;
        static constexpr uint32 HustlerEventReset = 16;
    }

    // Data
    static constexpr uint32 DataThugDeath = 1;
    static constexpr uint32 DataThugEvade = 2;

    // Text
    namespace ThugText
    {
        static constexpr uint32 ThugSay0 = 0;
        static constexpr uint32 ThugSay1 = 1;
        static constexpr uint32 ThugSay2 = 2;
        static constexpr uint32 ThugSay3 = 3;
        static constexpr uint32 ThugSay4 = 4;
        static constexpr uint32 ThugSay5 = 5;
        static constexpr uint32 ThugSay6 = 6;
        static constexpr uint32 SayWarning = 0;
    }

    namespace SmallTimeHustlerText
    {
        static constexpr uint32 HustlerSay0 = 0;
        static constexpr uint32 HustlerSay1 = 1;
    }

    // Sounds
    static constexpr uint32 SoundShooting = 15071;
    static constexpr uint32 SoundScream = 17852;
}

Position const ThugPos[4] =
{
    { -9859.36f, 1332.42f, 41.9859f, 2.49582f  },
    { -9862.52f, 1332.08f, 41.9859f, 0.855211f },
    { -9863.49f, 1335.49f, 41.9859f, 5.63741f  },
    { -9860.43f, 1335.46f, 41.9859f, 4.11898f  },
};

// Wake Harvest Golem 79436
class spell_westfall_wake_harvest_golem : public SpellScript
{
    PrepareSpellScript(spell_westfall_wake_harvest_golem);

    void HandleHit(SpellEffIndex effIndex)
    {
        if (Player* caster = GetCaster()->ToPlayer())
            caster->KilledMonsterCredit(GetSpellInfo()->Effects[EFFECT_1].MiscValue);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_westfall_wake_harvest_golem::HandleHit, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// Quest 26228 - Livin' the Life
// The credit spell removes the player from Lou's house vehicle. Without this
// script the event can finish while leaving the player attached to the house.
class spell_westfall_quest_credit_jangolode_event : public SpellScript
{
    PrepareSpellScript(spell_westfall_quest_credit_jangolode_event);

    void HandleScriptEffect(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            target->ExitVehicle();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_westfall_quest_credit_jangolode_event::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 5988 - Areatrigger: triggers the thug event when player enters area
class at_westfall_two_shoed_lou_thugs : public AreaTriggerScript
{
public:
    at_westfall_two_shoed_lou_thugs() : AreaTriggerScript("at_westfall_two_shoed_lou_thugs") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*at*/) override
    {
        if (player->IsAlive())
            if (player->GetQuestStatus(LousPartingThoughts) == QUEST_STATUS_INCOMPLETE)
                if (Creature* trigger = player->FindNearestCreature(LousPartingThoughtsTrigger, 50.0f, true))
                    trigger->AI()->SetGUID(player->GetGUID(), 0);

        return true;
    }
};

// 42387 - Westfall Thug
struct npc_westfall_thug : public ScriptedAI
{
    npc_westfall_thug(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (TempSummon* summon = me->ToTempSummon())
            if (Creature* summoner = summon->GetSummonerCreatureBase())
                summoner->AI()->SetData(0, DataThugEvade);

        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*who*/) override
    {
        if (TempSummon* summon = me->ToTempSummon())
            if (Creature* summoner = summon->GetSummonerCreatureBase())
                summoner->AI()->SetData(0, DataThugDeath);
    }
};

// 42562 - Lous Parting Thoughts Trigger
struct npc_westfall_lous_parting_thoughts_trigger : public ScriptedAI
{
    npc_westfall_lous_parting_thoughts_trigger(Creature* creature) : ScriptedAI(creature), _events(), _eventInvokerGUID(), _summonGUIDs(), _thugDeathCount(0) { }

    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        if (!_eventInvokerGUID.IsEmpty())
            return;

        _eventInvokerGUID = guid;
        _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay0, 0ms);
    }

    void SetData(uint32 /*type*/, uint32 data) override
    {
        if (data == DataThugDeath)
        {
            _thugDeathCount++;

            if (_thugDeathCount >= 4)
            {
                _events.ScheduleEvent(LousPartingThoughtsEvents::ThugCredit, 0ms);
                _events.ScheduleEvent(LousPartingThoughtsEvents::SummonThugs, 60s);
            }
        }
        else if (data == DataThugEvade)
        {
            _events.ScheduleEvent(LousPartingThoughtsEvents::SummonThugs, 60s);
        }
    }

    void JustAppeared() override
    {
        _events.ScheduleEvent(LousPartingThoughtsEvents::SummonThugs, 0ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            Player* invoker = ObjectAccessor::GetPlayer(*me, _eventInvokerGUID);

            switch (eventId)
            {
                case LousPartingThoughtsEvents::SummonThugs:
                    for (uint8 i = 0; i < 4; i++)
                    {
                        if (Creature* thug = me->SummonCreature(Thug, ThugPos[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, Milliseconds(60000)))
                        {
                            thug->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
                            _summonGUIDs[i] = thug->GetGUID();
                        }
                    }
                    _eventInvokerGUID = ObjectGuid::Empty;
                    _thugDeathCount = 0;
                    break;
                case LousPartingThoughtsEvents::ThugSay0:
                {
                    Creature* thug1 = ObjectAccessor::GetCreature(*me, _summonGUIDs[0]);
                    if (invoker && thug1)
                        thug1->AI()->Talk(ThugText::ThugSay0, invoker);
                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay1, 5s);
                    break;
                }
                case LousPartingThoughtsEvents::ThugSay1:
                {
                    Creature* thug2 = ObjectAccessor::GetCreature(*me, _summonGUIDs[1]);
                    if (invoker && thug2)
                        thug2->AI()->Talk(ThugText::ThugSay1, invoker);
                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay2, 5s);
                    break;
                }
                case LousPartingThoughtsEvents::ThugSay2:
                {
                    Creature* thug2 = ObjectAccessor::GetCreature(*me, _summonGUIDs[1]);
                    if (invoker && thug2)
                        thug2->AI()->Talk(ThugText::ThugSay2, invoker);
                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay3, Milliseconds(8500));
                    break;
                }
                case LousPartingThoughtsEvents::ThugSay3:
                {
                    Creature* thug3 = ObjectAccessor::GetCreature(*me, _summonGUIDs[2]);
                    if (invoker && thug3)
                        thug3->AI()->Talk(ThugText::ThugSay3, invoker);
                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay4, 5s);
                    break;
                }
                case LousPartingThoughtsEvents::ThugSay4:
                {
                    Creature* thug1 = ObjectAccessor::GetCreature(*me, _summonGUIDs[0]);
                    if (invoker && thug1)
                    {
                        thug1->AI()->Talk(ThugText::ThugSay4, invoker);

                        for (ObjectGuid const& guid : _summonGUIDs)
                            if (Creature* thug = ObjectAccessor::GetCreature(*me, guid))
                                thug->SetFacingToObject(invoker);
                    }

                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay5, Milliseconds(8500));
                    break;
                }
                case LousPartingThoughtsEvents::ThugSay5:
                {
                    Creature* thug1 = ObjectAccessor::GetCreature(*me, _summonGUIDs[0]);
                    if (invoker && thug1)
                        thug1->AI()->Talk(ThugText::ThugSay5, invoker);

                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugSay6, 5s);
                    break;
                }
                case LousPartingThoughtsEvents::ThugSay6:
                {
                    Creature* thug1 = ObjectAccessor::GetCreature(*me, _summonGUIDs[0]);
                    if (invoker && thug1)
                    {
                        thug1->AI()->Talk(ThugText::ThugSay6, invoker);

                        for (ObjectGuid const& guid : _summonGUIDs)
                            if (Creature* thug = ObjectAccessor::GetCreature(*me, guid))
                            {
                                thug->RemoveUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
                                thug->AI()->AttackStart(invoker);
                            }
                    }
                    break;
                }
                case LousPartingThoughtsEvents::ThugCredit:
                {
                    if (invoker)
                        invoker->CastSpell(invoker, HoboInformation, TRIGGERED_FULL_MASK);
                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugShoot1, Milliseconds(1500));
                    break;
                }
                case LousPartingThoughtsEvents::ThugShoot1:
                {
                    if (invoker)
                        me->PlayDistanceSound(SoundShooting, invoker);

                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugShoot2, Milliseconds(1200));
                    break;
                }
                case LousPartingThoughtsEvents::ThugShoot2:
                {
                    if (invoker)
                        me->PlayDistanceSound(SoundShooting, invoker);

                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugScream, Milliseconds(1200));
                    break;
                }
                case LousPartingThoughtsEvents::ThugScream:
                {
                    if (invoker)
                        me->PlayDistanceSound(SoundScream, invoker);

                    _events.ScheduleEvent(LousPartingThoughtsEvents::ThugWarning, Milliseconds(2500));
                    break;
                }
                case LousPartingThoughtsEvents::ThugWarning:
                {
                    if (invoker)
                        Talk(ThugText::SayWarning, invoker);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _eventInvokerGUID;
    std::array<ObjectGuid, 4> _summonGUIDs;
    uint32 _thugDeathCount;
};

// 5987 - Areatrigger: triggers the hustler dialogue
class at_westfall_small_time_hustler : public AreaTriggerScript
{
public:
    at_westfall_small_time_hustler() : AreaTriggerScript("at_westfall_small_time_hustler") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*at*/) override
    {
        if (player->IsAlive())
            if (Creature* hustler = player->FindNearestCreature(SmallTimeHustler, 10.0f, true))
                hustler->AI()->SetGUID(player->GetGUID(), 0);

        return true;
    }
};

// 42390 - Small Time Hustler
struct npc_westfall_small_time_hustler : public ScriptedAI
{
    npc_westfall_small_time_hustler(Creature* creature) : ScriptedAI(creature), _events(), _eventInvokerGUID() { }

    void SetGUID(ObjectGuid guid, int32 /*id*/) override
    {
        if (!_eventInvokerGUID.IsEmpty())
            return;

        _eventInvokerGUID = guid;
        _events.ScheduleEvent(LousPartingThoughtsEvents::HustlerSay0, 0ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            Player* invoker = ObjectAccessor::GetPlayer(*me, _eventInvokerGUID);

            switch (eventId)
            {
                case LousPartingThoughtsEvents::HustlerSay0:
                {
                    if (invoker)
                    {
                        me->SetFacingToObject(invoker);
                        Talk(SmallTimeHustlerText::HustlerSay0, invoker);
                        _events.ScheduleEvent(LousPartingThoughtsEvents::HustlerSay1, 4s);
                    }
                    break;
                }
                case LousPartingThoughtsEvents::HustlerSay1:
                {
                    if (invoker)
                    {
                        Talk(SmallTimeHustlerText::HustlerSay1, invoker);
                        _events.ScheduleEvent(LousPartingThoughtsEvents::HustlerEventReset, 60s);
                    }
                    break;
                }
                case LousPartingThoughtsEvents::HustlerEventReset:
                {
                    _eventInvokerGUID = ObjectGuid::Empty;
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
    ObjectGuid _eventInvokerGUID;
};

void AddSC_westfall()
{
    // Spells
    RegisterSpellScript(spell_westfall_wake_harvest_golem);
    RegisterSpellScript(spell_westfall_quest_credit_jangolode_event);

    // Creatures
    RegisterCreatureAI(npc_westfall_thug);
    RegisterCreatureAI(npc_westfall_lous_parting_thoughts_trigger);
    RegisterCreatureAI(npc_westfall_small_time_hustler);

    // Areatriggers
    new at_westfall_two_shoed_lou_thugs();
    new at_westfall_small_time_hustler();
}
