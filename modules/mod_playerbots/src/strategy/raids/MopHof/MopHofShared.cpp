/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MopHofShared.h"

#include "Creature.h"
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
#include <vector>

namespace MopHof
{
namespace
{
float SpellRadius(uint32 spellId, float fallback)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info)
        return fallback;

    for (SpellEffectInfo const& effect : info->GetEffects())
    {
        float const radius = effect.CalcRadius();
        if (radius > 0.0f)
            return radius;
    }

    return fallback;
}

// Sideways step out of a lane of half width `halfWidth` that starts at (ox, oy) and runs `length` along `facing`.
bool EscapeFromLane(float ox, float oy, float facing, float halfWidth, float length, float margin, float bx, float by,
                    float& outX, float& outY)
{
    float const dx = bx - ox;
    float const dy = by - oy;
    float const fx = std::cos(facing);
    float const fy = std::sin(facing);
    float const forward = dx * fx + dy * fy;
    float const lateral = -dx * fy + dy * fx;
    if (forward < -halfWidth || forward > length)
        return false;

    float const width = halfWidth + margin;
    if (std::fabs(lateral) >= width)
        return false;

    float const side = lateral >= 0.0f ? 1.0f : -1.0f;
    float const step = width - std::fabs(lateral) + 1.0f;
    outX = bx - fy * side * step;
    outY = by + fx * side * step;
    return true;
}

Creature* FindZorlok(Player* bot)
{
    Creature* zorlok = bot->FindNearestCreature(HOF_NPC_ZORLOK, 150.0f);
    return zorlok && zorlok->IsAlive() && zorlok->IsInCombat() ? zorlok : nullptr;
}

// On the gassed floor: climb back onto the platform Zor'lok is at.
bool ZorlokPheromonesHazard(Player* bot, Creature* zorlok, Hazard& out)
{
    if (!bot->HasAura(HOF_SPELL_PHEROMONES_OF_ZEAL))
        return false;

    int best = 0;
    float bestDist = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        float const d = std::hypot(zorlok->GetPositionX() - ZL_PLATFORM_X[i], zorlok->GetPositionY() - ZL_PLATFORM_Y[i]);
        if (i == 0 || d < bestDist)
        {
            best = i;
            bestDist = d;
        }
    }

    out.kind = HazardKind::ZlPheromones;
    out.x = ZL_PLATFORM_X[best];
    out.y = ZL_PLATFORM_Y[best];
    return true;
}

// Force and Verve: every group member gets a Noise Cancelling zone, a zone's capacity at a time, in a fixed order so
// every bot computes the same split.
bool ZorlokNoiseZoneHazard(Player* bot, Creature* zorlok, Hazard& out)
{
    std::list<AreaTrigger*> found;
    zorlok->GetAreaTriggerList(found, HOF_SPELL_NOISE_CANCELLING_ZONE);
    std::vector<AreaTrigger*> zones(found.begin(), found.end());
    if (zones.empty())
        return false;

    std::sort(zones.begin(), zones.end(), [](AreaTrigger* a, AreaTrigger* b) { return a->GetGUID() < b->GetGUID(); });

    std::vector<Player*> members;
    if (Group* group = bot->GetGroup())
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && member->IsAlive() && member->GetMapId() == bot->GetMapId() && member->IsWithinDist(zorlok, 80.0f))
                members.push_back(member);
        }
    }

    if (members.empty())
        members.push_back(bot);

    std::sort(members.begin(), members.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
    auto const it = std::find(members.begin(), members.end(), bot);
    if (it == members.end())
        return false;

    uint32 const capacity = bot->GetMap()->Is25ManRaid() ? ZL_ZONE_CAPACITY_25 : ZL_ZONE_CAPACITY_10;
    size_t const zoneIndex = size_t(it - members.begin()) / capacity;
    if (zoneIndex >= zones.size())
        return false;  // more players than places: stay put and heal through it

    AreaTrigger* zone = zones[zoneIndex];
    if (std::hypot(bot->GetPositionX() - zone->GetPositionX(), bot->GetPositionY() - zone->GetPositionY()) <=
        ZL_ZONE_REACHED)
        return false;

    out.kind = HazardKind::ZlNoiseZone;
    out.x = zone->GetPositionX();
    out.y = zone->GetPositionY();
    return true;
}

// Attenuation: step sideways out of the path of a ring coming at the bot.
bool ZorlokSonicRingHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> nearby;
    for (uint32 entry : HOF_NPC_SONIC_RINGS)
        bot->GetCreatureListWithEntryInGridAppend(nearby, entry, ZL_RING_LOOKAHEAD + 5.0f);

    float const halfWidth = SpellRadius(HOF_SPELL_SONIC_RING_AURA, ZL_RING_FALLBACK_RADIUS);
    for (Creature* ring : nearby)
    {
        if (!ring || !ring->IsAlive())
            continue;

        if (EscapeFromLane(ring->GetPositionX(), ring->GetPositionY(), ring->GetOrientation(), halfWidth,
                           ZL_RING_LOOKAHEAD, 1.5f, bot->GetPositionX(), bot->GetPositionY(), out.x, out.y))
        {
            out.kind = HazardKind::ZlSonicRing;
            return true;
        }
    }

    return false;
}
Creature* FindTayak(Player* bot)
{
    Creature* tayak = bot->FindNearestCreature(HOF_NPC_TAYAK, 150.0f);
    return tayak && tayak->IsAlive() && tayak->IsInCombat() ? tayak : nullptr;
}

bool SetAway(Player* bot, float ox, float oy, float safeDist, float& outX, float& outY)
{
    float const bx = bot->GetPositionX();
    float const by = bot->GetPositionY();
    float const dist = std::hypot(bx - ox, by - oy);
    if (dist >= safeDist)
        return false;

    float const ux = dist < 0.1f ? std::cos(bot->GetOrientation()) : (bx - ox) / dist;
    float const uy = dist < 0.1f ? std::sin(bot->GetOrientation()) : (by - oy) / dist;
    float const step = safeDist - dist + 1.0f;
    outX = bx + ux * step;
    outY = by + uy * step;
    return true;
}

// Tempest Slash: keep out of the spinning tornadoes.
bool TayakTornadoHazard(Player* bot, Hazard& out)
{
    std::list<Creature*> tornadoes;
    bot->GetCreatureListWithEntryInGrid(tornadoes, HOF_NPC_TEMPEST_STALKER, 30.0f);
    float const safe = SpellRadius(HOF_SPELL_TEMPEST_SLASH_DAMAGE, TY_TORNADO_FALLBACK_RADIUS) + 3.0f;
    for (Creature* tornado : tornadoes)
    {
        if (!tornado || !tornado->IsAlive())
            continue;

        if (SetAway(bot, tornado->GetPositionX(), tornado->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = HazardKind::TyTornado;
            return true;
        }
    }

    return false;
}

// Unseen Strike: the other non-tanks stack on the marked player to share the hit.
bool TayakUnseenStackHazard(Player* bot, Hazard& out)
{
    if (PlayerBotSpec::IsTank(bot) || bot->HasAura(HOF_SPELL_UNSEEN_STRIKE_MARK))
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive() || !member->HasAura(HOF_SPELL_UNSEEN_STRIKE_MARK) ||
            member->GetMapId() != bot->GetMapId() || !member->IsWithinDist(bot, 80.0f))
            continue;

        if (bot->GetExactDist2d(member) <= TY_STACK_DIST)
            return false;

        out.kind = HazardKind::TyUnseenStack;
        out.x = member->GetPositionX();
        out.y = member->GetPositionY();
        return true;
    }

    return false;
}
Creature* FindGaralon(Player* bot)
{
    Creature* garalon = bot->FindNearestCreature(HOF_NPC_GARALON, 150.0f);
    return garalon && garalon->IsAlive() && garalon->IsInCombat() ? garalon : nullptr;
}

// Out from under Garalon, then off the Pheromone Trail.
bool GaralonHazard(Player* bot, Creature* garalon, Hazard& out)
{
    if (SetAway(bot, garalon->GetPositionX(), garalon->GetPositionY(), GL_CRUSH_RADIUS + 1.5f, out.x, out.y))
    {
        out.kind = HazardKind::GlUnderneath;
        return true;
    }

    std::list<Creature*> trail;
    bot->GetCreatureListWithEntryInGrid(trail, HOF_NPC_PHEROMONE_TRAIL, 15.0f);
    float const safe = SpellRadius(HOF_SPELL_PHEROMONE_TRAIL_DMG, GL_TRAIL_FALLBACK_RADIUS) + 1.5f;
    for (Creature* spot : trail)
    {
        if (!spot || !spot->IsAlive())
            continue;

        if (SetAway(bot, spot->GetPositionX(), spot->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = HazardKind::GlTrail;
            return true;
        }
    }

    return false;
}
Creature* FindMeljarak(Player* bot)
{
    Creature* meljarak = bot->FindNearestCreature(HOF_NPC_MELJARAK, 150.0f);
    return meljarak && meljarak->IsAlive() && meljarak->IsInCombat() ? meljarak : nullptr;
}

bool AwayFromAny(Player* bot, uint32 entry, float safe, float search, HazardKind kind, Hazard& out)
{
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, entry, search);
    for (Creature* c : found)
    {
        if (!c || !c->IsAlive())
            continue;

        if (SetAway(bot, c->GetPositionX(), c->GetPositionY(), safe, out.x, out.y))
        {
            out.kind = kind;
            return true;
        }
    }

    return false;
}

bool MeljarakHazard(Player* bot, Creature* meljarak, Hazard& out)
{
    // Whirling Blade: off the line from Mel'jarak through the blade (it comes back the same way)
    std::list<Creature*> blades;
    bot->GetCreatureListWithEntryInGrid(blades, HOF_NPC_WHIRLING_BLADE, 60.0f);
    float const halfWidth = SpellRadius(HOF_SPELL_WHIRLING_BLADE_DMG, MJ_BLADE_FALLBACK_HALF_WIDTH);
    for (Creature* blade : blades)
    {
        if (!blade || !blade->IsAlive())
            continue;

        float facing = blade->GetOrientation();
        if (meljarak->GetExactDist2d(blade) > 1.0f)
            facing = std::atan2(blade->GetPositionY() - meljarak->GetPositionY(),
                                blade->GetPositionX() - meljarak->GetPositionX());

        if (EscapeFromLane(meljarak->GetPositionX(), meljarak->GetPositionY(), facing, halfWidth, MJ_BLADE_LENGTH, 1.5f,
                           bot->GetPositionX(), bot->GetPositionY(), out.x, out.y))
        {
            out.kind = HazardKind::MjBlade;
            return true;
        }
    }

    return AwayFromAny(bot, HOF_NPC_WIND_BOMB, MJ_WIND_BOMB_RADIUS + 2.0f, 20.0f, HazardKind::MjWindBomb, out) ||
           AwayFromAny(bot, HOF_NPC_CORROSIVE_RESIN_POOL,
                       SpellRadius(HOF_SPELL_RESIN_POOL_DMG, MJ_RESIN_FALLBACK_RADIUS) + 1.5f, 20.0f,
                       HazardKind::MjResin, out);
}

// Kill order: Battle-Menders, Amber-Trappers, Blademasters; skip speared ones.
ObjectGuid MeljarakFocusTarget(Player* bot)
{
    for (uint32 entry : {HOF_NPC_ZARTHIK_BATTLE_MENDER, HOF_NPC_SRATHIK_AMBER_TRAPPER, HOF_NPC_KORTHIK_ELITE_BLADEMASTER})
    {
        std::list<Creature*> adds;
        bot->GetCreatureListWithEntryInGrid(adds, entry, 80.0f);
        Creature* best = nullptr;
        for (Creature* add : adds)
            if (add && add->IsAlive() && add->IsInCombat() && !add->HasAura(HOF_SPELL_IMPALING_SPEAR) &&
                bot->IsValidAttackTarget(add) && (!best || add->GetHealthPct() < best->GetHealthPct()))
                best = add;

        if (best)
            return best->GetGUID();
    }

    return ObjectGuid::Empty;
}
Creature* FindUnsok(Player* bot)
{
    Creature* unsok = bot->FindNearestCreature(HOF_NPC_UNSOK, 150.0f);
    return unsok && unsok->IsAlive() && unsok->IsInCombat() ? unsok : nullptr;
}

bool UnsokHazard(Player* bot, Hazard& out)
{
    return AwayFromAny(bot, HOF_NPC_AMBER_SCALPEL,
                       SpellRadius(HOF_SPELL_AMBER_SCALPEL_DMG, US_SCALPEL_FALLBACK_RADIUS) + 3.0f, 25.0f,
                       HazardKind::UsScalpel, out) ||
           AwayFromAny(bot, HOF_NPC_BURNING_AMBER, SpellRadius(HOF_SPELL_BURNING_AMBER, US_POOL_FALLBACK_RADIUS) + 1.5f,
                       25.0f, HazardKind::UsBurningAmber, out);
}
Creature* FindShekzeer(Player* bot)
{
    Creature* shekzeer = bot->FindNearestCreature(HOF_NPC_SHEKZEER, 150.0f);
    return shekzeer && shekzeer->IsAlive() && shekzeer->IsInCombat() ? shekzeer : nullptr;
}

bool CurrentCast(Unit* unit, uint32 spellId)
{
    for (uint32 type = CURRENT_GENERIC_SPELL; type <= CURRENT_CHANNELED_SPELL; ++type)
        if (Spell* spell = unit->GetCurrentSpell(CurrentSpellTypes(type)))
            if (spell->GetSpellInfo() && spell->GetSpellInfo()->Id == spellId)
                return true;

    return false;
}

// Sideways step out of a cone of half angle `halfAngle` from (ox, oy) along `facing` (raids/MopMsv EscapeFromCone).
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

bool ShekzeerHazard(Player* bot, Creature* shekzeer, Hazard& out)
{
    // Cry of Terror: into the nearest Dissonance Field
    if (bot->HasAura(HOF_SPELL_CRY_OF_TERROR))
    {
        if (Creature* field = bot->FindNearestCreature(HOF_NPC_DISSONANCE_FIELD, 80.0f))
        {
            if (bot->GetExactDist2d(field) > SZ_FIELD_REACHED)
            {
                out.kind = HazardKind::SzCryOfTerror;
                out.x = field->GetPositionX();
                out.y = field->GetPositionY();
                return true;
            }

            return false;
        }
    }

    // Consuming Terror: non-tanks out of the cone she turned toward
    if (!PlayerBotSpec::IsTank(bot) && CurrentCast(shekzeer, HOF_SPELL_CONSUMING_TERROR) &&
        EscapeFromCone(shekzeer->GetPositionX(), shekzeer->GetPositionY(), shekzeer->GetOrientation(),
                       SZ_TERROR_HALF_ANGLE, SZ_TERROR_LENGTH, 2.0f, bot->GetPositionX(), bot->GetPositionY(), out.x,
                       out.y))
    {
        out.kind = HazardKind::SzConsumingTerror;
        return true;
    }

    // Visions of Demise: the marked player keeps away from everybody else
    if (bot->HasAura(HOF_SPELL_VISION_OF_DEMISE_MARK))
    {
        if (Group* group = bot->GetGroup())
        {
            for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            {
                Player* member = ref->GetSource();
                if (!member || member == bot || !member->IsAlive() || member->GetMapId() != bot->GetMapId())
                    continue;

                if (SetAway(bot, member->GetPositionX(), member->GetPositionY(), SZ_VISION_SPREAD, out.x, out.y))
                {
                    out.kind = HazardKind::SzVision;
                    return true;
                }
            }
        }
    }

    return false;
}
}  // namespace

bool ComputeHazard(Player* bot, Hazard& out)
{
    out = Hazard();
    if (!bot || !bot->IsAlive() || bot->GetMapId() != HOF_MAP_ID)
        return false;

    if (Creature* zorlok = FindZorlok(bot))
        return ZorlokPheromonesHazard(bot, zorlok, out) || ZorlokNoiseZoneHazard(bot, zorlok, out) ||
               ZorlokSonicRingHazard(bot, out);

    if (FindTayak(bot))
        return TayakTornadoHazard(bot, out) || TayakUnseenStackHazard(bot, out);

    if (Creature* garalon = FindGaralon(bot))
        return GaralonHazard(bot, garalon, out);

    if (Creature* meljarak = FindMeljarak(bot))
        return MeljarakHazard(bot, meljarak, out);

    if (FindUnsok(bot))
        return UnsokHazard(bot, out);

    if (Creature* shekzeer = FindShekzeer(bot))
        return ShekzeerHazard(bot, shekzeer, out);

    return false;
}

ObjectGuid ComputeFocusTarget(Player* bot)
{
    if (!bot || !bot->IsAlive() || bot->GetMapId() != HOF_MAP_ID)
        return ObjectGuid::Empty;

    // Garalon: melee DPS on the nearest living leg (Weak Points doubles their damage there)
    Creature* garalon = FindGaralon(bot);
    if (garalon && PlayerBotSpec::IsDps(bot) && !PlayerBotSpec::IsRangedDps(bot))
    {
        std::list<Creature*> legs;
        bot->GetCreatureListWithEntryInGrid(legs, HOF_NPC_GARALON_LEG, 60.0f);
        Creature* best = nullptr;
        for (Creature* leg : legs)
            // only a leg a melee bot can reach from outside the Crush circle
            if (leg && leg->IsAlive() && bot->IsValidAttackTarget(leg) &&
                leg->GetExactDist2d(garalon) >= GL_CRUSH_RADIUS + 1.5f - GL_LEG_REACH &&
                (!best || bot->GetExactDist2d(leg) < bot->GetExactDist2d(best)))
                best = leg;

        if (best)
            return best->GetGUID();
    }

    // Mel'jarak: the DPS clear his adds in order
    if (FindMeljarak(bot) && PlayerBotSpec::IsDps(bot))
        return MeljarakFocusTarget(bot);

    return ObjectGuid::Empty;
}
}  // namespace MopHof
