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

#include "ScriptPCH.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "ScriptedEscortAI.h"
#include "Position.h"

enum HerodSay
{
    SAY_AGGRO = 0,
    SAY_KILL,
    SAY_ENRAGE,
    SAY_WHIRLWIND,
    EMOTE_ENRAGE
};

enum HerodSpell
{
    SPELL_RUSHING_CHARGE = 113705,
    SPELL_CLEAVE = 113927,
    SPELL_FRENZY = 5246,
    SPELL_WHIRLWIND = 113704
};

enum HerodEvents
{
    EVENT_CLEAVE = 1,
    EVENT_WHIRLWIND
};

uint32 const NPC_SCARLET_TRAINEE = 6575;
Position const ScarletTraineeSpawn = { 1939.18f, -431.58f, 17.09f, 6.22f };

struct boss_herodAI : public ScriptedAI
{
    boss_herodAI(Creature* creature) : ScriptedAI(creature), _enraged(false) { }

    void Reset() override
    {
        events.Reset();
        _enraged = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_AGGRO);
        DoCast(me, SPELL_RUSHING_CHARGE);
        events.ScheduleEvent(EVENT_CLEAVE, 12000);
        events.ScheduleEvent(EVENT_WHIRLWIND, 60000);
    }

    void KilledUnit(Unit* /*victim*/) override
    {
        Talk(SAY_KILL);
    }

    void JustDied(Unit* /*killer*/) override
    {
        for (uint8 i = 0; i < 20; ++i)
            me->SummonCreature(NPC_SCARLET_TRAINEE, ScarletTraineeSpawn, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, Milliseconds(600000));
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage) override
    {
        if (!_enraged && me->HealthBelowPctDamaged(30, damage))
        {
            Talk(EMOTE_ENRAGE);
            Talk(SAY_ENRAGE);
            DoCast(me, SPELL_FRENZY);
            _enraged = true;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, 12000);
                    break;
                case EVENT_WHIRLWIND:
                    Talk(SAY_WHIRLWIND);
                    DoCastVictim(SPELL_WHIRLWIND);
                    events.ScheduleEvent(EVENT_WHIRLWIND, 30000);
                    break;
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    EventMap events;
    bool _enraged;
};

struct npc_scarlet_traineeAI : public EscortAI
{
    npc_scarlet_traineeAI(Creature* creature) : EscortAI(creature), _startTimer(urand(1000, 6000)) { }

    void Reset() override { }
    void WaypointReached(uint32 /*waypointId*/, uint32 /*pathId*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_startTimer)
        {
            if (_startTimer <= diff)
            {
                Start(true);
                _startTimer = 0;
            }
            else
                _startTimer -= diff;
        }

        EscortAI::UpdateAI(diff);
    }

private:
    uint32 _startTimer;
};

void AddSC_boss_herod()
{
    RegisterCreatureAI(boss_herodAI);
    RegisterCreatureAI(npc_scarlet_traineeAI);
}
