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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "blackrock_depths.h"

#define TIMER_TOMBOFTHESEVEN    30000
#define TIMER_TOMB_START        1000
#define TIMER_TOMB_RESET        15000
#define MAX_ENCOUNTER           6

enum Creatures
{
    NPC_EMPEROR                 = 9019,
    NPC_PHALANX                 = 9502,
    NPC_ANGERREL                = 9035,
    NPC_DOPEREL                 = 9040,
    NPC_HATEREL                 = 9034,
    NPC_VILEREL                 = 9036,
    NPC_SEETHREL                = 9038,
    NPC_GLOOMREL                = 9037,
    NPC_DOOMREL                 = 9039,
    NPC_MAGMUS                  = 9938,
    NPC_MOIRA                   = 8929,

    // Quests:: Horde
    NPC_HIGH_EXECUTIONER_NEZRAK = 45823,
    NPC_GALAMAV_MARKSMAN        = 45839,
    NPC_THALTRAK_PROUDTUSK      = 45821,
    NPC_LEXLORT                 = 45818,
    NPC_THEODORA_MULVADANIA     = 45817,
    NPC_THUNDERHEART            = 45824,
    NPC_WARLORD_GORETOOTH       = 45840,

    // Quests:: Alliance
    NPC_MORGAN                  = 45903,
    NPC_ORALIUS                 = 45891,
    NPC_JALINDA_SPRIG           = 45892,
    NPC_KEVIN_DAWSON            = 45898,
    NPC_MAYARA_BRIGHTWING       = 45888,
    NPC_MOUNTAINEER_ORFUS       = 45899,
    NPC_MARSHAL_MAXWELL         = 45890,

    NPC_GRIMSTONE               = 10096,
};

enum GameObjects
{
    GO_ARENA1               = 161525,
    GO_ARENA2               = 161522,
    GO_ARENA3               = 161524,
    GO_ARENA4               = 161523,
    GO_SHADOW_LOCK          = 161460,
    GO_SHADOW_MECHANISM     = 161461,
    GO_SHADOW_GIANT_DOOR    = 157923,
    GO_SHADOW_DUMMY         = 161516,
    GO_BAR_KEG_SHOT         = 170607,
    GO_BAR_KEG_TRAP         = 171941,
    GO_BAR_DOOR             = 170571,
    GO_TOMB_ENTER           = 170576,
    GO_TOMB_EXIT            = 170577,
    GO_LYCEUM               = 170558,
    GO_SF_N                 = 174745, // Shadowforge Brazier North
    GO_SF_S                 = 174744, // Shadowforge Brazier South
    GO_GOLEM_ROOM_N         = 170573, // Magmus door North
    GO_GOLEM_ROOM_S         = 170574, // Magmus door Soutsh
    GO_THRONE_ROOM          = 170575, // Throne door
    GO_SPECTRAL_CHALICE     = 164869,
    GO_CHEST_SEVEN          = 169243
};

class instance_blackrock_depths : public InstanceMapScript
{
public:
    instance_blackrock_depths() : InstanceMapScript("instance_blackrock_depths", 230) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_blackrock_depths_InstanceMapScript(map);
    }

    struct instance_blackrock_depths_InstanceMapScript : public InstanceScript
    {
        instance_blackrock_depths_InstanceMapScript(Map* map) : InstanceScript(map) { }

        uint32 encounter[MAX_ENCOUNTER];
        std::string str_data;

        ObjectGuid EmperorGUID;
        ObjectGuid PhalanxGUID;
        ObjectGuid MagmusGUID;
        ObjectGuid MoiraGUID;
        ObjectGuid CorenGUID;

        ObjectGuid GoArena1GUID;
        ObjectGuid GoArena2GUID;
        ObjectGuid GoArena3GUID;
        ObjectGuid GoArena4GUID;
        ObjectGuid GoShadowLockGUID;
        ObjectGuid GoShadowMechGUID;
        ObjectGuid GoShadowGiantGUID;
        ObjectGuid GoShadowDummyGUID;
        ObjectGuid GoBarKegGUID;
        ObjectGuid GoBarKegTrapGUID;
        ObjectGuid GoBarDoorGUID;
        ObjectGuid GoTombEnterGUID;
        ObjectGuid GoTombExitGUID;
        ObjectGuid GoLyceumGUID;
        ObjectGuid GoSFSGUID;
        ObjectGuid GoSFNGUID;
        ObjectGuid GoGolemNGUID;
        ObjectGuid GoGolemSGUID;
        ObjectGuid GoThroneGUID;
        ObjectGuid GoChestGUID;
        ObjectGuid GoSpectralChaliceGUID;

        uint32 BarAleCount;
        uint32 GhostKillCount;
        ObjectGuid TombBossGUIDs[7];
        uint32 tombResetTimer;
        uint32 TombTimer;
        uint32 TombEventCounter;
        uint32 teamInInstance;
        time_t timeRingFail;
        uint8 arenaMobsToSpawn;
        uint8 arenaBossToSpawn;

        void Initialize() override
        {
            memset(&encounter, 0, sizeof(encounter));

            teamInInstance = 0;

            BarAleCount = 0;
            GhostKillCount = 0;
            TombTimer = TIMER_TOMB_START;
            TombEventCounter = 0;
            tombResetTimer = 0;
            timeRingFail = 0;
            // linked to the dungeon, not to how many times the arena started
            arenaMobsToSpawn = urand(0, 5);
            arenaBossToSpawn = urand(0, 5);

            for (uint8 i = 0; i < 7; ++i)
                TombBossGUIDs[i].Clear();
        }

        void OnPlayerEnter(Player* player) override
        {
            if (!teamInInstance)
                teamInInstance = player->GetTeam();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            if (!teamInInstance)
            {
                Map::PlayerList const &players = instance->GetPlayers();
                if (!players.isEmpty())
                    if (Player* player = players.begin()->GetSource())
                        teamInInstance = player->GetTeam();
            }

            switch (creature->GetEntry())
            {
                case NPC_EMPEROR: EmperorGUID = creature->GetGUID(); break;
                case NPC_PHALANX: PhalanxGUID = creature->GetGUID(); break;
                case NPC_MOIRA: MoiraGUID = creature->GetGUID(); break;
                case NPC_DOOMREL: TombBossGUIDs[6] = creature->GetGUID(); break;
                case NPC_DOPEREL: TombBossGUIDs[2] = creature->GetGUID(); break;
                case NPC_HATEREL: TombBossGUIDs[5] = creature->GetGUID(); break;
                case NPC_VILEREL: TombBossGUIDs[4] = creature->GetGUID(); break;
                case NPC_SEETHREL: TombBossGUIDs[1] = creature->GetGUID(); break;
                case NPC_GLOOMREL: TombBossGUIDs[3] = creature->GetGUID(); break;
                case NPC_ANGERREL: TombBossGUIDs[0] = creature->GetGUID(); break;
                case NPC_MAGMUS:
                    MagmusGUID = creature->GetGUID();
                    if (!creature->IsAlive())
                        HandleGameObject(GetGuidData(DATA_THRONE_DOOR), true); // if Magmus is dead open door to last boss
                    break;
                case NPC_HIGH_EXECUTIONER_NEZRAK:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_MORGAN, ALLIANCE);
                    break;
                case NPC_GALAMAV_MARKSMAN:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_ORALIUS, ALLIANCE);
                    break;
                case NPC_THALTRAK_PROUDTUSK:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_JALINDA_SPRIG, ALLIANCE);
                    break;
                case NPC_LEXLORT:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_KEVIN_DAWSON, ALLIANCE);
                    break;
                case NPC_THEODORA_MULVADANIA:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_MAYARA_BRIGHTWING, ALLIANCE);
                    break;
                case NPC_THUNDERHEART:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_MOUNTAINEER_ORFUS, ALLIANCE);
                    break;
                case NPC_WARLORD_GORETOOTH:
                    if (teamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_MARSHAL_MAXWELL, ALLIANCE);
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case GO_ARENA1: GoArena1GUID = go->GetGUID(); break;
                case GO_ARENA2: GoArena2GUID = go->GetGUID(); break;
                case GO_ARENA3: GoArena3GUID = go->GetGUID(); break;
                case GO_ARENA4: GoArena4GUID = go->GetGUID(); break;
                case GO_SHADOW_LOCK: GoShadowLockGUID = go->GetGUID(); break;
                case GO_SHADOW_MECHANISM: GoShadowMechGUID = go->GetGUID(); break;
                case GO_SHADOW_GIANT_DOOR: GoShadowGiantGUID = go->GetGUID(); break;
                case GO_SHADOW_DUMMY: GoShadowDummyGUID = go->GetGUID(); break;
                case GO_BAR_KEG_SHOT: GoBarKegGUID = go->GetGUID(); break;
                case GO_BAR_KEG_TRAP: GoBarKegTrapGUID = go->GetGUID(); break;
                case GO_BAR_DOOR: GoBarDoorGUID = go->GetGUID(); break;
                case GO_TOMB_ENTER: GoTombEnterGUID = go->GetGUID(); break;
                case GO_TOMB_EXIT:
                    GoTombExitGUID = go->GetGUID();
                    if (GhostKillCount >= 7)
                        HandleGameObject(ObjectGuid::Empty, true, go);
                    else
                        HandleGameObject(ObjectGuid::Empty, false, go);
                    break;
                case GO_LYCEUM: GoLyceumGUID = go->GetGUID(); break;
                case GO_SF_S: GoSFSGUID = go->GetGUID(); break;
                case GO_SF_N: GoSFNGUID = go->GetGUID(); break;
                case GO_GOLEM_ROOM_N: GoGolemNGUID = go->GetGUID(); break;
                case GO_GOLEM_ROOM_S: GoGolemSGUID = go->GetGUID(); break;
                case GO_THRONE_ROOM: GoThroneGUID = go->GetGUID(); break;
                case GO_CHEST_SEVEN: GoChestGUID = go->GetGUID(); break;
                case GO_SPECTRAL_CHALICE: GoSpectralChaliceGUID = go->GetGUID(); break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            switch (unit->GetEntry())
            {
                case NPC_ANGERREL:
                case NPC_SEETHREL:
                case NPC_DOPEREL:
                case NPC_GLOOMREL:
                case NPC_VILEREL:
                case NPC_HATEREL:
                case NPC_DOOMREL:
                    ++GhostKillCount;
                    if (GhostKillCount >= 7)
                        SetData(TYPE_TOMB_OF_SEVEN, DONE);
                    break;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            TC_LOG_DEBUG("scripts", "Instance Blackrock Depths: SetData update (Type: %u Data %u)", type, data);

            switch (type)
            {
                case TYPE_RING_OF_LAW:
                    encounter[0] = data;
                    if (data == IN_PROGRESS)
                        instance->SummonCreature(NPC_GRIMSTONE, Position(625.559f, -205.618f, -52.735f, 2.609f));
                    else if (data == FAIL)
                    {
                        timeRingFail = time(nullptr);
                        encounter[0] = NOT_STARTED;
                    }
                    break;
                case TYPE_VAULT:
                    encounter[1] = data;
                    break;
                case TYPE_BAR:
                    if (data == SPECIAL)
                        ++BarAleCount;
                    else
                        encounter[2] = data;
                    break;
                case TYPE_TOMB_OF_SEVEN:
                    encounter[3] = data;
                    if (data == IN_PROGRESS)
                    {
                        HandleGameObject(GoTombExitGUID, false);
                        HandleGameObject(GoTombEnterGUID, false);
                    }
                    else if (data == DONE)
                    {
                        DoRespawnGameObject(GoChestGUID, DAY);
                        HandleGameObject(GoTombExitGUID, true);
                        HandleGameObject(GoTombEnterGUID, true);
                    }
                    break;
                case TYPE_LYCEUM:
                    encounter[4] = data;
                    if (data == DONE)
                    {
                        HandleGameObject(GoGolemNGUID, true);
                        HandleGameObject(GoGolemSGUID, true);
                    }
                    break;
                case TYPE_IRON_HALL:
                    encounter[5] = data;
                    break;
            }

            if (data == DONE || GhostKillCount >= 7)
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << encounter[0] << ' ' << encounter[1] << ' ' << encounter[2] << ' '
                    << encounter[3] << ' ' << encounter[4] << ' ' << encounter[5] << ' ' << GhostKillCount;

                str_data = saveStream.str();

                SaveToDB();
                OUT_SAVE_INST_DATA_COMPLETE;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case TYPE_RING_OF_LAW:
                    return encounter[0];
                case TYPE_VAULT:
                    return encounter[1];
                case TYPE_BAR:
                    if (encounter[2] == IN_PROGRESS && BarAleCount == 3)
                        return SPECIAL;
                    else
                        return encounter[2];
                case TYPE_TOMB_OF_SEVEN:
                    return encounter[3];
                case TYPE_LYCEUM:
                    return encounter[4];
                case TYPE_IRON_HALL:
                    return encounter[5];
                case DATA_GHOSTKILL:
                    return GhostKillCount;
                case DATA_TIME_RING_FAIL:
                    return uint32(timeRingFail);
                case DATA_ARENA_MOBS:
                    return arenaMobsToSpawn;
                case DATA_ARENA_BOSS:
                    return arenaBossToSpawn;
            }
            return 0;
        }

        ObjectGuid GetGuidData(uint32 data) const override
        {
            switch (data)
            {
                case DATA_EMPEROR:
                    return EmperorGUID;
                case DATA_PHALANX:
                    return PhalanxGUID;
                case DATA_MOIRA:
                    return MoiraGUID;
                case DATA_ARENA1:
                    return GoArena1GUID;
                case DATA_ARENA2:
                    return GoArena2GUID;
                case DATA_ARENA3:
                    return GoArena3GUID;
                case DATA_ARENA4:
                    return GoArena4GUID;
                case DATA_GO_BAR_KEG:
                    return GoBarKegGUID;
                case DATA_GO_BAR_KEG_TRAP:
                    return GoBarKegTrapGUID;
                case DATA_GO_BAR_DOOR:
                    return GoBarDoorGUID;
                case DATA_SF_BRAZIER_N:
                    return GoSFNGUID;
                case DATA_SF_BRAZIER_S:
                    return GoSFSGUID;
                case DATA_THRONE_DOOR:
                    return GoThroneGUID;
                case DATA_GOLEM_DOOR_N:
                    return GoGolemNGUID;
                case DATA_GOLEM_DOOR_S:
                    return GoGolemSGUID;
                case DATA_GO_CHALICE:
                    return GoSpectralChaliceGUID;
            }
            return ObjectGuid::Empty;
        }

        std::string GetSaveData() override
        {
            return str_data;
        }

        void Load(const char* in) override
        {
            if (!in)
            {
                OUT_LOAD_INST_DATA_FAIL;
                return;
            }

            OUT_LOAD_INST_DATA(in);

            std::istringstream loadStream(in);
            loadStream >> encounter[0] >> encounter[1] >> encounter[2] >> encounter[3]
            >> encounter[4] >> encounter[5] >> GhostKillCount;

            for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                if (encounter[i] == IN_PROGRESS)
                    encounter[i] = NOT_STARTED;
            if (GhostKillCount > 0 && GhostKillCount < 7)
                GhostKillCount = 0;//reset tomb of seven event
            if (GhostKillCount >= 7)
                GhostKillCount = 7;

            OUT_LOAD_INST_DATA_COMPLETE;
        }

        void TombOfSevenEvent()
        {
            if (GhostKillCount < 7 && TombEventCounter < 7 && TombBossGUIDs[TombEventCounter])
            {
                if (Creature* boss = instance->GetCreature(TombBossGUIDs[TombEventCounter]))
                {
                    ++TombEventCounter;
                    boss->SetFaction(FACTION_HOSTILE);
                    boss->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);

                    Player* target = boss->SelectNearestPlayer(130.0f);
                    if (target && boss->CanCreatureAttack(target, true))
                    {
                        boss->AI()->AttackStart(target);
                        boss->AI()->DoZoneInCombat();
                        tombResetTimer = TIMER_TOMB_RESET;
                    }
                }
            }
        }

        void TombOfSevenReset()
        {
            HandleGameObject(GoTombExitGUID, false);//event reseted, close exit door
            HandleGameObject(GoTombEnterGUID, true);//event reseted, open entrance door
            GhostKillCount = 0;
            TombEventCounter = 0;
            TombTimer = TIMER_TOMB_START;
            SetData(TYPE_TOMB_OF_SEVEN, NOT_STARTED);

            for (uint8 i = 0; i < 7; ++i)
            {
                if (Creature* boss = instance->GetCreature(TombBossGUIDs[i]))
                {
                    if (!boss->IsAlive())
                    {//do not call EnterEvadeMode(), it will create infinit loops
                        boss->Respawn();
                        boss->RemoveAllAuras();
                        boss->GetThreatManager().RemoveMeFromThreatLists();
                        boss->GetThreatManager().ClearAllThreat();
                        boss->CombatStop(true);
                        boss->LoadCreaturesAddon();
                        boss->GetMotionMaster()->MoveTargetedHome();
                        boss->SetLootRecipient(NULL);
                    }
                    boss->SetFaction(FACTION_FRIEND);
                    boss->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                    if (i == 6) // Doom'rel gets his gossip back
                        boss->AI()->Reset();
                }
            }
        }

        // No boss of the running event fights for TIMER_TOMB_RESET: the group wiped or left
        bool CheckTombReset(uint32 diff)
        {
            bool anyBossAlive = false;
            for (uint8 i = 0; i < TombEventCounter; ++i)
            {
                if (Creature* boss = instance->GetCreature(TombBossGUIDs[i]))
                {
                    anyBossAlive |= boss->IsAlive();
                    if (boss->IsAlive() && boss->IsInCombat())
                    {
                        tombResetTimer = TIMER_TOMB_RESET;
                        return false;
                    }
                }
            }

            if (!anyBossAlive)
                tombResetTimer = TIMER_TOMB_RESET;

            if (tombResetTimer <= diff)
                return true;

            tombResetTimer -= diff;
            return false;
        }

        void Update(uint32 diff) override
        {
            if (GetData(TYPE_TOMB_OF_SEVEN) != IN_PROGRESS || GhostKillCount >= 7)
                return;

            if (TombTimer <= diff)
            {
                TombTimer = TIMER_TOMBOFTHESEVEN;
                TombOfSevenEvent();
            }
            else
                TombTimer -= diff;

            if (CheckTombReset(diff))
                TombOfSevenReset();
        }
    };
};

void AddSC_instance_blackrock_depths()
{
    new instance_blackrock_depths();
}
