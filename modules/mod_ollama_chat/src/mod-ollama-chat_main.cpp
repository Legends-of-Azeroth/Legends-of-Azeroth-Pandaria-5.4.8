#include "ollama_chat_compat.h"
#include "mod-ollama-chat_config.h"
#include "mod-ollama-chat_handler.h"
#include "mod-ollama-chat_random.h"
#include "mod-ollama-chat_events.h"
#include "mod-ollama-chat_command.h"
#include "mod-ollama-chat_expression.h"
#include "mod-ollama-chat_rag.h"
#include "Log.h"

// The LoA module loader (modules/CMakeLists.txt) generates a call to
// AddSC_<module_name>() for every directory under modules/, with '-' turned
// into '_'. This module lives in modules/mod_ollama_chat, so the entry point
// must be named AddSC_mod_ollama_chat.
void AddSC_mod_ollama_chat()
{
    LOG_INFO("server.loading", "[Ollama Chat] Registering mod-ollama-chat scripts.");
    new OllamaChatConfigWorldScript();
    new PlayerBotChatHandler();
    new OllamaChatMaintenance();
    new OllamaBotRandomChatter();

    LOG_INFO("server.loading", "[Ollama Chat] Registering mod-ollama-chat events.");
    new ChatOnKill();
    new ChatOnDeath();
    new ChatOnQuest();
    new ChatOnDuel();
    new ChatOnLevelUp();

    // ChatOnLoot, ChatOnLearn, ChatOnAchievement and ChatOnGameObjectUse were
    // dropped in the port: the LoA core has no OnPlayerStoreNewItem /
    // OnPlayerLearnSpell / OnPlayerAchievementComplete / generic
    // gameobject-use hooks. Their config keys still parse.

    // Guild events. ChatOnGuildMemberChange used to exist but was never
    // registered here, and its hooks were not AzerothCore hooks in any case.
    new ChatOnGuild();
    new ChatOnGuildLogin();

    // Bots react when a player emotes at them.
    new ChatOnEmote();

    new OllamaChatConfigCommand();
}
