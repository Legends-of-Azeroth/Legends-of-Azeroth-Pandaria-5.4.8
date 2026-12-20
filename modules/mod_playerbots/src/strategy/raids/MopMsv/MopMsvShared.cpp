/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - hazard / tank / focus computations. See MopMsvShared.h for the mechanics.

#include "MopMsvShared.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "PlayerbotSpec.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "AreaTrigger.h"  // after Playerbots.h: needs GridObject / MapObject declared
#include <algorithm>
#include <cmath>
#include <list>

namespace MopMsv
{
namespace
{
uint32 const GuardianEntries[] = {MSV_NPC_JASPER, MSV_NPC_JADE, MSV_NPC_AMETHYST, MSV_NPC_COBALT};
uint32 const PetrificationSpells[] = {MSV_SPELL_JASPER_PETRIFICATION, MSV_SPELL_JADE_PETRIFICATION,
                                      MSV_SPELL_AMETHYST_PETRIFICATION, MSV_SPELL_COBALT_PETRIFICATION};

// Largest effect radius of a spell, or `fallback` when the spell has none (same as MopMspShared.cpp ClampedRadius).
float SpellRadius(uint32 spellId, float fallback)
{
    float radius = 0.0f;
    if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId))
    {
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            radius = std::max(radius, spellInfo->Effects[i].CalcRadius());
    }

    return radius > 0.0f ? std::clamp(radius, 3.0f, 15.0f) : fallback;
}

// A point `safeDist` from (ox, oy) on the line through the bot. False when the bot is already that far.
bool SetAway(Player* bot, float ox, float oy, float safeDist, float& outX, float& outY)
{
    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();
    float const dist = std::hypot(bx - ox, by - oy);
    if (dist >= safeDist)
        return false;

    float ux, uy;
    if (dist < 0.1f)
    {
        ux = std::cos(bot->GetOrientation());
        uy = std::sin(bot->GetOrientation());
    }
    else
    {
        ux = (bx - ox) / dist;
        uy = (by - oy) / dist;
    }

    float const step = safeDist - dist + 1.0f;
    outX = bx + ux * step;
    outY = by + uy * step;
    return true;
}

bool IsPetrifying(Creature* guardian)
{
    for (uint32 const spellId : PetrificationSpells)
        if (guardian->HasAura(spellId))
            return true;

    return false;
}

// Cobalt Mine: the nearest mine the bot stands too close to.
bool CobaltMineHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> mines;
    bot->GetCreatureListWithEntryInGrid(mines, MSV_NPC_COBALT_MINE, 30.0f);
    if (mines.empty())
        return false;

    float const safe = SpellRadius(MSV_SPELL_COBALT_MINE_EXPLOSION, SG_MINE_FALLBACK_RADIUS) + 2.0f;
    Creature* nearest = nullptr;
    for (Creature* mine : mines)
    {
        if (!mine || !mine->IsAlive())
            continue;

        if (!nearest || bot->GetExactDist2d(mine) < bot->GetExactDist2d(nearest))
            nearest = mine;
    }

    if (!nearest || !SetAway(bot, nearest->GetPositionX(), nearest->GetPositionY(), safe, out.x, out.y))
        return false;

    out.kind = HazardKind::CobaltMine;
    return true;
}

// Amethyst Pool: area triggers of 116235 owned by the Amethyst guardian.
bool AmethystPoolHazard(Player* bot, Hazard& out)
{
    Creature* amethyst = bot->FindNearestCreature(MSV_NPC_AMETHYST, SG_SCAN);
    if (!amethyst)
        return false;

    std::list<AreaTrigger*> pools;
    amethyst->GetAreaTriggerList(pools, MSV_SPELL_AMETHYST_POOL);
    for (AreaTrigger* pool : pools)
    {
        if (!pool || !pool->IsInWorld())
            continue;

        if (SetAway(bot, pool->GetPositionX(), pool->GetPositionY(), SG_POOL_RADIUS + 1.5f, out.x, out.y))
        {
            out.kind = HazardKind::AmethystPool;
            return true;
        }
    }

    return false;
}

// Jasper Chains: walk toward the chained partner while farther apart than the spell allows. The script keeps the
// partner's guid inside the aura script (no getter), so the partner is the nearest other chained group member.
bool JasperChainsHazard(Player* bot, Hazard& out)
{
    if (!bot->HasAura(MSV_SPELL_JASPER_CHAINS))
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    Player* partner = nullptr;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive() || !member->IsInWorld() || member->GetMap() != bot->GetMap())
            continue;

        if (!member->HasAura(MSV_SPELL_JASPER_CHAINS))
            continue;

        if (!partner || bot->GetExactDist2d(member) < bot->GetExactDist2d(partner))
            partner = member;
    }

    if (!partner)
        return false;

    float range = SG_CHAINS_FALLBACK_RANGE;
    if (SpellInfo const* info = sSpellMgr->GetSpellInfo(MSV_SPELL_JASPER_CHAINS))
        if (info->Effects[0].BasePoints > 0)
            range = float(info->Effects[0].BasePoints);

    float const keep = std::max(range - 4.0f, 3.0f);
    float const dist = bot->GetExactDist2d(partner);
    if (dist <= keep)
        return false;

    // meet in the middle: each of the pair walks half way (both bots run this)
    float const step = (dist - keep) * 0.5f + 1.0f;
    float const ux = (partner->GetPositionX() - bot->GetPositionX()) / dist;
    float const uy = (partner->GetPositionY() - bot->GetPositionY()) / dist;
    out.kind = HazardKind::JasperChains;
    out.x = bot->GetPositionX() + ux * step;
    out.y = bot->GetPositionY() + uy * step;
    return true;
}

// --- Feng the Accursed ---

uint32 const FengDebuffs[] = {MSV_SPELL_LIGHTNING_LASH, MSV_SPELL_FLAMING_SPEAR, MSV_SPELL_ARCANE_SHOCK,
                              MSV_SPELL_SHADOWBURN};

// The Spell* of `spellId` while `unit` is casting or channeling it, else nullptr (MopMspShared.cpp CurrentCast).
Spell* CurrentCast(Unit* unit, uint32 spellId)
{
    if (!unit)
        return nullptr;

    Spell* spell = unit->FindCurrentSpellBySpellId(spellId);
    if (!spell)
        return nullptr;

    uint32 const state = spell->getState();
    if (state != SPELL_STATE_PREPARING && state != SPELL_STATE_CASTING)
        return nullptr;

    return spell;
}

Creature* FindFeng(Player* bot)
{
    Creature* feng = bot->FindNearestCreature(MSV_NPC_FENG, 100.0f);
    return feng && feng->IsInCombat() ? feng : nullptr;
}

// Sideways step out of a lane that starts at (ox, oy) and points along `facing` (MopMspShared.cpp EscapeFromArea
// with halfAngle 0). False when the bot is outside the lane.
bool EscapeFromLane(float ox, float oy, float facing, float halfWidth, float length, float margin, float bx,
                    float by, float& outX, float& outY)
{
    float const dx = bx - ox;
    float const dy = by - oy;
    float const fx = std::cos(facing);
    float const fy = std::sin(facing);
    float const forward = dx * fx + dy * fy;
    float const lateral = -dx * fy + dy * fx;

    if (forward < -halfWidth || forward > length + margin)
        return false;

    float const width = halfWidth + margin;
    float const absLateral = std::fabs(lateral);
    if (absLateral >= width)
        return false;

    float const side = lateral >= 0.0f ? 1.0f : -1.0f;
    float const step = width - absLateral + 1.0f;
    outX = bx - fy * side * step;
    outY = by + fx * side * step;
    return true;
}

// Arcane Velocity: damage grows with distance from Feng, so everybody stands on him while he channels.
bool FengVelocityHazard(Player* bot, Creature* feng, Hazard& out)
{
    if (!CurrentCast(feng, MSV_SPELL_ARCANE_VELOCITY))
        return false;

    float const dist = bot->GetExactDist2d(feng);
    if (dist <= FENG_VELOCITY_STACK)
        return false;

    float const step = dist - FENG_VELOCITY_STACK + 1.0f;
    out.kind = HazardKind::FengVelocity;
    out.x = bot->GetPositionX() + (feng->GetPositionX() - bot->GetPositionX()) / dist * step;
    out.y = bot->GetPositionY() + (feng->GetPositionY() - bot->GetPositionY()) / dist * step;
    return true;
}

// Epicenter: damage falls with distance from Feng, so everybody runs out while he channels.
bool FengEpicenterHazard(Player* bot, Creature* feng, Hazard& out)
{
    if (!CurrentCast(feng, MSV_SPELL_EPICENTER))
        return false;

    if (!SetAway(bot, feng->GetPositionX(), feng->GetPositionY(), FENG_EPICENTER_SAFE, out.x, out.y))
        return false;

    out.kind = HazardKind::FengEpicenter;
    return true;
}

// Lightning Fists: leave the lane of every Lightning Charge, and of Feng's facing while he casts it.
bool FengFistHazard(Player* bot, Creature* feng, Hazard& out)
{
    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();

    std::list<Creature*> charges;
    bot->GetCreatureListWithEntryInGrid(charges, MSV_NPC_LIGHTNING_CHARGE, 60.0f);
    for (Creature* charge : charges)
    {
        if (!charge || !charge->IsAlive())
            continue;

        if (EscapeFromLane(charge->GetPositionX(), charge->GetPositionY(), charge->GetOrientation(),
                           FENG_FIST_HALF_WIDTH, FENG_FIST_LENGTH, 2.0f, bx, by, out.x, out.y))
        {
            out.kind = HazardKind::FengFist;
            return true;
        }
    }

    // the cast: the charge leaves along Feng's facing (his victim stands in it and steps out once it spawns)
    if (CurrentCast(feng, MSV_SPELL_LIGHTNING_FISTS) && feng->GetVictim() != bot &&
        EscapeFromLane(feng->GetPositionX(), feng->GetPositionY(), feng->GetOrientation(), FENG_FIST_HALF_WIDTH,
                       FENG_FIST_LENGTH, 2.0f, bx, by, out.x, out.y))
    {
        out.kind = HazardKind::FengFist;
        return true;
    }

    return false;
}

// The nearest living group member other than the bot (optionally only those with / without `auraId`).
Player* NearestMember(Player* bot, uint32 auraId, bool withAura, float range)
{
    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    Player* best = nullptr;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive() || !member->IsInWorld() || member->GetMap() != bot->GetMap())
            continue;

        if (auraId && member->HasAura(auraId) != withAura)
            continue;

        float const dist = bot->GetExactDist2d(member);
        if (dist > range)
            continue;

        if (!best || dist < bot->GetExactDist2d(best))
            best = member;
    }

    return best;
}

// Wildfire Spark: the target leaves the group before the sparks land on its spot.
bool FengSparkTargetHazard(Player* bot, Creature* feng, Hazard& out)
{
    bool targeted = bot->HasAura(MSV_SPELL_WILDFIRE_SPARK);
    if (!targeted)
        if (Spell* spell = CurrentCast(feng, MSV_SPELL_WILDFIRE_SPARK))
            targeted = spell->m_targets.GetUnitTarget() == bot;

    if (!targeted)
        return false;

    Player* nearest = NearestMember(bot, 0, false, FENG_SPARK_SPREAD);
    if (!nearest || !SetAway(bot, nearest->GetPositionX(), nearest->GetPositionY(), FENG_SPARK_SPREAD, out.x, out.y))
        return false;

    out.kind = HazardKind::FengSparkTarget;
    return true;
}

// Wildfire: stay out of the fire sparks on the ground.
bool FengWildfireHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> sparks;
    bot->GetCreatureListWithEntryInGrid(sparks, MSV_NPC_WILDFIRE_SPARK, 25.0f);
    if (sparks.empty())
        return false;

    float const safe = SpellRadius(MSV_SPELL_WILDFIRE_FIRE_AURA, FENG_WILDFIRE_FALLBACK) + 2.5f;  // + the 1.5 yd circle
    for (Creature* spark : sparks)
    {
        if (!spark || !spark->IsAlive())
            continue;

        if (SetAway(bot, spark->GetPositionX(), spark->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = HazardKind::FengWildfire;
            return true;
        }
    }

    return false;
}

// Arcane Resonance: a marked player and everybody else keep apart (the damage grows per player hit).
bool FengResonanceHazard(Player* bot, Hazard& out)
{
    float const safe = SpellRadius(MSV_SPELL_ARCANE_RESONANCE_DAMAGE, FENG_RESONANCE_FALLBACK) + 2.0f;
    Player* nearest = bot->HasAura(MSV_SPELL_ARCANE_RESONANCE)
                          ? NearestMember(bot, 0, false, safe)                            // marked: away from all
                          : NearestMember(bot, MSV_SPELL_ARCANE_RESONANCE, true, safe);  // others: away from marked
    if (!nearest || !SetAway(bot, nearest->GetPositionX(), nearest->GetPositionY(), safe, out.x, out.y))
        return false;

    out.kind = HazardKind::FengResonance;
    return true;
}

bool FengHazard(Player* bot, Hazard& out)
{
    Creature* feng = FindFeng(bot);
    if (!feng)
        return false;

    // Velocity / Epicenter first: they are raid-wide and the right spot is clear; then the lane, then spreading.
    return FengVelocityHazard(bot, feng, out) || FengEpicenterHazard(bot, feng, out) ||
           FengFistHazard(bot, feng, out) || FengSparkTargetHazard(bot, feng, out) || FengWildfireHazard(bot, out) ||
           FengResonanceHazard(bot, out);
}

// --- Gara'jal the Spiritbinder ---

Creature* FindGarajal(Player* bot)
{
    Creature* garajal = bot->FindNearestCreature(MSV_NPC_GARAJAL, 120.0f);
    return garajal && garajal->IsInCombat() ? garajal : nullptr;
}

bool CrossedOver(Player* player) { return player->HasAura(MSV_SPELL_CROSSED_OVER); }

// May this player be sent over by the totem? DPS only, no Voodoo Doll, not already over, no heroic Frail Soul.
bool TotemCandidate(Player* player)
{
    return player && player->IsAlive() && player->IsInWorld() && PlayerBotSpec::IsDps(player) &&
           !PlayerBotSpec::IsTank(player) && !PlayerBotSpec::IsHeal(player) && !player->HasAura(MSV_SPELL_VOODOO_DOLL) &&
           !CrossedOver(player) && !player->HasAura(MSV_SPELL_FRAIL_SOUL) && !player->HasAura(MSV_SPELL_BANISHMENT);
}

// The team: ranged DPS first, then melee, in group order, so every bot computes the same list.
std::vector<Player*> TotemTeam(Player* bot, Creature* totem)
{
    std::vector<Player*> team;
    Group* group = bot->GetGroup();
    if (!group)
        return team;

    size_t const size = group->GetMembersCount() > 10 ? GJ_TEAM_SIZE_25 : GJ_TEAM_SIZE_10;
    for (bool const ranged : {true, false})
    {
        for (GroupReference* ref = group->GetFirstMember(); ref && team.size() < size; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (!TotemCandidate(member) || member->GetMap() != bot->GetMap() || member->GetExactDist2d(totem) > 80.0f)
                continue;

            if (PlayerBotSpec::IsRangedDps(member) == ranged)
                team.push_back(member);
        }
    }

    return team;
}

bool GarajalTotemHazard(Player* bot, Hazard& out)
{
    TotemPlan const plan = ComputeTotemPlan(bot);
    Creature* totem = plan.totem.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(plan.totem);
    if (!totem)
        return false;

    if (plan.onTeam)
    {
        float const dist = bot->GetExactDist2d(totem);
        if (dist <= GJ_TOTEM_GATHER)
            return false;

        float const step = dist - GJ_TOTEM_GATHER + 0.5f;
        out.kind = HazardKind::GarajalTotemGather;
        out.x = bot->GetPositionX() + (totem->GetPositionX() - bot->GetPositionX()) / dist * step;
        out.y = bot->GetPositionY() + (totem->GetPositionY() - bot->GetPositionY()) / dist * step;
        return true;
    }

    // a Voodoo Doll holder is never taken, so only the others keep out
    if (bot->HasAura(MSV_SPELL_VOODOO_DOLL))
        return false;

    if (!SetAway(bot, totem->GetPositionX(), totem->GetPositionY(), GJ_TOTEM_KEEP_OUT, out.x, out.y))
        return false;

    out.kind = HazardKind::GarajalTotemKeepOut;
    return true;
}

// --- The Spirit Kings ---

// Sideways step out of a cone of half angle `halfAngle` that starts at (ox, oy) along `facing`
// (MopMspShared.cpp EscapeFromArea). False when the bot is outside it.
bool EscapeFromCone(float ox, float oy, float facing, float halfAngle, float length, float margin, float bx, float by,
                    float& outX, float& outY)
{
    float const dx = bx - ox;
    float const dy = by - oy;
    float const fx = std::cos(facing);
    float const fy = std::sin(facing);
    float const forward = dx * fx + dy * fy;
    float const lateral = -dx * fy + dy * fx;

    if (forward < -2.0f || forward > length + margin)
        return false;

    float const width = 2.0f + std::max(forward, 0.0f) * std::tan(halfAngle) + margin;
    float const absLateral = std::fabs(lateral);
    if (absLateral >= width)
        return false;

    // a wide cone: stepping behind the caster is shorter than walking out sideways
    if (forward < width - absLateral)
    {
        outX = bx - fx * (forward + 3.0f);
        outY = by - fy * (forward + 3.0f);
        return true;
    }

    float const side = lateral >= 0.0f ? 1.0f : -1.0f;
    float const step = width - absLateral + 1.0f;
    outX = bx - fy * side * step;
    outY = by + fx * side * step;
    return true;
}

bool SkAnnihilateHazard(Player* bot, Hazard& out)
{
    Creature* qiang = bot->FindNearestCreature(MSV_NPC_QIANG, 100.0f);
    if (!qiang || !CurrentCast(qiang, MSV_SPELL_ANNIHILATE))
        return false;

    if (!EscapeFromCone(qiang->GetPositionX(), qiang->GetPositionY(), qiang->GetOrientation(), SK_ANNIHILATE_HALF_ANGLE,
                        SK_ANNIHILATE_LENGTH, 2.0f, bot->GetPositionX(), bot->GetPositionY(), out.x, out.y))
        return false;

    out.kind = HazardKind::SkAnnihilate;
    return true;
}

bool SkVolleyHazard(Player* bot, Hazard& out)
{
    Creature* subetai = bot->FindNearestCreature(MSV_NPC_SUBETAI, 120.0f);
    if (!subetai)
        return false;

    // the three volleys follow each other within 50 ms, so the widest cone of the run is the one to leave
    float halfAngle = 0.0f;
    if (CurrentCast(subetai, MSV_SPELL_VOLLEY_1))
        halfAngle = float(M_PI) / 3.0f;
    else if (CurrentCast(subetai, MSV_SPELL_VOLLEY_2))
        halfAngle = float(M_PI) / 8.0f;
    else if (CurrentCast(subetai, MSV_SPELL_VOLLEY_3))
        halfAngle = float(M_PI) / 12.0f;

    if (halfAngle <= 0.0f)
        return false;

    if (!EscapeFromCone(subetai->GetPositionX(), subetai->GetPositionY(), subetai->GetOrientation(), halfAngle,
                        SK_VOLLEY_LENGTH, 2.0f, bot->GetPositionX(), bot->GetPositionY(), out.x, out.y))
        return false;

    out.kind = HazardKind::SkVolley;
    return true;
}

bool SkFlankingHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> mogus;
    bot->GetCreatureListWithEntryInGrid(mogus, MSV_NPC_FLANKING_MOGU, 90.0f);
    for (Creature* mogu : mogus)
    {
        // idle ones stand around the room as ghosts; the charging ones lose the ghost visual and run straight
        if (!mogu || !mogu->IsAlive() || mogu->HasAura(MSV_SPELL_GHOST_VISUAL) || !mogu->isMoving())
            continue;

        if (EscapeFromLane(mogu->GetPositionX(), mogu->GetPositionY(), mogu->GetOrientation(), SK_FLANKING_HALF_WIDTH,
                           SK_FLANKING_LENGTH, 2.0f, bot->GetPositionX(), bot->GetPositionY(), out.x, out.y))
        {
            out.kind = HazardKind::SkFlanking;
            return true;
        }
    }

    return false;
}

bool SkShadowHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> shadows;
    bot->GetCreatureListWithEntryInGrid(shadows, MSV_NPC_UNDYING_SHADOW, 40.0f);
    if (shadows.empty())
        return false;

    // fixated: kite the shadow that chases this bot
    if (Aura* fixate = bot->GetAura(MSV_SPELL_SK_FIXATE))
    {
        for (Creature* shadow : shadows)
        {
            if (!shadow || !shadow->IsAlive() || shadow->GetGUID() != fixate->GetCasterGUID())
                continue;

            if (SetAway(bot, shadow->GetPositionX(), shadow->GetPositionY(), SK_SHADOW_KITE, out.x, out.y))
            {
                out.kind = HazardKind::SkShadowKite;
                return true;
            }
        }
    }

    // everybody: out of the shadow's damage aura and out of its pool
    for (Creature* shadow : shadows)
    {
        if (!shadow || !shadow->IsAlive())
            continue;

        uint32 const aura = shadow->HasAura(MSV_SPELL_COALESCING_SHADOW_DOT) ? MSV_SPELL_COALESCING_SHADOW_DOT
                                                                             : MSV_SPELL_UNDYING_SHADOW_DOT;
        float const safe = SpellRadius(aura, SK_SHADOW_FALLBACK_RADIUS) + 2.0f;
        if (SetAway(bot, shadow->GetPositionX(), shadow->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = HazardKind::SkShadow;
            return true;
        }
    }

    return false;
}

bool SpiritKingsHazard(Player* bot, Hazard& out)
{
    return SkAnnihilateHazard(bot, out) || SkVolleyHazard(bot, out) || SkFlankingHazard(bot, out) ||
           SkShadowHazard(bot, out);
}

// --- Elegon ---

float DistToCenter(WorldObject const* obj)
{
    return std::hypot(obj->GetPositionX() - EL_CENTER_X, obj->GetPositionY() - EL_CENTER_Y);
}

Creature* FindElegon(Player* bot)
{
    Creature* elegon = bot->FindNearestCreature(MSV_NPC_ELEGON, 150.0f);
    return elegon && elegon->IsAlive() && elegon->IsInCombat() ? elegon : nullptr;
}

bool ElegonPhase3(Creature* elegon) { return elegon && elegon->HasAura(MSV_SPELL_UNSTABLE_ENERGY); }

bool ProtectorDying(Creature* protector)
{
    return CurrentCast(protector, MSV_SPELL_TOTAL_ANNIHILATION) || protector->GetHealthPct() <= 3.0f;
}

// An Empyreal Focus with its wall up: attackable and not waiting for its partner.
bool FocusActive(Creature* focus)
{
    return focus && focus->IsAlive() && !focus->HasAura(MSV_SPELL_FOCUS_DISABLED) &&
           !focus->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
}

std::vector<Creature*> FindFoci(Player* bot)
{
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, MSV_NPC_EMPYREAL_FOCUS, 150.0f);
    std::vector<Creature*> foci(found.begin(), found.end());
    std::sort(foci.begin(), foci.end(), [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });
    return foci;
}

// The focus across the centre from `focus` (the one its wall joins).
Creature* FocusPartner(std::vector<Creature*> const& foci, Creature* focus)
{
    float const mx = 2.0f * EL_CENTER_X - focus->GetPositionX();
    float const my = 2.0f * EL_CENTER_Y - focus->GetPositionY();
    Creature* best = nullptr;
    float bestDist = 0.0f;
    for (Creature* other : foci)
    {
        if (other == focus)
            continue;

        float const d = std::hypot(other->GetPositionX() - mx, other->GetPositionY() - my);
        if (!best || d < bestDist)
        {
            best = other;
            bestDist = d;
        }
    }

    return best;
}

bool ElegonHazard(Player* bot, Hazard& out)
{
    Creature* elegon = FindElegon(bot);
    if (!elegon)
        return false;

    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();

    // phase 3: the floor is gone, keep to the outer ring
    if (ElegonPhase3(elegon) && DistToCenter(bot) < EL_FLOORLESS_TRIGGER &&
        SetAway(bot, EL_CENTER_X, EL_CENTER_Y, EL_FLOORLESS_SAFE, out.x, out.y))
    {
        out.kind = HazardKind::ElFloorless;
        return true;
    }

    // a dying Celestial Protector: everybody out of Total Annihilation
    std::list<Creature*> protectors;
    bot->GetCreatureListWithEntryInGrid(protectors, MSV_NPC_CELESTIAL_PROTECTOR, 60.0f);
    for (Creature* protector : protectors)
    {
        if (!protector || !protector->IsAlive() || !ProtectorDying(protector))
            continue;

        float const safe = SpellRadius(MSV_SPELL_TOTAL_ANNIHILATION_EFF, EL_ANNIHILATION_FALLBACK_RADIUS) + 3.0f;
        if (SetAway(bot, protector->GetPositionX(), protector->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = HazardKind::ElAnnihilation;
            return true;
        }
    }

    // Celestial Breath: only the tank stands in front
    if (!PlayerBotSpec::IsTank(bot) && CurrentCast(elegon, MSV_SPELL_CELESTIAL_BREATH) &&
        EscapeFromCone(elegon->GetPositionX(), elegon->GetPositionY(), elegon->GetOrientation(), EL_BREATH_HALF_ANGLE,
                       EL_BREATH_LENGTH, 2.0f, bx, by, out.x, out.y))
    {
        out.kind = HazardKind::ElBreath;
        return true;
    }

    // phase 3: the walls of lightning run from each live focus through the centre
    if (ElegonPhase3(elegon))
    {
        for (Creature* focus : FindFoci(bot))
        {
            if (!FocusActive(focus))
                continue;

            float const facing =
                std::atan2(EL_CENTER_Y - focus->GetPositionY(), EL_CENTER_X - focus->GetPositionX());
            if (EscapeFromLane(focus->GetPositionX(), focus->GetPositionY(), facing, EL_WALL_HALF_WIDTH,
                               2.0f * DistToCenter(focus), 1.5f, bx, by, out.x, out.y))
            {
                out.kind = HazardKind::ElWall;
                return true;
            }
        }
    }

    return false;
}

// Phase 2 and 3 targets, and the protector once it is off the platform.
ObjectGuid ElegonFocusTarget(Player* bot)
{
    Creature* elegon = FindElegon(bot);
    if (!elegon)
        return ObjectGuid::Empty;

    // Draw Power: the Energy Charge closest to reaching its focus
    std::list<Creature*> charges;
    bot->GetCreatureListWithEntryInGrid(charges, MSV_NPC_ENERGY_CHARGE, 100.0f);
    Creature* charge = nullptr;
    for (Creature* c : charges)
        if (c && c->IsAlive() && (!charge || DistToCenter(c) > DistToCenter(charge)))
            charge = c;

    if (charge)
        return charge->GetGUID();

    // phase 3: the pair with the weakest live focus, half of the damage dealers on each side
    if (ElegonPhase3(elegon))
    {
        std::vector<Creature*> foci = FindFoci(bot);
        Creature* weakest = nullptr;
        for (Creature* focus : foci)
            if (FocusActive(focus) && (!weakest || focus->GetHealthPct() < weakest->GetHealthPct()))
                weakest = focus;

        if (!weakest)
            return ObjectGuid::Empty;

        Creature* partner = FocusPartner(foci, weakest);
        if (!FocusActive(partner))
            return weakest->GetGUID();

        Creature* first = weakest->GetGUID() < partner->GetGUID() ? weakest : partner;
        Creature* second = first == weakest ? partner : weakest;
        return (bot->GetGUID().GetCounter() % 2 == 0 ? first : second)->GetGUID();
    }

    // phase 1: a protector the off-tank has dragged off the platform
    std::list<Creature*> protectors;
    bot->GetCreatureListWithEntryInGrid(protectors, MSV_NPC_CELESTIAL_PROTECTOR, 100.0f);
    for (Creature* protector : protectors)
        if (protector && protector->IsAlive() && !ProtectorDying(protector) &&
            DistToCenter(protector) > EL_PLATFORM_RADIUS)
            return protector->GetGUID();

    return ObjectGuid::Empty;
}

// --- Will of the Emperor ---

bool ArcWindingUp(Creature* boss)
{
    for (uint32 spell : {MSV_SPELL_ARC_WINDUP_LEFT, MSV_SPELL_ARC_WINDUP_RIGHT, MSV_SPELL_ARC_WINDUP_CENTER})
        if (CurrentCast(boss, spell) || boss->HasAura(spell))
            return true;

    return false;
}

std::vector<Creature*> FindEmperorBosses(Player* bot)
{
    std::vector<Creature*> bosses;
    for (uint32 entry : {MSV_NPC_QIN_XI, MSV_NPC_JAN_XI})
        if (Creature* boss = bot->FindNearestCreature(entry, 120.0f))
            if (boss->IsAlive() && boss->IsInCombat())
                bosses.push_back(boss);

    return bosses;
}

bool WillOfTheEmperorHazard(Player* bot, Hazard& out)
{
    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();

    // Devastating Arc: the boss already faces where it will sweep (tank included, it is not aimed at the tank)
    for (Creature* boss : FindEmperorBosses(bot))
    {
        if (!ArcWindingUp(boss))
            continue;

        if (EscapeFromCone(boss->GetPositionX(), boss->GetPositionY(), boss->GetOrientation(), WE_ARC_HALF_ANGLE,
                           WE_ARC_LENGTH, 2.0f, bx, by, out.x, out.y))
        {
            out.kind = HazardKind::WeArc;
            return true;
        }
    }

    // Energizing Smash: everybody but Strength's own target keeps out of the circle in front of it
    std::list<Creature*> strengths;
    bot->GetCreatureListWithEntryInGrid(strengths, MSV_NPC_EMPEROR_STRENGTH, 60.0f);
    for (Creature* strength : strengths)
    {
        if (!strength || !strength->IsAlive() || !strength->IsInCombat() || strength->GetVictim() == bot)
            continue;

        float radius = WE_SMASH_RADIUS;
        if (Aura* energized = strength->GetAura(MSV_SPELL_ENERGIZED))
            radius += float(energized->GetStackAmount());

        float const cx = strength->GetPositionX() + WE_SMASH_OFFSET * std::cos(strength->GetOrientation());
        float const cy = strength->GetPositionY() + WE_SMASH_OFFSET * std::sin(strength->GetOrientation());
        if (SetAway(bot, cx, cy, radius + 2.0f, out.x, out.y))
        {
            out.kind = HazardKind::WeSmash;
            return true;
        }
    }

    return false;
}

std::vector<Player*> AssistTanks(Player* bot)
{
    std::vector<Player*> tanks;
    for (uint8 i = 0; i < 4; ++i)
    {
        Player* tank = EncounterHelpers::GetGroupAssistTank(bot, i);
        if (!tank)
            break;

        if (std::find(tanks.begin(), tanks.end(), tank) == tanks.end())
            tanks.push_back(tank);
    }

    return tanks;
}
}  // namespace

std::vector<Creature*> FindGuardians(Player* bot)
{
    std::vector<Creature*> guardians;
    for (uint32 const entry : GuardianEntries)
    {
        Creature* guardian = bot->FindNearestCreature(entry, SG_SCAN);
        if (guardian && guardian->IsAlive() && guardian->IsInCombat())
            guardians.push_back(guardian);
    }

    return guardians;
}

Creature* PetrifyingGuardian(std::vector<Creature*> const& guardians)
{
    for (Creature* guardian : guardians)
        if (IsPetrifying(guardian))
            return guardian;

    return nullptr;
}

bool ComputeHazard(Player* bot, Hazard& out)
{
    out = Hazard();
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID)
        return false;

    // most urgent first: a mine explodes, a pool ticks, chains ramp up
    return CobaltMineHazard(bot, out) || AmethystPoolHazard(bot, out) || JasperChainsHazard(bot, out) ||
           FengHazard(bot, out) || GarajalTotemHazard(bot, out) || SpiritKingsHazard(bot, out) ||
           ElegonHazard(bot, out) || WillOfTheEmperorHazard(bot, out);
}

TankPlan ComputeTankPlan(Player* bot)
{
    TankPlan plan;
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID || !PlayerBotSpec::IsTank(bot))
        return plan;

    // Will of the Emperor: the main tank holds Qin-Xi and the first off-tank Jan-Xi (not during a Devastating Combo,
    // which ignores taunts)
    std::vector<Creature*> const emperorBosses = FindEmperorBosses(bot);
    if (!emperorBosses.empty())
    {
        Player* mainTank = EncounterHelpers::GetGroupMainTank(bot);
        std::vector<Player*> const assistTanks = AssistTanks(bot);
        if (!mainTank || assistTanks.empty())
            return plan;

        uint32 entry = 0;
        if (bot == mainTank)
            entry = MSV_NPC_QIN_XI;
        else if (bot == assistTanks.front())
            entry = MSV_NPC_JAN_XI;

        for (Creature* boss : emperorBosses)
            if (boss->GetEntry() == entry && boss->GetVictim() != bot && !ArcWindingUp(boss))
                plan.target = boss->GetGUID();

        return plan;
    }

    // Elegon: the first off-tank takes each Celestial Protector and holds it off the platform
    if (FindElegon(bot))
    {
        std::vector<Player*> const assistTanks = AssistTanks(bot);
        if (assistTanks.empty() || assistTanks.front() != bot)
            return plan;

        std::list<Creature*> protectors;
        bot->GetCreatureListWithEntryInGrid(protectors, MSV_NPC_CELESTIAL_PROTECTOR, 100.0f);
        Creature* mine = nullptr;
        for (Creature* protector : protectors)
        {
            if (!protector || !protector->IsAlive() || ProtectorDying(protector) ||
                protector->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE))
                continue;

            if (protector->GetVictim() != bot)
            {
                plan.target = protector->GetGUID();
                return plan;
            }

            mine = protector;
        }

        if (mine && DistToCenter(mine) < EL_PLATFORM_RADIUS + 2.0f)
        {
            // straight out from the centre, through where the bot stands
            float const d = std::max(DistToCenter(bot), 0.1f);
            plan.target = mine->GetGUID();
            plan.separate = true;
            plan.x = EL_CENTER_X + (bot->GetPositionX() - EL_CENTER_X) / d * EL_PROTECTOR_SPOT;
            plan.y = EL_CENTER_Y + (bot->GetPositionY() - EL_CENTER_Y) / d * EL_PROTECTOR_SPOT;
        }

        return plan;
    }

    std::vector<Creature*> guardians = FindGuardians(bot);
    if (guardians.size() < 2)
        return plan;

    Player* mainTank = EncounterHelpers::GetGroupMainTank(bot);
    std::vector<Player*> assistTanks = AssistTanks(bot);
    if (!mainTank || assistTanks.empty())
        return plan;  // a single tank holds everything: leave it to the generic tank code

    // Main tank pair: the petrifying guardian (else the one already on the main tank) + the lowest-energy other one.
    Creature* anchor = PetrifyingGuardian(guardians);
    bool const petrifying = anchor != nullptr;
    if (!anchor)
    {
        for (Creature* guardian : guardians)
            if (guardian->GetVictim() == mainTank)
                anchor = guardian;
    }

    if (!anchor)
        anchor = guardians.front();

    std::vector<Creature*> mainSet = {anchor};
    if (petrifying)
    {
        Creature* partner = nullptr;
        for (Creature* guardian : guardians)
        {
            if (guardian == anchor)
                continue;

            if (!partner || guardian->GetPower(POWER_ENERGY) < partner->GetPower(POWER_ENERGY))
                partner = guardian;
        }

        if (partner)
            mainSet.push_back(partner);
    }

    std::vector<Creature*> rest;
    for (Creature* guardian : guardians)
        if (std::find(mainSet.begin(), mainSet.end(), guardian) == mainSet.end())
            rest.push_back(guardian);

    // fixed order so every bot computes the same split
    std::sort(rest.begin(), rest.end(), [](Creature* a, Creature* b) { return a->GetEntry() < b->GetEntry(); });

    std::vector<Creature*> mine;
    if (bot == mainTank)
        mine = mainSet;
    else
    {
        auto const it = std::find(assistTanks.begin(), assistTanks.end(), bot);
        if (it == assistTanks.end())
            return plan;

        size_t const index = size_t(it - assistTanks.begin());
        for (size_t i = 0; i < rest.size(); ++i)
            if (i % assistTanks.size() == index)
                mine.push_back(rest[i]);
    }

    if (mine.empty())
        return plan;

    // pick up first: the first of my guardians that is not on me
    for (Creature* guardian : mine)
    {
        if (guardian->GetVictim() != bot)
        {
            plan.target = guardian->GetGUID();
            return plan;
        }
    }

    plan.target = mine.front()->GetGUID();
    if (bot == mainTank)
        return plan;

    // all mine are on me: drag them away from the nearest guardian that is not mine
    Creature* foreign = nullptr;
    for (Creature* guardian : guardians)
    {
        if (std::find(mine.begin(), mine.end(), guardian) != mine.end())
            continue;

        if (!foreign || bot->GetExactDist2d(guardian) < bot->GetExactDist2d(foreign))
            foreign = guardian;
    }

    if (!foreign)
        return plan;

    bool tooClose = false;
    for (Creature* guardian : mine)
        if (guardian->GetExactDist2d(foreign) < SG_SEPARATE_TRIGGER)
            tooClose = true;

    if (tooClose && SetAway(bot, foreign->GetPositionX(), foreign->GetPositionY(), SG_SEPARATE_DIST, plan.x, plan.y))
        plan.separate = true;

    return plan;
}

ObjectGuid ComputeFocusTarget(Player* bot)
{
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID)
        return ObjectGuid::Empty;

    // Gara'jal: over in the spirit world, kill the Shadowy Minions; on the ready totem team, kill the totem
    if (CrossedOver(bot))
    {
        if (Creature* minion = bot->FindNearestCreature(MSV_NPC_SHADOWY_MINION_SPIRIT, 80.0f))
            return minion->GetGUID();

        return ObjectGuid::Empty;
    }

    TotemPlan const totemPlan = ComputeTotemPlan(bot);
    if (totemPlan.onTeam && totemPlan.ready)
        return totemPlan.totem;

    // Will of the Emperor: Emperor's Rage has no armour and hunts a random player
    if (Creature* rage = bot->FindNearestCreature(MSV_NPC_EMPEROR_RAGE, 60.0f))
        if (rage->IsInCombat() && bot->IsValidAttackTarget(rage))
            return rage->GetGUID();

    // Elegon: Energy Charges, Empyreal Foci, or a protector off the platform
    ObjectGuid const elegonTarget = ElegonFocusTarget(bot);
    if (!elegonTarget.IsEmpty())
        return elegonTarget;

    // Spirit Kings: free a pinned player first
    if (Creature* arrow = bot->FindNearestCreature(MSV_NPC_PINNING_ARROW, 60.0f))
        return arrow->GetGUID();

    std::vector<Creature*> guardians = FindGuardians(bot);
    if (guardians.empty())
        return ObjectGuid::Empty;

    Creature* best = nullptr;
    for (Creature* guardian : guardians)
    {
        if (guardian->HasAura(MSV_SPELL_SOLID_STONE))
            continue;

        if (!best || bot->GetExactDist2d(guardian) < bot->GetExactDist2d(best))
            best = guardian;
    }

    if (!best)
        best = PetrifyingGuardian(guardians);

    return best ? best->GetGUID() : ObjectGuid::Empty;
}
uint8 FengDebuffStacks(Unit* unit)
{
    if (!unit)
        return 0;

    uint8 stacks = 0;
    for (uint32 const spellId : FengDebuffs)
        if (Aura* aura = unit->GetAura(spellId))
            stacks = std::max<uint8>(stacks, aura->GetStackAmount());

    return stacks;
}

bool FengShouldTaunt(Player* bot)
{
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID || !PlayerBotSpec::IsTank(bot))
        return false;

    Creature* feng = FindFeng(bot);
    if (!feng)
        return false;

    Unit* victim = feng->GetVictim();
    if (!victim || victim == bot)
        return false;

    // Feng on a non-tank: whoever is a tank picks him up (the class "lose aggro" taunt handles it too)
    Player* victimPlayer = victim->ToPlayer();
    if (!victimPlayer || !PlayerBotSpec::IsTank(victimPlayer))
        return true;

    return FengDebuffStacks(victim) >= FENG_SWAP_STACKS && FengDebuffStacks(bot) == 0;
}

bool FengBlockTaunt(Player* bot)
{
    if (!bot || bot->GetMapId() != MSV_MAP_ID || !PlayerBotSpec::IsTank(bot))
        return false;

    Creature* feng = FindFeng(bot);
    if (!feng)
        return false;

    Unit* victim = feng->GetVictim();
    if (!victim || victim == bot)
        return false;

    Player* victimPlayer = victim->ToPlayer();
    if (!victimPlayer || !PlayerBotSpec::IsTank(victimPlayer))
        return false;

    return !FengShouldTaunt(bot);
}

TotemPlan ComputeTotemPlan(Player* bot)
{
    TotemPlan plan;
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID || CrossedOver(bot))
        return plan;

    Creature* garajal = FindGarajal(bot);
    if (!garajal || garajal->HasAura(MSV_SPELL_GARAJAL_FRENZY))
        return plan;  // frenzied: the totem sends nobody over any more, burn the boss

    Creature* totem = bot->FindNearestCreature(MSV_NPC_SPIRIT_TOTEM, 100.0f);
    if (!totem)
        return plan;

    plan.totem = totem->GetGUID();
    std::vector<Player*> team = TotemTeam(bot, totem);
    plan.onTeam = std::find(team.begin(), team.end(), bot) != team.end();
    if (team.empty())
        return plan;

    plan.ready = true;
    for (Player* member : team)
        if (member->GetExactDist2d(totem) > GJ_TOTEM_READY)
            plan.ready = false;

    return plan;
}

bool ShouldReturnSoul(Player* bot)
{
    if (!bot || !bot->IsAlive() || !CrossedOver(bot))
        return false;

    // give the phase change a moment before deciding the spirit world is empty
    if (Aura* aura = bot->GetAura(MSV_SPELL_CROSSED_OVER))
        if (aura->GetMaxDuration() > 0 && aura->GetMaxDuration() - aura->GetDuration() < 3000)
            return false;

    // creatures of the spirit world are only visible from it, so this finds the ones still to kill
    return !bot->FindNearestCreature(MSV_NPC_SHADOWY_MINION_SPIRIT, 80.0f) &&
           !bot->FindNearestCreature(MSV_NPC_SEVERER_OF_SOULS, 80.0f);
}

bool GarajalShouldTaunt(Player* bot)
{
    if (!bot || !bot->IsAlive() || bot->GetMapId() != MSV_MAP_ID || !PlayerBotSpec::IsTank(bot) ||
        bot->HasAura(MSV_SPELL_BANISHMENT) || CrossedOver(bot))
        return false;

    Creature* garajal = FindGarajal(bot);
    if (!garajal)
        return false;

    Unit* victim = garajal->GetVictim();
    if (!victim || victim == bot)
        return false;

    Player* victimPlayer = victim->ToPlayer();
    return !victimPlayer || !PlayerBotSpec::IsTank(victimPlayer) || victimPlayer->HasAura(MSV_SPELL_BANISHMENT);
}

bool GarajalBlockTaunt(Player* bot)
{
    if (!bot || bot->GetMapId() != MSV_MAP_ID || !PlayerBotSpec::IsTank(bot))
        return false;

    Creature* garajal = FindGarajal(bot);
    if (!garajal)
        return false;

    Unit* victim = garajal->GetVictim();
    if (!victim || victim == bot)
        return false;

    Player* victimPlayer = victim->ToPlayer();
    if (!victimPlayer || !PlayerBotSpec::IsTank(victimPlayer))
        return false;

    return !GarajalShouldTaunt(bot);
}

GuidVector ComputeExclusions(Player* bot)
{
    GuidVector exclusions;
    TotemPlan const plan = ComputeTotemPlan(bot);
    if (!plan.totem.IsEmpty() && !(plan.onTeam && plan.ready))
        exclusions.push_back(plan.totem);

    // Elegon: a Celestial Protector is shielded on the platform; a dying one cannot be hit
    if (FindElegon(bot))
    {
        std::list<Creature*> protectors;
        bot->GetCreatureListWithEntryInGrid(protectors, MSV_NPC_CELESTIAL_PROTECTOR, 100.0f);
        for (Creature* protector : protectors)
            if (protector && protector->IsAlive() && !PlayerBotSpec::IsTank(bot) &&
                (ProtectorDying(protector) || DistToCenter(protector) <= EL_PLATFORM_RADIUS))
                exclusions.push_back(protector->GetGUID());
    }

    // Meng under Cowardice with a lot of rage reflects the damage: the damage dealers stop hitting him
    if (!PlayerBotSpec::IsTank(bot))
        if (Creature* meng = bot->FindNearestCreature(MSV_NPC_MENG, 100.0f))
            if (meng->HasAura(MSV_SPELL_COWARDICE) && meng->GetPower(POWER_RAGE) >= int32(SK_COWARDICE_RAGE_STOP))
                exclusions.push_back(meng->GetGUID());

    return exclusions;
}
}  // namespace MopMsv
