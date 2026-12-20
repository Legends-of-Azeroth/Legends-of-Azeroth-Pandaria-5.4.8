#include "ollama_chat_compat.h"
#include "mod-ollama-chat_world.h"
#include "mod-ollama-chat_dispatch.h"

#include "Channel.h"
#include "Map.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "RandomPlayerbotMgr.h"
#include "World.h"

#include "WorldSession.h"

#include "PlayerbotAI.h"
#include "PlayerbotMgr.h"

bool OllamaIsBotPlayer(Player* player)
{
    if (!player)
        return false;

    // The fork's headless test-client sessions have no IsHeadless() marker on
    // this core; random-bot accounts cover them.
    if (sRandomPlayerbotMgr->IsRandomBot(player))
        return true;

    PlayerbotAI* ai = PlayerbotsMgr::instance()->GetPlayerbotAI(player);
    return ai && ai->IsBotAI();
}

std::string OllamaContinentName(Player* player)
{
    Map* map = player ? player->GetMap() : nullptr;
    if (!map)
        return "UnknownMap";

    // The Burning Crusade starting zones sit on Outland's map but belong to
    // the old continents in the fiction, which is what a character would say.
    // Zone ids are stable AreaTable ids on the MoP 5.4.8 client; the LoA core
    // has no named AREA_* constants for them.
    if (map->GetId() == 530 /* Outland */)
    {
        switch (player->GetZoneId())
        {
            case 3430: // Eversong Woods
            case 3431: // Ghostlands
            case 3457: // Silvermoon City
            case 4080: // Isle of Quel'Danas
                return "Eastern Kingdoms";

            case 3524: // Azuremyst Isle
            case 3525: // Bloodmyst Isle
            case 3553: // The Exodar
                return "Kalimdor";

            default:
                break;
        }
    }

    return map->GetMapName();
}

void OllamaWorldSnapshot::Build()
{
    realPlayers.clear();
    guildsWithRealPlayer.clear();

    auto const& all = ObjectAccessor::GetPlayers();
    realPlayers.reserve(16);

    for (auto const& pair : all)
    {
        Player* player = pair.second;
        if (!player || !player->IsInWorld())
            continue;

        if (OllamaIsBotPlayer(player))
            continue;

        realPlayers.push_back(player);

        if (uint32_t guildId = player->GetGuildId())
            guildsWithRealPlayer.insert(guildId);
    }
}

bool OllamaWorldSnapshot::RealPlayerWithin(Player* who, float distance) const
{
    if (!who || distance <= 0.0f || !who->IsInWorld())
        return false;

    for (Player* player : realPlayers)
    {
        if (player == who)
            continue;
        if (player->GetMapId() != who->GetMapId())
            continue;
        if (who->GetDistance(player) <= distance)
            return true;
    }
    return false;
}

bool OllamaWorldSnapshot::RealPlayerInChannel(Channel* channel) const
{
    // No public per-player membership query on this core's Channel (IsOn is
    // private), so fall back to: the channel is alive (has members) and the
    // snapshot saw at least one real player in the bot's vicinity.
    return !realPlayers.empty() && channel && channel->GetNumPlayers() > 0;
}

bool OllamaGroupHasRealPlayer(Player* who)
{
    Group* group = who ? who->GetGroup() : nullptr;
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        if (OllamaIsRealPlayer(ref->GetSource()))
            return true;

    return false;
}

bool OllamaWorldSnapshot::RealPlayerInZoneAndFaction(Player* who) const
{
    if (!who)
        return false;

    for (Player* player : realPlayers)
    {
        if (player == who)
            continue;
        if (player->GetTeamId() == who->GetTeamId() &&
            player->GetZoneId() == who->GetZoneId())
            return true;
    }
    return false;
}
