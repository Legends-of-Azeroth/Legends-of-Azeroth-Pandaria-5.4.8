/*
 * ollama_chat_compat.h - compatibility layer for the Legends of Azeroth
 * Pandaria 5.4.8 core (TrinityCore-derived).
 *
 * mod-ollama-chat was written against AzerothCore 3.3.5. This header adapts
 * the AC-facing surface to the LoA core so the rest of the module sources
 * stay close to upstream:
 *
 *   - AC-style LOG_INFO/LOG_ERROR/LOG_WARN macros (fmt "{}" style) are
 *     re-implemented on top of the core's TC_LOG_* (printf "%s" style).
 *   - Acore:: grid searchers are aliased to Trinity::.
 *   - Cell::VisitAllObjects (this core's Cell::VisitAllObjects static) is
 *     what the module calls where AC used Cell::VisitObjects.
 *   - Small helpers replace the AC mod-playerbots API bits that the MoP
 *     playerbots port does not carry: PlayerbotAI::GetCurrentZone/Area,
 *     PlayerbotAI::GetLocalizedAreaName, ChatHelper::FormatClass/FormatRace,
 *     PlayerbotAI::SayToGuild.
 */

#ifndef OLLAMA_CHAT_COMPAT_H
#define OLLAMA_CHAT_COMPAT_H

#include "Common.h"
#include "Log.h"
#include <fmt/format.h>
#include <string>

// ---------------------------------------------------------------------------
// AC-style logging macros. Filters use "server.ollamachat" so that messages
// show up under the core's default INFO-level "server" logger.
// ---------------------------------------------------------------------------

inline std::string OllamaChatSafeFormat(std::string const& templ)
{
    try
    {
        return fmt::vformat(templ, fmt::make_format_args());
    }
    catch (fmt::format_error const& e)
    {
        return std::string("[Format Error: ") + e.what() + "]";
    }
}

template<typename... Args>
inline std::string OllamaChatSafeFormat(std::string const& templ, Args const&... args)
{
    try
    {
        return fmt::vformat(templ, fmt::make_format_args(args...));
    }
    catch (fmt::format_error const& e)
    {
        return std::string("[Format Error: ") + e.what() + "]";
    }
}

template<typename... Args>
inline void OllamaChatLogInfo(char const* filter, std::string const& tmpl, Args const&... args)
{
    TC_LOG_INFO(filter, "%s", OllamaChatSafeFormat(tmpl, args...).c_str());
}

template<typename... Args>
inline void OllamaChatLogError(char const* filter, std::string const& tmpl, Args const&... args)
{
    TC_LOG_ERROR(filter, "%s", OllamaChatSafeFormat(tmpl, args...).c_str());
}

template<typename... Args>
inline void OllamaChatLogWarn(char const* filter, std::string const& tmpl, Args const&... args)
{
    TC_LOG_WARN(filter, "%s", OllamaChatSafeFormat(tmpl, args...).c_str());
}

template<typename... Args>
inline void OllamaChatLogDebug(char const* filter, std::string const& tmpl, Args const&... args)
{
    TC_LOG_DEBUG(filter, "%s", OllamaChatSafeFormat(tmpl, args...).c_str());
}

#undef LOG_INFO
#undef LOG_ERROR
#undef LOG_WARN
#undef LOG_DEBUG

#define LOG_INFO(filter, ...)   OllamaChatLogInfo(filter, __VA_ARGS__)
#define LOG_ERROR(filter, ...)  OllamaChatLogError(filter, __VA_ARGS__)
#define LOG_WARN(filter, ...)   OllamaChatLogWarn(filter, __VA_ARGS__)
#define LOG_DEBUG(filter, ...)  OllamaChatLogDebug(filter, __VA_ARGS__)

// ---------------------------------------------------------------------------
// Grid searchers: AC lives in namespace Acore, this core in namespace Trinity.
// ---------------------------------------------------------------------------

// This core's entity headers (Corpse.h / AreaTrigger.h / DynamicObject.h)
// inherit from GridObject but do not include GridObject.h themselves: inside
// the engine they rely on the core's precompiled header having pulled it in
// earlier. A module translation unit starts cold, so GridObject.h must be
// included here before anything that drags the entity headers in.
#include "GridObject.h"
#include "GridNotifiers.h"
#include "Cell.h"
#include "CellImpl.h"

namespace Acore
{
    using Trinity::AnyPlayerInObjectRangeCheck;
    using Trinity::AnyUnitInObjectRangeCheck;
    using Trinity::PlayerListSearcher;
    using Trinity::GameObjectListSearcher;
    using Trinity::CreatureListSearcher;
    using Trinity::GameObjectInRangeCheck;
}

// Cell::VisitObjects does not exist in this core: Cell is a class whose
// static helper Cell::VisitAllObjects(obj, visitor, radius) fills the same
// role. The module calls Cell::VisitAllObjects directly.

// ---------------------------------------------------------------------------
// Helpers replacing AC mod-playerbots API that the MoP playerbots port does
// not implement (documented missing in the port's BroadcastHelper.h).
// ---------------------------------------------------------------------------

#include "Player.h"
#include "Chat.h"
#include "Group.h"
#include "DBCStores.h"
#include "Guild.h"
#include "GuildMgr.h"
#include "WorldSession.h"

#include <algorithm>
#include <random>

// Standard chat channel ids for this core. AC exposed enum ChatChannelId in
// SharedDefines.h; the LoA core carries the same channels in ChatChannels.db2
// without a code enum. mod_playerbots's SayAction.h re-declares the same
// values as an unscoped enum ChatChannelId, so the module uses its own name
// (OllamaChatChannelId) to avoid a redefinition if both headers ever land in
// one translation unit. Values are the ChatChannels.db2 ids of 5.4.8.
enum OllamaChatChannelId
{
    OLLAMA_CHANNEL_NONE              = 0,
    OLLAMA_CHANNEL_GENERAL           = 1,
    OLLAMA_CHANNEL_TRADE             = 2,
    OLLAMA_CHANNEL_LOCAL_DEFENSE     = 22,
    OLLAMA_CHANNEL_WORLD_DEFENSE     = 23,
    OLLAMA_CHANNEL_GUILD_RECRUITMENT = 25,
    OLLAMA_CHANNEL_LOOKING_FOR_GROUP = 26,
};

// Acore::Containers::RandomShuffle equivalent.
template<typename ContainerT>
inline void OllamaCompat_RandomShuffle(ContainerT& container)
{
    static thread_local std::mt19937 rng{ std::random_device{}() };
    std::shuffle(container.begin(), container.end(), rng);
}

// PlayerbotAI::GetCurrentZone() / GetCurrentArea() equivalents.
inline AreaTableEntry const* OllamaCompat_CurrentZone(Player* player)
{
    return player ? sAreaTableStore.LookupEntry(player->GetZoneId()) : nullptr;
}

inline AreaTableEntry const* OllamaCompat_CurrentArea(Player* player)
{
    return player ? sAreaTableStore.LookupEntry(player->GetAreaId()) : nullptr;
}

// PlayerbotAI::GetLocalizedAreaName(AreaTableEntry const*) equivalent.
inline std::string OllamaCompat_GetLocalizedAreaName(AreaTableEntry const* entry)
{
    return (entry && entry->area_name) ? std::string(entry->area_name) : std::string("unknown area");
}

// ChatHelper::FormatClass(uint8) equivalent.
inline std::string OllamaCompat_FormatClass(uint8 classId)
{
    ChrClassesEntry const* entry = sChrClassesStore.LookupEntry(classId);
    return (entry && entry->name) ? std::string(entry->name) : std::string("unknown class");
}

// ChatHelper::FormatRace(uint8) equivalent.
inline std::string OllamaCompat_FormatRace(uint8 raceId)
{
    ChrRacesEntry const* entry = sChrRacesStore.LookupEntry(raceId);
    return (entry && entry->name) ? std::string(entry->name) : std::string("unknown race");
}

// ChatHelper::FormatClass(Player*, uint32 specTab) equivalent: "holy priest".
// Specialization names follow the talent tab order of MoP 5.4.8 (tab 0/1/2).
inline std::string OllamaCompat_FormatSpecClass(Player* player, uint32 specTab)
{
    static char const* specNames[11][3] =
    {
        { "arms",         "fury",         "protection"  }, // Warrior
        { "holy",         "protection",   "retribution" }, // Paladin
        { "beast mastery","marksmanship", "survival"    }, // Hunter
        { "assassination","combat",       "subtlety"    }, // Rogue
        { "discipline",   "holy",         "shadow"      }, // Priest
        { "blood",        "frost",        "unholy"      }, // Death Knight
        { "elemental",    "enhancement",  "restoration" }, // Shaman
        { "arcane",       "fire",         "frost"       }, // Mage
        { "affliction",   "demonology",   "destruction" }, // Warlock
        { "brewmaster",   "mistweaver",   "windwalker"  }, // Monk
        { "balance",      "feral",        "restoration" }, // Druid
    };

    uint8 classId = player->GetClass();
    if (classId < CLASS_WARRIOR || classId > CLASS_DRUID)
        return OllamaCompat_FormatClass(classId);

    uint32 tab = specTab < 3 ? specTab : 0;
    return std::string(specNames[classId - 1][tab]) + " " + OllamaCompat_FormatClass(classId);
}

// PlayerbotAI::SayToGuild(std::string const&) equivalent. Guild::HasRankRight
// is private on this core; BroadcastToGuild applies the GCHATSPEAK check
// itself, exactly like the playerbots port's BroadcastHelper does.
inline bool OllamaCompat_SayToGuild(Player* bot, std::string const& msg)
{
    if (msg.empty() || !bot)
        return false;

    if (bot->GetGuildId())
    {
        if (Guild* guild = sGuildMgr->GetGuildById(bot->GetGuildId()))
        {
            guild->BroadcastToGuild(bot->GetSession(), false, msg, LANG_UNIVERSAL);
            return true;
        }
    }

    return false;
}

// ---------------------------------------------------------------------------
// Party and raid speech.
//
// PlayerbotAI::SayToParty() / SayToRaid() in the LoA playerbots port are
// stubs: they validate the group and return true, but the WorldPacket build
// inside them is commented out (it was written against the AzerothCore 3.3.5
// BuildChatPacket signature and does not compile against the MoP one). Every
// caller that relied on them -- including this module's RouteMessage -- believed
// the line went out when nothing was ever sent, which is why bots "answered"
// in party and raid chat without anything appearing on screen.
//
// These helpers do what the core itself does in HandleMessagechatOpcode's
// CHAT_MSG_PARTY / CHAT_MSG_RAID cases (src/server/game/Handlers/ChatHandler.cpp):
// ChatHandler::BuildChatPacket plus Group::BroadcastChat, with the sender's
// subgroup filter and the leader tag. No core hook is fired, so a delivered
// reply cannot re-enter PlayerBotChatHandler::OnChat.
// ---------------------------------------------------------------------------

inline bool OllamaCompat_SayToGroup(Player* bot, std::string const& msg, bool raid)
{
    if (msg.empty() || !bot)
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    // A raid line in a plain party has no raid channel to land in; the party
    // channel is where that audience actually is.
    ChatMsg type = raid ? CHAT_MSG_RAID : CHAT_MSG_PARTY;
    if (raid && !group->isRaidGroup())
        type = CHAT_MSG_PARTY;

    // The core tags the channel CHAT_MSG_*_LEADER when the sender leads the
    // group; keep the client rendering identical to a real speaker's.
    if (group->IsLeader(bot->GetGUID()))
    {
        if (type == CHAT_MSG_PARTY)
            type = CHAT_MSG_PARTY_LEADER;
        else if (type == CHAT_MSG_RAID)
            type = CHAT_MSG_RAID_LEADER;
    }

    WorldPacket data;
    ChatHandler::BuildChatPacket(data, type, Language(LANG_UNIVERSAL), bot, nullptr, msg);

    // Same subgroup filter and ignore-list respect as a real player's /p or
    // /raid, via the same call the core makes for them.
    group->BroadcastChat(&data, bot->GetGUID(), group->GetMemberGroup(bot->GetGUID()));
    return true;
}

inline bool OllamaCompat_SayToParty(Player* bot, std::string const& msg)
{
    return OllamaCompat_SayToGroup(bot, msg, false);
}

inline bool OllamaCompat_SayToRaid(Player* bot, std::string const& msg)
{
    return OllamaCompat_SayToGroup(bot, msg, true);
}

#endif // OLLAMA_CHAT_COMPAT_H
