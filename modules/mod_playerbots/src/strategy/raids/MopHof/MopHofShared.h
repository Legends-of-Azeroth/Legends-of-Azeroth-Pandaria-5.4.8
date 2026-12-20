/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear (map 1009) raid strategy "mop-hof" - ids, tuning and the shared logic behind its values. Every
// number below comes from src/server/scripts/Pandaria/HeartOfFear (boss_*.cpp, heart_of_fear.h).
//
// Imperial Vizier Zor'lok (npc 62980), boss_zorlok.cpp:
//   - Pheromones of Zeal: the floor below the three platforms (z < 408.5) is covered in gas (debuff 123812) until the
//     last phase; the raid stands on the platform Zor'lok is at.
//   - Force and Verve (122713): a big raid hit, cut by 60% for players inside a Noise Cancelling zone (area trigger of
//     122731). A zone only takes 3 players in 10-player, 9 in 25-player.
//   - Attenuation: Sonic Rings (npcs listed below) walk outward
//     from Zor'lok in every direction; step out of their way.
//   Not covered: Exhale (the script only hits its target), Convert, and the Echo of Power in the last phase.
//
// Blade Lord Ta'yak (npc 62543), boss_tayak.cpp:
//   - Tempest Slash: a tornado (Tempest Stalker, npc 62908, damage + knockback aura 122853) runs to a player's spot
//     and spins there; keep away from it.
//   - Unseen Strike: Ta'yak marks a non-tank (123017), chases them for 5 s and strikes a cone toward them; the damage
//     is split between everybody hit, so the other non-tanks stack on the marked player.
//   Not covered: Wind Step, Overwhelming Assault (tank swap), Intensify, the Storm Unleashed phase from 20% and the
//   heroic Blade Tempest.
//
// Garalon (npc 62164), boss_garalon.cpp:
//   - Crush: players within 14 yd of his centre are "underneath" (124068) and make him Crush the raid; keep out.
//   - Pheromones (122835) leave a Pheromone Trail behind the carrier (npc 63021, 4 yd damage); keep off it.
//   - His four legs (npc 63053) take double damage from players near them (Weak Points); melee DPS hit the legs,
//     ranged stay on the body.
//   Not covered: passing Pheromones between tanks, Furious Swipe positioning, Mend Leg and the heroic Damaged phase.
//
// Wind Lord Mel'jarak (npc 62397), boss_meljarak.cpp:
//   - Whirling Blade: a blade (npc 63930) flies 35-42 yd out from Mel'jarak and back along the same line.
//   - Wind Bomb (npc 67053) blows up when a player comes within 6 yd.
//   - Corrosive Resin leaves pools (npc 67046, aura 129005).
//   - Three groups of adds share damage within their group: the DPS kill the Zar'thik Battle-Menders (65498, they
//     heal) first, then the Sra'thik Amber-Trappers (65499), then the Kor'thik Elite Blademasters (65500); adds held
//     by an Impaling Spear (122224) are left alone.
//   Not covered: Impaling Spear racks, freeing Amber Prisons, Rain of Blades, Korthik Strike.
//
// Amber-Shaper Un'sok (npc 62511), boss_unsok.cpp:
//   - Amber Scalpel (npc 62510) chases a player for a while; everybody keeps away from it (the chased player runs).
//   - A Living Amber leaves a Burning Amber pool (npc 62512, 122503) where it dies; keep out of the pools.
//   Not covered: playing a Mutated Construct after Reshape Life (bots cannot drive it), Parasitic Growth, and the
//   Amber Monstrosity's Fling / Massive Stomp / Amber Explosion.
//
// Grand Empress Shek'zeer (npc 62837), boss_shekzeer.cpp:
//   - Cry of Terror (123788) on a player hurts the whole raid unless that player stands in a Dissonance Field
//     (npc 62847): the afflicted player walks into the nearest field.
//   - Consuming Terror (124849): she turns toward a player and fears everybody in a cone; non-tanks step out.
//   - Visions of Demise (mark 124862) fears the players around the marked one; the marked player moves away.
//   Not covered: the Eyes of the Empress tank swap, the phase 2 adds' Toxic Slime / Sticky Resin / Poison Bomb, and
//   Calamity / Amassing Darkness.

#ifndef PLAYERBOTS_MOPHOFSHARED_H
#define PLAYERBOTS_MOPHOFSHARED_H

#include "Define.h"
#include "ObjectGuid.h"

class Player;

namespace MopHof
{
constexpr uint32 HOF_MAP_ID = 1009;

// --- Imperial Vizier Zor'lok ---
constexpr uint32 HOF_NPC_ZORLOK = 62980;
// Sonic Rings (forward, 30/60/90/120/150 left and right, back) and the heroic Sonic Pulses (63835 .. 63837)
constexpr uint32 HOF_NPC_SONIC_RINGS[] = {62689, 62694, 62696, 62716, 62717, 62718, 62719, 62726,
                                          62727, 62743, 62744, 62746, 63835, 63836, 63837};

constexpr uint32 HOF_SPELL_PHEROMONES_OF_ZEAL = 123812;
constexpr uint32 HOF_SPELL_FORCE_AND_VERVE = 122713;
constexpr uint32 HOF_SPELL_NOISE_CANCELLING_ZONE = 122731;  // area trigger
constexpr uint32 HOF_SPELL_NOISE_CANCELLING_MISSILE = 122707;
constexpr uint32 HOF_SPELL_SONIC_RING_AURA = 122336;

constexpr float ZL_PLATFORM_X[3] = {-2317.21f, -2234.36f, -2315.77f};
constexpr float ZL_PLATFORM_Y[3] = {300.67f, 216.88f, 218.20f};
constexpr float ZL_PLATFORM_Z = 409.90f;
constexpr uint32 ZL_ZONE_CAPACITY_10 = 3;
constexpr uint32 ZL_ZONE_CAPACITY_25 = 9;
constexpr float ZL_ZONE_REACHED = 1.5f;
constexpr float ZL_RING_FALLBACK_RADIUS = 3.0f;
constexpr float ZL_RING_LOOKAHEAD = 7.0f;

// --- Blade Lord Ta'yak ---
constexpr uint32 HOF_NPC_TAYAK = 62543;
constexpr uint32 HOF_NPC_TEMPEST_STALKER = 62908;
constexpr uint32 HOF_SPELL_TEMPEST_SLASH_DAMAGE = 122853;
constexpr uint32 HOF_SPELL_UNSEEN_STRIKE_MARK = 123017;

constexpr float TY_TORNADO_FALLBACK_RADIUS = 4.0f;
constexpr float TY_STACK_DIST = 3.0f;

// --- Garalon ---
constexpr uint32 HOF_NPC_GARALON = 62164;
constexpr uint32 HOF_NPC_GARALON_LEG = 63053;
constexpr uint32 HOF_NPC_PHEROMONE_TRAIL = 63021;
constexpr uint32 HOF_SPELL_PHEROMONE_TRAIL_DMG = 123120;

constexpr float GL_CRUSH_RADIUS = 14.0f;  // SPELL_CRUSH_TRIGGER, "players in 14 yards"
constexpr float GL_TRAIL_FALLBACK_RADIUS = 4.0f;
// --- Wind Lord Mel'jarak ---
constexpr uint32 HOF_NPC_MELJARAK = 62397;
constexpr uint32 HOF_NPC_WHIRLING_BLADE = 63930;
constexpr uint32 HOF_NPC_WIND_BOMB = 67053;
constexpr uint32 HOF_NPC_CORROSIVE_RESIN_POOL = 67046;
constexpr uint32 HOF_NPC_ZARTHIK_BATTLE_MENDER = 65498;
constexpr uint32 HOF_NPC_SRATHIK_AMBER_TRAPPER = 65499;
constexpr uint32 HOF_NPC_KORTHIK_ELITE_BLADEMASTER = 65500;
constexpr uint32 HOF_SPELL_WHIRLING_BLADE_DMG = 121898;
constexpr uint32 HOF_SPELL_RESIN_POOL_DMG = 122125;
constexpr uint32 HOF_SPELL_IMPALING_SPEAR = 122224;

constexpr float MJ_BLADE_LENGTH = 43.0f;
constexpr float MJ_BLADE_FALLBACK_HALF_WIDTH = 3.0f;
constexpr float MJ_WIND_BOMB_RADIUS = 6.0f;
constexpr float MJ_RESIN_FALLBACK_RADIUS = 4.0f;

// --- Amber-Shaper Un'sok ---
constexpr uint32 HOF_NPC_UNSOK = 62511;
constexpr uint32 HOF_NPC_AMBER_SCALPEL = 62510;
constexpr uint32 HOF_NPC_BURNING_AMBER = 62512;
constexpr uint32 HOF_SPELL_AMBER_SCALPEL_DMG = 121995;
constexpr uint32 HOF_SPELL_BURNING_AMBER = 122503;

constexpr float US_SCALPEL_FALLBACK_RADIUS = 3.0f;
constexpr float US_POOL_FALLBACK_RADIUS = 4.0f;

// --- Grand Empress Shek'zeer ---
constexpr uint32 HOF_NPC_SHEKZEER = 62837;
constexpr uint32 HOF_NPC_DISSONANCE_FIELD = 62847;
constexpr uint32 HOF_SPELL_CRY_OF_TERROR = 123788;
constexpr uint32 HOF_SPELL_CONSUMING_TERROR = 124849;
constexpr uint32 HOF_SPELL_VISION_OF_DEMISE_MARK = 124862;

constexpr float SZ_FIELD_REACHED = 3.0f;
constexpr float SZ_TERROR_HALF_ANGLE = 0.7854f;  // not in the script: 45 degrees each side
constexpr float SZ_TERROR_LENGTH = 40.0f;
constexpr float SZ_VISION_SPREAD = 10.0f;

constexpr float GL_LEG_REACH = 4.0f;  // a leg this far inside the Crush circle is still in melee reach

enum class HazardKind
{
    None,
    ZlPheromones,
    ZlNoiseZone,
    ZlSonicRing,
    TyTornado,
    TyUnseenStack,
    GlUnderneath,
    GlTrail,
    MjBlade,
    MjWindBomb,
    MjResin,
    UsScalpel,
    UsBurningAmber,
    SzCryOfTerror,
    SzConsumingTerror,
    SzVision
};

struct Hazard
{
    HazardKind kind = HazardKind::None;
    float x = 0.0f;
    float y = 0.0f;
};

// Fills `out` with where the bot has to go right now; false when nothing threatens it.
bool ComputeHazard(Player* bot, Hazard& out);

// The unit the bot's damage should go to (Garalon: a leg for melee DPS); empty for "whatever the bot picks".
ObjectGuid ComputeFocusTarget(Player* bot);
}  // namespace MopHof

#endif
