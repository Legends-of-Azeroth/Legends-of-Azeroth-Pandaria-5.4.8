/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Terrace of Endless Spring (map 996) raid strategy "mop-toes" - ids, tuning and the shared logic behind its values.
// Every number below comes from src/server/scripts/Pandaria/TerraceOfEndlessSpring.
//
// Protectors of the Endless (Ancient Regail 60585, Ancient Asani 60586, Protector Kaolan 60583),
// boss_protectors_of_the_endless.cpp:
//   - Asani's Cleansing Waters (npc 60646, regen aura 117283) heal the protectors standing in them: a tank whose
//     protector stands in the water walks out so the protector follows.
//   - Kaolan's Defiled Ground (npc 60906, damage 117988) and Expelled Corruption orbs (npc 60886, damage 117955):
//     keep out.
//   - DPS: Corrupting Waters globules (npc 60621) first, then the protectors one at a time: Regail, Asani, Kaolan.
//   Not covered: Lightning Prison and Lightning Storm, Touch of Sha, the Minions of Fear, and Overwhelming Corruption.
//
// Tsulong (62442), boss_tsulong.cpp:
//   - Night (faction 1965): Dread Shadows (debuff 122768) stacks on everybody; standing in the Sunbeam (npc 62849,
//     radius = its object scale) clears it and stops new stacks. Every player who steps in
//     shrinks the beam, so ranged and healers stay inside, melee and tanks step in at TS_MELEE_STACKS stacks.
//   - Night: Shadow Breath (122752) is a frontal cone at the tank; non-tanks step out of it while it is cast.
//   - Day (faction 2104, aura 122453): Tsulong is friendly and is won by healing him to full. Healers heal him when
//     nobody in the group is low. DPS: Unstable Sha (62962) close to Tsulong first, then Embodied Terror (62969),
//     the other Unstable Sha, and the Fright Spawn (62977).
//   Not covered (heroic): Dark of Night and Light of Day.

#ifndef PLAYERBOTS_MOPTOESSHARED_H
#define PLAYERBOTS_MOPTOESSHARED_H

#include "Define.h"
#include "ObjectGuid.h"

class Creature;
class Player;

namespace MopToes
{
constexpr uint32 TOES_MAP_ID = 996;

// --- Protectors of the Endless ---
constexpr uint32 TOES_NPC_REGAIL = 60585;
constexpr uint32 TOES_NPC_ASANI = 60586;
constexpr uint32 TOES_NPC_KAOLAN = 60583;
constexpr uint32 TOES_NPC_CLEANSING_WATER = 60646;
constexpr uint32 TOES_NPC_CORRUPTING_WATERS = 60621;
constexpr uint32 TOES_NPC_DEFILED_GROUND = 60906;
constexpr uint32 TOES_NPC_COALESCED_CORRUPTION = 60886;

constexpr uint32 TOES_SPELL_CLEANSING_WATERS_REGEN = 117283;
constexpr uint32 TOES_SPELL_DEFILED_GROUND_DMG = 117988;
constexpr uint32 TOES_SPELL_EXPELLED_CORRUPTION_DMG = 117955;

// --- Tsulong ---
constexpr uint32 TOES_NPC_TSULONG = 62442;
constexpr uint32 TOES_NPC_SUNBEAM = 62849;
constexpr uint32 TOES_NPC_EMBODIED_TERROR = 62969;
constexpr uint32 TOES_NPC_UNSTABLE_SHA = 62962;
constexpr uint32 TOES_NPC_FRIGHT_SPAWN = 62977;

constexpr uint32 TOES_SPELL_DREAD_SHADOWS_DEBUFF = 122768;
constexpr uint32 TOES_SPELL_SHADOW_BREATH = 122752;
constexpr uint32 TOES_SPELL_GOLD_ACTIVE = 122453;

constexpr uint32 TOES_FACTION_TSULONG_DAY = 2104;
constexpr uint32 TOES_FACTION_TSULONG_NIGHT = 1965;

constexpr uint32 TS_MELEE_STACKS = 8;            // melee and tanks walk into the Sunbeam at this many stacks
constexpr float TS_BREATH_HALF_ANGLE = 0.7854f;  // Shadow Breath cone, assumed 90 degrees wide
constexpr float TS_BREATH_LENGTH = 30.0f;
constexpr float TS_UNSTABLE_SHA_CLOSE = 20.0f;   // an Unstable Sha this close to Tsulong is killed first
constexpr float TS_HEAL_GROUP_SAFE_PCT = 50.0f;  // healers only heal Tsulong while nobody is below this

constexpr float PR_WATER_FALLBACK_RADIUS = 8.0f;
constexpr float PR_DEFILED_FALLBACK_RADIUS = 5.0f;
constexpr float PR_ORB_FALLBACK_RADIUS = 4.0f;
constexpr float PR_DRAG_MARGIN = 8.0f;  // the tank stops this far outside the water, so the protector is out too

enum class HazardKind
{
    None,
    PrDefiledGround,
    PrCorruption,
    PrWaterDrag,
    TsShadowBreath,
    TsSunbeam
};

struct Hazard
{
    HazardKind kind = HazardKind::None;
    float x = 0.0f;
    float y = 0.0f;
};

// Fills `out` with where the bot has to go right now; false when nothing threatens it.
bool ComputeHazard(Player* bot, Hazard& out);

// The unit the bot's damage should go to; empty for "whatever the bot picks".
ObjectGuid ComputeFocusTarget(Player* bot);

// Tsulong while he is friendly (day phase), else nullptr.
Creature* TsulongInDay(Player* bot);

// Healers: Tsulong in the day phase when he needs healing and nobody in the group is low, else nullptr.
Creature* TsulongToHeal(Player* bot);
}  // namespace MopToes

#endif
