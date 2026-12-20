#ifndef MOD_OLLAMA_CHAT_EVENTS_H
#define MOD_OLLAMA_CHAT_EVENTS_H

#include "ScriptMgr.h"
#include "Player.h"
#include <string>

// --------------------------------------------------------------------------
// Event chatter.
//
// Ported to the Legends of Azeroth Pandaria 5.4.8 PlayerScript hook set:
//
//   AC hook                          -> LoA hook
//   OnPlayerCreatureKill             -> OnCreatureKill
//   OnPlayerPVPKill                  -> OnPVPKill
//   OnPlayerCompleteQuest            -> OnQuestCompleted
//   OnPlayerLevelChanged             -> OnLevelChanged
//   OnPlayerDuelRequest/Start/End    -> OnDuelRequest/Start/End
//   OnPlayerJustDied                 -> OnPlayerKilledByCreature
//   OnPlayerLogin                    -> OnLogin
//
// Hooks that do not exist on the LoA core and are therefore dropped:
//   OnPlayerCreatureKilledByPet, OnPlayerStoreNewItem (loot),
//   OnPlayerLearnSpell, OnPlayerAchievementComplete,
//   AllGameObjectScript::CanGameObjectGossipHello.
// The config keys for those event types are still parsed so existing
// mod_ollama_chat.conf files load cleanly; the events simply never fire.
// --------------------------------------------------------------------------

class OllamaBotEventChatter
{
public:
    void DispatchGameEvent(Player* source, std::string type, std::string detail);

    // World thread only -- reads live world state.
    std::string BuildPrompt(Player* bot, std::string promptTemplate, std::string eventType,
                            std::string eventDetail, std::string actorName);
};

class ChatOnKill : public PlayerScript
{
public:
    ChatOnKill();
    void OnCreatureKill(Player* killer, Creature* victim) override;
    void OnPVPKill(Player* killer, Player* killed) override;
};

class ChatOnDeath : public PlayerScript
{
public:
    ChatOnDeath();
    // Fires when a player is killed by a creature (the closest hook this core
    // offers for the "died" event; fall/fatigue deaths are not covered).
    void OnPlayerKilledByCreature(Creature* killer, Player* killed) override;
};

class ChatOnQuest : public PlayerScript
{
public:
    ChatOnQuest();
    void OnQuestCompleted(Player* player, Quest const* quest) override;
};

class ChatOnDuel : public PlayerScript
{
public:
    ChatOnDuel();
    void OnDuelRequest(Player* target, Player* challenger) override;
    void OnDuelStart(Player* player1, Player* player2) override;
    void OnDuelEnd(Player* winner, Player* loser, DuelCompleteType type) override;
};

class ChatOnLevelUp : public PlayerScript
{
public:
    ChatOnLevelUp();
    void OnLevelChanged(Player* player, uint8 oldLevel) override;
};

class ChatOnGuild : public GuildScript
{
public:
    ChatOnGuild();
    void OnAddMember(Guild* guild, Player* player, uint8& plRank) override;
    void OnRemoveMember(Guild* guild, Player* player, bool isDisbanding, bool isKicked) override;
    void OnEvent(Guild* guild, uint8 eventType, uint32 playerGuid1,
                 uint32 playerGuid2, uint8 newRank) override;
};

// Guild login announcements: a login hook plus a guild check, since there is
// no OnGuildMemberLogin in the core.
class ChatOnGuildLogin : public PlayerScript
{
public:
    ChatOnGuildLogin();
    void OnLogin(Player* player) override;
};

#endif // MOD_OLLAMA_CHAT_EVENTS_H
