/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults (MoP 5.4.8 raid, map 1008) strategy "mop-msv" - shared ids and helpers.
//
// MoP-only content, so this extends the dungeon pattern of strategy/dungeons/MopMsp (Strategy + Triggers + Actions +
// Multipliers + ValueContext, one cached value per question) to a raid.
//
// The Stone Guard (Jasper 59915, Jade 60043, Amethyst 60047, Cobalt 60051), as scripted in this core
// (src/server/scripts/Pandaria/MogushanVault/boss_stone_guard.cpp):
//   - A guardian within 12 yd of another guardian takes its True Form and gains energy; alone it has Solid Stone
//     (115745) and gains none. At full energy it casts Overload (raid damage).
//   - One guardian at a time casts Petrification; the raid's petrification bar grows until the raid is turned to
//     stone (wipe). Only the Overload of THAT guardian removes it. So the petrifying guardian must stay next to
//     another guardian (True Form) and reach full energy first, while the others are kept apart.
//   - 10-player: three of the four guardians fight; 25-player: all four.
//   - Cobalt Mine (npc 65803): explodes when a player comes close. Amethyst Pool (area trigger of 116235): damage
//     while standing in it. Jasper Chains (130395): two linked players take damage while they are farther apart than
//     the spell's effect 0 base points.
//
// Feng the Accursed (60009), boss_feng.cpp. Normal mode: Fist (100-66%), Spear (66-33%), Staff (33-0%).
//   - Lightning Fists (116157): a Lightning Charge (npc 60241) charges 100 yd along Feng's facing and hits players
//     within 5 yd of it. Epicenter (116018): damage falls with distance from Feng (0 at 60 yd).
//   - Wildfire Spark (116784) on a random non-tank: fire sparks (npc 60438, aura 116717) land at that player's spot.
//   - Arcane Velocity (116364): damage GROWS with distance from Feng. Arcane Resonance (116417): a marked player
//     hurts every player near it, more per player.
//   - The phase debuff on the tank (Lightning Lash 131788, Flaming Spear 116942, Arcane Shock 131790, heroic
//     Shadowburn 131792) stacks every 12.5 s: the tanks swap at SWAP_STACKS.
//   Not covered: the heroic Shield phase (Siphoning Shield, Soul Fragments, Chains of Shadow) and the extra-action
//   buttons (Nullification Barrier, Shroud of Reversal).
//
// Gara'jal the Spiritbinder (60143), boss_garajal.cpp:
//   - Spirit Totem (npc 60240): when it dies, up to 3 (25: 5) players within 6 yd who have no Voodoo Doll cross over
//     to the spirit world (Crossed Over 116161, health set to 10%). There they kill the Shadowy Minions (npc 60184)
//     and return with Return Soul (120715). Bots: a fixed team of up to 3 DPS walks onto the totem, then kills it;
//     everybody else keeps away from it and does not attack it.
//   - Voodoo Doll (122151): the tank and 2 (25: 3) others share damage; they never cross over.
//   - Banishment (116272): the tank on top of the threat list goes to the spirit world with a Severer of Souls
//     (npc 62003) to kill; the other tank takes Gara'jal meanwhile.
//   - Below 20% Gara'jal is frenzied and the totem no longer sends anyone over: everybody burns him.
//   Not covered: the heroic Frail Soul / Soul Explosion.
//
// The Spirit Kings (Qiang 60709, Subetai 60710, Zian 60701, Meng 60708), boss_spirit_kings.cpp; one king at a time,
// defeated kings keep casting their "vanquished" ability:
//   - Qiang: Annihilate (117948) channels a frontal cone toward his victim; Flanking Orders sends a row of Flanking
//     Mogu (npc 60847) charging 80 yd across the room.
//   - Subetai: Volley (118094 / 118105 / 118106) three cones in a row toward a caster; Pinning Arrow (npc 60958) pins
//     a player until the arrow is killed.
//   - Zian: Undying Shadows (npc 60731) chase a fixated player (Fixate 118303), then turn into a pool for a while
//     (Coalescing Shadow 117539).
//   - Meng: during Cowardice (117756) damage done to him is reflected back on the attacker, more the more rage he has.
//   Not covered: Rain of Arrows, Charged Shadows, Pillage, Maddening Shout, and the heroic shields.
//
// Elegon (npc 60410), boss_elegon.cpp. The energy platform is the circle of 42.7 yd around the room centre:
//   - Phase 1: Celestial Breath (117960) is a frontal breath at the tank. Celestial Protectors (npc 60793) are shielded
//     while on the platform (Eclipse), so an off-tank drags them out; at 2% one channels Total Annihilation (129711)
//     around itself and dies.
//   - Phase 2 (Draw Power): Energy Charges (npc 60913) walk from the centre to the Empyreal Foci; one arriving ends
//     the phase with a bad hit, so the damage dealers kill them.
//   - Phase 3: Elegon has Unstable Energy (116994), the platform floor is gone, and the six Empyreal Foci (npc 60776)
//     around the edge are attackable, joined in opposite pairs by walls of lightning through the centre. A pair is
//     only switched off when both die close together (132257 on both).
//   Not covered: Arcing Energy, Overcharged stacks, Radiating Energies (soft enrage) and heroic Destabilizing Energies.
//
// Will of the Emperor (Qin-Xi 60399, Jan-Xi 60400), boss_will_of_emperor.cpp:
//   - Devastating Combo: each boss turns left, right or straight ahead and winds up (116968 / 116971 / 116972), then
//     sweeps a Devastating Arc in front of it; it ignores taunts meanwhile.
//   - Emperor's Rage (npc 60396) fixates a random player (Focused Assault) and has no armour: the DPS kill it first.
//   - Emperor's Strength (npc 60397) Energizing Smash hits around a point 10 yd in front of it, the radius growing by
//     1 yd per Energized (116605) stack.
//   - Emperor's Courage (npc 60398) fixates the farthest tank by itself.
//   Not covered: Stomp, Magnetic Armor pulls, Titan Gas, Opportunistic Strike, and the heroic Titan Sparks.
//
// The Stone Guard, not covered yet: the Living Crystals / energized tiles (clicking crystals to lower the petrification bar),
// heroic tile power-downs, and Rend Flesh (tank bleed, no swap needed in this script).

#ifndef PLAYERBOTS_MOPMSVSHARED_H
#define PLAYERBOTS_MOPMSVSHARED_H

#include "Define.h"
#include "ObjectGuid.h"

#include <vector>

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace MopMsv
{
constexpr uint32 MSV_MAP_ID = 1008;

// --- The Stone Guard ---
constexpr uint32 MSV_NPC_JASPER = 59915;
constexpr uint32 MSV_NPC_JADE = 60043;
constexpr uint32 MSV_NPC_AMETHYST = 60047;
constexpr uint32 MSV_NPC_COBALT = 60051;
constexpr uint32 MSV_NPC_COBALT_MINE = 65803;

constexpr uint32 MSV_SPELL_SOLID_STONE = 115745;
constexpr uint32 MSV_SPELL_JASPER_PETRIFICATION = 116036;
constexpr uint32 MSV_SPELL_JADE_PETRIFICATION = 116006;
constexpr uint32 MSV_SPELL_AMETHYST_PETRIFICATION = 116057;
constexpr uint32 MSV_SPELL_COBALT_PETRIFICATION = 115852;
constexpr uint32 MSV_SPELL_JASPER_CHAINS = 130395;
constexpr uint32 MSV_SPELL_AMETHYST_POOL = 116235;      // area trigger owned by the Amethyst guardian
constexpr uint32 MSV_SPELL_COBALT_MINE_EXPLOSION = 116281;

// --- Feng the Accursed ---
constexpr uint32 MSV_NPC_FENG = 60009;
constexpr uint32 MSV_NPC_LIGHTNING_CHARGE = 60241;
constexpr uint32 MSV_NPC_WILDFIRE_SPARK = 60438;

constexpr uint32 MSV_SPELL_LIGHTNING_FISTS = 116157;
constexpr uint32 MSV_SPELL_EPICENTER = 116018;
constexpr uint32 MSV_SPELL_WILDFIRE_SPARK = 116784;
constexpr uint32 MSV_SPELL_WILDFIRE_FIRE_AURA = 116717;
constexpr uint32 MSV_SPELL_ARCANE_VELOCITY = 116364;
constexpr uint32 MSV_SPELL_ARCANE_RESONANCE = 116417;
constexpr uint32 MSV_SPELL_ARCANE_RESONANCE_DAMAGE = 116434;
constexpr uint32 MSV_SPELL_LIGHTNING_LASH = 131788;
constexpr uint32 MSV_SPELL_FLAMING_SPEAR = 116942;
constexpr uint32 MSV_SPELL_ARCANE_SHOCK = 131790;
constexpr uint32 MSV_SPELL_SHADOWBURN = 131792;

constexpr float FENG_EPICENTER_SAFE = 32.0f;     // damage x (1 - d/60): about half at 30 yd
constexpr float FENG_VELOCITY_STACK = 5.0f;      // damage = base + per-yard * d: stand on Feng
constexpr float FENG_FIST_HALF_WIDTH = 5.0f;     // the charge hits players within 5 yd of it
constexpr float FENG_FIST_LENGTH = 100.0f;
constexpr float FENG_SPARK_SPREAD = 10.0f;       // the spark target walks this far from the others
constexpr float FENG_WILDFIRE_FALLBACK = 4.0f;
constexpr float FENG_RESONANCE_FALLBACK = 6.0f;
constexpr uint8 FENG_SWAP_STACKS = 2;

// --- Gara'jal the Spiritbinder ---
constexpr uint32 MSV_NPC_GARAJAL = 60143;
constexpr uint32 MSV_NPC_SPIRIT_TOTEM = 60240;
constexpr uint32 MSV_NPC_SHADOWY_MINION_SPIRIT = 60184;
constexpr uint32 MSV_NPC_SEVERER_OF_SOULS = 62003;

constexpr uint32 MSV_SPELL_VOODOO_DOLL = 122151;
constexpr uint32 MSV_SPELL_BANISHMENT = 116272;
constexpr uint32 MSV_SPELL_CROSSED_OVER = 116161;
constexpr uint32 MSV_SPELL_FRAIL_SOUL = 117723;
constexpr uint32 MSV_SPELL_RETURN_SOUL = 120715;
constexpr uint32 MSV_SPELL_GARAJAL_FRENZY = 117752;

constexpr float GJ_TOTEM_GATHER = 3.0f;      // the team stands this close (the totem takes players within 6 yd)
constexpr float GJ_TOTEM_READY = 5.0f;       // ... and kills it once every member is this close
constexpr float GJ_TOTEM_KEEP_OUT = 9.0f;    // everybody else stays this far from it
constexpr uint8 GJ_TEAM_SIZE_10 = 3;
constexpr uint8 GJ_TEAM_SIZE_25 = 5;

// --- The Spirit Kings ---
constexpr uint32 MSV_NPC_ZIAN = 60701;
constexpr uint32 MSV_NPC_MENG = 60708;
constexpr uint32 MSV_NPC_QIANG = 60709;
constexpr uint32 MSV_NPC_SUBETAI = 60710;
constexpr uint32 MSV_NPC_FLANKING_MOGU = 60847;
constexpr uint32 MSV_NPC_PINNING_ARROW = 60958;
constexpr uint32 MSV_NPC_UNDYING_SHADOW = 60731;

constexpr uint32 MSV_SPELL_ANNIHILATE = 117948;
constexpr uint32 MSV_SPELL_VOLLEY_1 = 118094;  // 120 degree cone
constexpr uint32 MSV_SPELL_VOLLEY_2 = 118105;  // 45 degree cone
constexpr uint32 MSV_SPELL_VOLLEY_3 = 118106;  // 30 degree cone
constexpr uint32 MSV_SPELL_GHOST_VISUAL = 117904;  // an idle Flanking Mogu
constexpr uint32 MSV_SPELL_SK_FIXATE = 118303;
constexpr uint32 MSV_SPELL_UNDYING_SHADOW_DOT = 117514;
constexpr uint32 MSV_SPELL_COALESCING_SHADOW_DOT = 117539;
constexpr uint32 MSV_SPELL_COWARDICE = 117756;

constexpr float SK_ANNIHILATE_HALF_ANGLE = 0.7854f;  // the cone width is not in the script: 45 degrees each side
constexpr float SK_ANNIHILATE_LENGTH = 60.0f;
constexpr float SK_VOLLEY_LENGTH = 100.0f;
constexpr float SK_FLANKING_HALF_WIDTH = 4.0f;
constexpr float SK_FLANKING_LENGTH = 85.0f;
constexpr float SK_SHADOW_KITE = 12.0f;              // the fixated player keeps this far from its shadow
constexpr float SK_SHADOW_FALLBACK_RADIUS = 5.0f;
constexpr uint32 SK_COWARDICE_RAGE_STOP = 500;       // rage is 0..1000: stop hitting Meng from half

// --- Elegon ---
constexpr uint32 MSV_NPC_ELEGON = 60410;
constexpr uint32 MSV_NPC_CELESTIAL_PROTECTOR = 60793;
constexpr uint32 MSV_NPC_ENERGY_CHARGE = 60913;
constexpr uint32 MSV_NPC_EMPYREAL_FOCUS = 60776;

constexpr uint32 MSV_SPELL_CELESTIAL_BREATH = 117960;
constexpr uint32 MSV_SPELL_TOTAL_ANNIHILATION = 129711;
constexpr uint32 MSV_SPELL_TOTAL_ANNIHILATION_EFF = 117914;
constexpr uint32 MSV_SPELL_UNSTABLE_ENERGY = 116994;  // on Elegon during phase 3
constexpr uint32 MSV_SPELL_FOCUS_DISABLED = 132257;   // a "killed" Empyreal Focus waiting for its partner

constexpr float EL_CENTER_X = 4023.15f;
constexpr float EL_CENTER_Y = 1907.60f;
constexpr float EL_PLATFORM_RADIUS = 42.7f;
constexpr float EL_PROTECTOR_SPOT = 48.0f;      // the off-tank holds a protector this far from the centre
constexpr float EL_FLOORLESS_SAFE = 45.0f;      // phase 3: stay on the outer ring
constexpr float EL_FLOORLESS_TRIGGER = 40.0f;
constexpr float EL_BREATH_HALF_ANGLE = 0.7854f; // not in the script: 45 degrees each side
constexpr float EL_BREATH_LENGTH = 40.0f;
constexpr float EL_ANNIHILATION_FALLBACK_RADIUS = 8.0f;
constexpr float EL_WALL_HALF_WIDTH = 3.0f;

// --- Will of the Emperor ---
constexpr uint32 MSV_NPC_QIN_XI = 60399;
constexpr uint32 MSV_NPC_JAN_XI = 60400;
constexpr uint32 MSV_NPC_EMPEROR_RAGE = 60396;
constexpr uint32 MSV_NPC_EMPEROR_STRENGTH = 60397;

constexpr uint32 MSV_SPELL_ARC_WINDUP_LEFT = 116968;
constexpr uint32 MSV_SPELL_ARC_WINDUP_RIGHT = 116971;
constexpr uint32 MSV_SPELL_ARC_WINDUP_CENTER = 116972;
constexpr uint32 MSV_SPELL_ENERGIZED = 116605;

constexpr float WE_ARC_HALF_ANGLE = 1.0472f;  // not in the script: 60 degrees each side
constexpr float WE_ARC_LENGTH = 25.0f;
constexpr float WE_SMASH_OFFSET = 10.0f;
constexpr float WE_SMASH_RADIUS = 10.0f;

// tuning
constexpr float SG_TRUE_FORM_RANGE = 12.0f;     // script: CheckNearGuardians() radius
constexpr float SG_SEPARATE_DIST = 20.0f;       // an off-tank drags its guardians this far from the others
constexpr float SG_SEPARATE_TRIGGER = 15.0f;    // ... once they are closer than this
constexpr float SG_MINE_FALLBACK_RADIUS = 7.0f;
constexpr float SG_POOL_RADIUS = 7.0f;
constexpr float SG_CHAINS_FALLBACK_RANGE = 10.0f;
constexpr float SG_SCAN = 80.0f;

enum class HazardKind : uint8
{
    None = 0,
    CobaltMine,
    AmethystPool,
    JasperChains,
    FengVelocity,
    FengEpicenter,
    FengFist,
    FengSparkTarget,
    FengWildfire,
    FengResonance,
    GarajalTotemGather,
    GarajalTotemKeepOut,
    SkAnnihilate,
    SkVolley,
    SkFlanking,
    SkShadowKite,
    SkShadow,
    ElFloorless,
    ElAnnihilation,
    ElBreath,
    ElWall,
    WeArc,
    WeSmash
};

// Where the bot must go right now, 2D; z is validated by the action.
struct Hazard
{
    HazardKind kind = HazardKind::None;
    float x = 0.0f;
    float y = 0.0f;
};

// Which guardian a tank bot should be holding (empty = none / not a Stone Guard tank).
struct TankPlan
{
    ObjectGuid target;
    bool separate = false;  // the bot's guardians are too close to the others: drag them away
    float x = 0.0f;
    float y = 0.0f;
};

// Living, in-combat Stone Guard guardians near the bot.
std::vector<Creature*> FindGuardians(Player* bot);

// The guardian that currently casts Petrification, or nullptr.
Creature* PetrifyingGuardian(std::vector<Creature*> const& guardians);

// The most urgent movement for this bot (kind None when there is none).
bool ComputeHazard(Player* bot, Hazard& out);

// Tank assignment: the main tank holds the petrifying guardian plus the lowest-energy other one (so both are in True
// Form and the petrifying one overloads first); the assist tanks hold the rest, apart from the main tank's pair.
TankPlan ComputeTankPlan(Player* bot);

// Feng: the stacks of the current phase debuff on `unit` (0 when none).
uint8 FengDebuffStacks(Unit* unit);

// Feng tank swap: this tank should taunt Feng now (the tank holding Feng has FENG_SWAP_STACKS, this one has none).
bool FengShouldTaunt(Player* bot);

// Feng: true while Feng is on another tank and this tank must not taunt (no swap due).
bool FengBlockTaunt(Player* bot);

// Gara'jal: the totem team (up to 3 / 5 DPS without Voodoo Doll, in group order) and whether it may kill the totem.
struct TotemPlan
{
    ObjectGuid totem;
    bool onTeam = false;
    bool ready = false;  // every team member stands on the totem
};

TotemPlan ComputeTotemPlan(Player* bot);

// Gara'jal: a crossed-over bot with no Shadowy Minion / Severer of Souls left near it should return.
bool ShouldReturnSoul(Player* bot);

// Gara'jal: the tank should take Gara'jal (the one holding him is banished, or he is on a non-tank).
bool GarajalShouldTaunt(Player* bot);

// Gara'jal: true while he is on another, not banished tank (this tank must not taunt).
bool GarajalBlockTaunt(Player* bot);

// Units no target picker may choose (the Spirit Totem, unless this bot's team is ready to kill it).
GuidVector ComputeExclusions(Player* bot);

// DPS target: a guardian in True Form (Solid Stone takes almost no damage). Health is shared, so any will do.
ObjectGuid ComputeFocusTarget(Player* bot);
}

#endif
