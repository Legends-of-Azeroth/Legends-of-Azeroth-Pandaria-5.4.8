#include "ollama_chat_compat.h"
#include "mod-ollama-chat_command.h"
#include "mod-ollama-chat_config.h"
#include "mod-ollama-chat_sentiment.h"
#include "mod-ollama-chat_personality.h"
#include "mod-ollama-chat_api.h"
#include "mod-ollama-chat_capability.h"
#include "mod-ollama-chat_dispatch.h"
#include "mod-ollama-chat_governor.h"
#include "mod-ollama-chat_response.h"
#include "mod-ollama-chat_roleplay.h"
#include "mod-ollama-chat-utilities.h"
#include "Log.h"
#include "DatabaseEnv.h"
#include <thread>
#include "Chat.h"
#include "Config.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotMgr.h"
#include "RBAC.h"
#include <fmt/core.h>
#include <sstream>

using namespace Trinity::ChatCommands;

namespace
{
    // The LoA command system passes raw (ChatHandler*, char const*) to
    // handlers, so typed AC parameters are parsed explicitly.
    std::vector<std::string> OllamaSplitArgs(char const* args)
    {
        std::vector<std::string> out;
        std::istringstream ss(args ? args : "");
        std::string token;
        while (ss >> token)
            out.push_back(token);
        return out;
    }

    std::string OllamaArg(std::vector<std::string> const& v, size_t index)
    {
        return index < v.size() ? v[index] : std::string();
    }

    bool OllamaTryFloat(std::string const& text, float& value)
    {
        try
        {
            size_t consumed = 0;
            value = std::stof(text, &consumed);
            return consumed == text.size();
        }
        catch (...)
        {
            return false;
        }
    }
}

OllamaChatConfigCommand::OllamaChatConfigCommand()
    : CommandScript("OllamaChatConfigCommand")
{
}

ChatCommandTable OllamaChatConfigCommand::GetCommands() const
{
    // LoA: every entry names an RBAC permission; the console flag is explicit.
    static ChatCommandTable ollamaSentimentCommandTable =
    {
        { "view",  HandleOllamaSentimentViewCommand,  rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "set",   HandleOllamaSentimentSetCommand,   rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "reset", HandleOllamaSentimentResetCommand, rbac::RBAC_PERM_COMMAND_GM, Console::Yes }
    };

    static ChatCommandTable ollamaPersonalityCommandTable =
    {
        { "get",  HandleOllamaPersonalityGetCommand,  rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "set",  HandleOllamaPersonalitySetCommand,  rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "list", HandleOllamaPersonalityListCommand, rbac::RBAC_PERM_COMMAND_GM, Console::Yes }
    };

    static ChatCommandTable ollamaReloadCommandTable =
    {
        { "reload",      HandleOllamaReloadCommand,  rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "status",      HandleOllamaStatusCommand,  rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "test",        HandleOllamaTestCommand,    rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "sentiment",   ollamaSentimentCommandTable,   rbac::RBAC_PERM_COMMAND_GM, Console::Yes },
        { "personality", ollamaPersonalityCommandTable, rbac::RBAC_PERM_COMMAND_GM, Console::Yes }
    };

    static ChatCommandTable commandTable =
    {
        { "ollama", ollamaReloadCommandTable, rbac::RBAC_PERM_COMMAND_GM, Console::Yes }
    };

    return commandTable;
}

// This core's ChatHandler has no varargs SendSysMessage; only PSendSysMessage
// is printf-style, so formatted lines go through PSendSysMessage("%s", ...).
bool OllamaChatConfigCommand::HandleOllamaReloadCommand(ChatHandler* handler, char const* /*args*/)
{
    // LoA: Reload() takes an out-vector for per-file errors.
    std::vector<std::string> configErrors;
    sConfigMgr->Reload(configErrors);
    LoadOllamaChatConfig();
    Roleplay_Load();

    // Re-probe: the operator may have just pointed the module at a different
    // model, and think-mode support is per-model.
    OllamaCapability_Init(true);

    // Clear personality assignments if RP personalities are disabled
    // This ensures that when re-enabled later, bots get fresh random assignments
    if (!g_EnableRPPersonalities)
    {
        ClearAllBotPersonalities();
    }

    LoadBotPersonalityList();
    LoadBotConversationHistoryFromDB();
    InitializeSentimentTracking();
    handler->SendSysMessage("OllamaChat: Configuration reloaded from conf!");
    return true;
}

bool OllamaChatConfigCommand::HandleOllamaSentimentViewCommand(ChatHandler* handler, char const* args)
{
    std::vector<std::string> const parts = OllamaSplitArgs(args);
    std::string const botName     = OllamaArg(parts, 0);
    std::string const playerName  = OllamaArg(parts, 1);

    if (!g_EnableSentimentTracking)
    {
        handler->SendSysMessage("OllamaChat: Sentiment tracking is disabled.");
        return true;
    }

    if (botName.empty() && playerName.empty())
    {
        // Show all sentiment data
        std::lock_guard<std::mutex> lock(g_SentimentMutex);
        if (g_BotPlayerSentiments.empty())
        {
            handler->SendSysMessage("OllamaChat: No sentiment data found.");
            return true;
        }

        handler->SendSysMessage("OllamaChat: All sentiment data:");
        for (const auto& [botGuid, playerMap] : g_BotPlayerSentiments)
        {
            Player* bot = ObjectAccessor::FindPlayer(ObjectGuid(botGuid));
            std::string botNameStr = bot ? bot->GetName() : std::to_string(botGuid);

            for (const auto& [playerGuid, sentiment] : playerMap)
            {
                Player* player = ObjectAccessor::FindPlayer(ObjectGuid(playerGuid));
                std::string playerNameStr = player ? player->GetName() : std::to_string(playerGuid);

                handler->PSendSysMessage("%s", fmt::format("  Bot '{}' -> Player '{}': {:.3f}",
                                        botNameStr, playerNameStr, sentiment).c_str());
            }
        }
        return true;
    }

    // Find specific bot or player
    Player* targetBot = nullptr;
    Player* targetPlayer = nullptr;

    if (!botName.empty())
    {
        targetBot = ObjectAccessor::FindPlayerByName(botName);
        if (!targetBot)
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' not found.", botName).c_str());
            return true;
        }
        if (!PlayerbotsMgr::instance()->GetPlayerbotAI(targetBot))
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' is not a bot.", botName).c_str());
            return true;
        }
    }

    if (!playerName.empty())
    {
        targetPlayer = ObjectAccessor::FindPlayerByName(playerName);
        if (!targetPlayer)
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' not found.", playerName).c_str());
            return true;
        }
    }

    // Show sentiment for specific bot-player pair or all pairs involving a specific bot/player
    if (targetBot && targetPlayer)
    {
        float sentiment = GetBotPlayerSentiment(targetBot->GetGUID().GetRawValue(), targetPlayer->GetGUID().GetRawValue());
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' -> Player '{}': {:.3f}",
                                targetBot->GetName(), targetPlayer->GetName(), sentiment).c_str());
    }
    else if (targetBot)
    {
        // Show all sentiments for this bot
        uint64_t botGuid = targetBot->GetGUID().GetRawValue();
        std::lock_guard<std::mutex> lock(g_SentimentMutex);

        auto botIt = g_BotPlayerSentiments.find(botGuid);
        if (botIt == g_BotPlayerSentiments.end() || botIt->second.empty())
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: No sentiment data found for bot '{}'.", targetBot->GetName()).c_str());
            return true;
        }

        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Sentiment data for bot '{}':", targetBot->GetName()).c_str());
        for (const auto& [playerGuid, sentiment] : botIt->second)
        {
            Player* player = ObjectAccessor::FindPlayer(ObjectGuid(playerGuid));
            std::string playerNameStr = player ? player->GetName() : std::to_string(playerGuid);
            handler->PSendSysMessage("%s", fmt::format("  -> Player '{}': {:.3f}", playerNameStr, sentiment).c_str());
        }
    }
    else if (targetPlayer)
    {
        // Show all sentiments involving this player
        uint64_t playerGuid = targetPlayer->GetGUID().GetRawValue();
        std::lock_guard<std::mutex> lock(g_SentimentMutex);

        bool found = false;
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Sentiment data involving player '{}':", targetPlayer->GetName()).c_str());

        for (const auto& [botGuid, playerMap] : g_BotPlayerSentiments)
        {
            auto playerIt = playerMap.find(playerGuid);
            if (playerIt != playerMap.end())
            {
                Player* bot = ObjectAccessor::FindPlayer(ObjectGuid(botGuid));
                std::string botNameStr = bot ? bot->GetName() : std::to_string(botGuid);
                handler->PSendSysMessage("%s", fmt::format("  Bot '{}' -> {:.3f}", botNameStr, playerIt->second).c_str());
                found = true;
            }
        }

        if (!found)
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: No sentiment data found involving player '{}'.", targetPlayer->GetName()).c_str());
        }
    }

    return true;
}

bool OllamaChatConfigCommand::HandleOllamaSentimentSetCommand(ChatHandler* handler, char const* args)
{
    std::vector<std::string> const parts = OllamaSplitArgs(args);
    std::string const botName    = OllamaArg(parts, 0);
    std::string const playerName = OllamaArg(parts, 1);
    std::string const valueText  = OllamaArg(parts, 2);

    if (!g_EnableSentimentTracking)
    {
        handler->SendSysMessage("OllamaChat: Sentiment tracking is disabled.");
        return true;
    }

    if (botName.empty() || playerName.empty() || valueText.empty())
    {
        handler->SendSysMessage("Usage: .ollama sentiment set <botName> <playerName> <0.0-1.0>");
        return true;
    }

    float sentimentValue = 0.0f;
    if (!OllamaTryFloat(valueText, sentimentValue))
    {
        handler->SendSysMessage("OllamaChat: Sentiment value must be a number between 0.0 and 1.0.");
        return true;
    }

    Player* bot = ObjectAccessor::FindPlayerByName(botName);
    if (!bot)
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' not found.", botName).c_str());
        return true;
    }
    if (!PlayerbotsMgr::instance()->GetPlayerbotAI(bot))
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' is not a bot.", botName).c_str());
        return true;
    }

    Player* player = ObjectAccessor::FindPlayerByName(playerName);
    if (!player)
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' not found.", playerName).c_str());
        return true;
    }

    if (sentimentValue < 0.0f || sentimentValue > 1.0f)
    {
        handler->SendSysMessage("OllamaChat: Sentiment value must be between 0.0 and 1.0.");
        return true;
    }

    SetBotPlayerSentiment(bot->GetGUID().GetRawValue(), player->GetGUID().GetRawValue(), sentimentValue);
    handler->PSendSysMessage("%s", fmt::format("OllamaChat: Set sentiment between bot '{}' and player '{}' to {:.3f}.",
                            botName, playerName, sentimentValue).c_str());
    return true;
}

bool OllamaChatConfigCommand::HandleOllamaSentimentResetCommand(ChatHandler* handler, char const* args)
{
    std::vector<std::string> const parts = OllamaSplitArgs(args);
    std::string const botName    = OllamaArg(parts, 0);
    std::string const playerName = OllamaArg(parts, 1);

    if (!g_EnableSentimentTracking)
    {
        handler->SendSysMessage("OllamaChat: Sentiment tracking is disabled.");
        return true;
    }

    if (botName.empty() && playerName.empty())
    {
        // Reset all sentiment data
        std::lock_guard<std::mutex> lock(g_SentimentMutex);
        uint32_t count = 0;
        for (const auto& [botGuid, playerMap] : g_BotPlayerSentiments)
        {
            count += playerMap.size();
        }
        g_BotPlayerSentiments.clear();
        g_DirtySentiments.clear();
        CharacterDatabase.Execute("DELETE FROM mod_ollama_chat_bot_player_sentiments");
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Reset all sentiment data ({} records).", count).c_str());
        return true;
    }

    Player* targetBot = nullptr;
    Player* targetPlayer = nullptr;

    if (!botName.empty())
    {
        targetBot = ObjectAccessor::FindPlayerByName(botName);
        if (!targetBot)
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' not found.", botName).c_str());
            return true;
        }
        if (!PlayerbotsMgr::instance()->GetPlayerbotAI(targetBot))
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' is not a bot.", botName).c_str());
            return true;
        }
    }

    if (!playerName.empty())
    {
        targetPlayer = ObjectAccessor::FindPlayerByName(playerName);
        if (!targetPlayer)
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' not found.", playerName).c_str());
            return true;
        }
    }

    if (targetBot && targetPlayer)
    {
        // Reset specific bot-player sentiment
        SetBotPlayerSentiment(targetBot->GetGUID().GetRawValue(), targetPlayer->GetGUID().GetRawValue(), g_SentimentDefaultValue);
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Reset sentiment between bot '{}' and player '{}' to default ({:.3f}).",
                                targetBot->GetName(), targetPlayer->GetName(), g_SentimentDefaultValue).c_str());
    }
    else if (targetBot)
    {
        // Reset all sentiments for this bot
        uint64_t botGuid = targetBot->GetGUID().GetRawValue();
        std::lock_guard<std::mutex> lock(g_SentimentMutex);

        auto botIt = g_BotPlayerSentiments.find(botGuid);
        if (botIt != g_BotPlayerSentiments.end())
        {
            uint32_t count = botIt->second.size();
            g_BotPlayerSentiments.erase(botIt);

            for (auto it = g_DirtySentiments.begin(); it != g_DirtySentiments.end(); )
            {
                if (it->first == botGuid)
                    it = g_DirtySentiments.erase(it);
                else
                    ++it;
            }

            CharacterDatabase.Execute(SafeFormat(
                "DELETE FROM mod_ollama_chat_bot_player_sentiments WHERE bot_guid = {}", botGuid).c_str());
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: Reset all sentiment data for bot '{}' ({} records).",
                                    targetBot->GetName(), count).c_str());
        }
        else
        {
            handler->PSendSysMessage("%s", fmt::format("OllamaChat: No sentiment data found for bot '{}'.", targetBot->GetName()).c_str());
        }
    }
    else if (targetPlayer)
    {
        // Reset all sentiments involving this player
        uint64_t playerGuid = targetPlayer->GetGUID().GetRawValue();
        std::lock_guard<std::mutex> lock(g_SentimentMutex);

        uint32_t count = 0;
        for (auto& [botGuid, playerMap] : g_BotPlayerSentiments)
        {
            auto playerIt = playerMap.find(playerGuid);
            if (playerIt != playerMap.end())
            {
                playerMap.erase(playerIt);
                count++;
            }
        }

        for (auto it = g_DirtySentiments.begin(); it != g_DirtySentiments.end(); )
        {
            if (it->second == playerGuid)
                it = g_DirtySentiments.erase(it);
            else
                ++it;
        }

        CharacterDatabase.Execute(SafeFormat(
            "DELETE FROM mod_ollama_chat_bot_player_sentiments WHERE player_guid = {}", playerGuid).c_str());

        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Reset all sentiment data involving player '{}' ({} records).",
                                targetPlayer->GetName(), count).c_str());
    }

    return true;
}

bool OllamaChatConfigCommand::HandleOllamaPersonalityGetCommand(ChatHandler* handler, char const* args)
{
    std::string const botName = OllamaArg(OllamaSplitArgs(args), 0);
    if (botName.empty())
    {
        handler->SendSysMessage("Usage: .ollama personality get <botName>");
        return true;
    }

    Player* bot = ObjectAccessor::FindPlayerByName(botName);
    if (!bot)
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' not found.", botName).c_str());
        return true;
    }

    if (!PlayerbotsMgr::instance()->GetPlayerbotAI(bot))
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' is not a bot.", botName).c_str());
        return true;
    }

    std::string personality = GetBotPersonality(bot);
    std::string prompt = GetPersonalityPromptAddition(personality);

    handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' has personality '{}'", botName, personality).c_str());
    handler->PSendSysMessage("%s", fmt::format("  Prompt: {}", prompt).c_str());

    return true;
}

bool OllamaChatConfigCommand::HandleOllamaPersonalitySetCommand(ChatHandler* handler, char const* args)
{
    std::vector<std::string> const parts = OllamaSplitArgs(args);
    std::string const botName       = OllamaArg(parts, 0);
    std::string const personality   = OllamaArg(parts, 1);

    if (botName.empty() || personality.empty())
    {
        handler->SendSysMessage("Usage: .ollama personality set <botName> <personality>");
        return true;
    }

    Player* bot = ObjectAccessor::FindPlayerByName(botName);
    if (!bot)
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Bot '{}' not found.", botName).c_str());
        return true;
    }

    if (!PlayerbotsMgr::instance()->GetPlayerbotAI(bot))
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Player '{}' is not a bot.", botName).c_str());
        return true;
    }

    if (!PersonalityExists(personality))
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Personality '{}' does not exist. Use '.ollama personality list' to see available personalities.", personality).c_str());
        return true;
    }

    if (SetBotPersonality(bot, personality))
    {
        std::string prompt = GetPersonalityPromptAddition(personality);
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Set bot '{}' personality to '{}'", botName, personality).c_str());
        handler->PSendSysMessage("%s", fmt::format("  Prompt: {}", prompt).c_str());
    }
    else
    {
        handler->PSendSysMessage("%s", fmt::format("OllamaChat: Failed to set personality for bot '{}'.", botName).c_str());
    }

    return true;
}

bool OllamaChatConfigCommand::HandleOllamaPersonalityListCommand(ChatHandler* handler, char const* /*args*/)
{
    std::vector<std::string> personalities = GetAllPersonalityKeys();

    if (personalities.empty())
    {
        handler->SendSysMessage("OllamaChat: No personalities loaded.");
        return true;
    }

    handler->PSendSysMessage("%s", fmt::format("OllamaChat: Available personalities ({} total, {} random-assignable):",
                            personalities.size(), g_PersonalityKeysRandomOnly.size()).c_str());

    for (const auto& personality : personalities)
    {
        std::string prompt = GetPersonalityPromptAddition(personality);

        // Check if this personality is manual-only
        bool isManualOnly = (std::find(g_PersonalityKeysRandomOnly.begin(), g_PersonalityKeysRandomOnly.end(), personality)
                            == g_PersonalityKeysRandomOnly.end());

        std::string manualTag = isManualOnly ? " [MANUAL ONLY]" : "";

        handler->PSendSysMessage("%s", fmt::format("  - {}{}", personality, manualTag).c_str());
        handler->PSendSysMessage("%s", fmt::format("    {}", prompt).c_str());
    }

    return true;
}


// ---------------------------------------------------------------------------
// Diagnostics
// ---------------------------------------------------------------------------

bool OllamaChatConfigCommand::HandleOllamaStatusCommand(ChatHandler* handler, char const* /*args*/)
{
    const OllamaDispatchStats dispatch = OllamaDispatch_GetStats();
    const GovernorStats       gov      = Governor_GetStats();

    handler->SendSysMessage("|cff00ff00[Ollama Chat] Status|r");
    // The API key is deliberately not shown here.
    handler->PSendSysMessage("%s", fmt::format("Module: {}   Provider: {}   Endpoint: {}   Model: {}   ApiKey: {}   HTTPS: {}",
                             g_Enable ? "enabled" : "DISABLED",
                             OllamaProvider_Name(g_OllamaProvider),
                             g_OllamaUrl, g_OllamaModel,
                             g_OllamaApiKey.empty() ? "not set" : "set",
                             OllamaHttp_TlsAvailable() ? "available" : "NOT BUILT (no OpenSSL)").c_str());
    handler->PSendSysMessage("%s", fmt::format("Think: {}", OllamaCapability_StatusText()).c_str());

    handler->PSendSysMessage("%s", fmt::format("Dispatcher: {} workers, {} queued, {} in flight, {} awaiting delivery",
                             dispatch.workers, dispatch.queuedRequests,
                             dispatch.inFlight, dispatch.pendingDeliveries).c_str());
    handler->PSendSysMessage("%s", fmt::format("Totals: {} submitted, {} delivered, {} failed",
                             (unsigned long long)dispatch.totalSubmitted,
                             (unsigned long long)dispatch.totalDelivered,
                             (unsigned long long)dispatch.totalFailed).c_str());
    handler->PSendSysMessage("%s", fmt::format("Dropped: {} queue-full, {} empty-after-cleanup, {} by governor",
                             (unsigned long long)dispatch.totalDroppedQueueFull,
                             (unsigned long long)dispatch.totalDroppedEmpty,
                             (unsigned long long)dispatch.totalDroppedGovernor).c_str());

    handler->PSendSysMessage("%s", fmt::format("Governor: {} bots, {} scopes tracked, {} sends in the last minute",
                             gov.trackedBots, gov.trackedScopes, gov.sendsLastMinute).c_str());
    handler->PSendSysMessage("%s", fmt::format("Blocked: {} cooldown, {} rate, {} repetition, {} chain-depth, {} no-audience",
                             gov.blockedCooldown, gov.blockedRate, gov.blockedRepetition,
                             gov.blockedChainDepth, gov.blockedNoAudience).c_str());

    handler->PSendSysMessage("%s", fmt::format("Roleplay: {} (strictness {})   Emote reactions: {}",
                             g_RoleplayEnable ? "on" : "off",
                             (uint32)g_RoleplayStrictness,
                             g_EnableEmoteReactions ? "on" : "off").c_str());
    handler->PSendSysMessage("%s", fmt::format("Topic weights: people {} / world {} / activity {} / self {} / guild {}",
                             g_TopicWeightPeople, g_TopicWeightWorld, g_TopicWeightActivity,
                             g_TopicWeightSelf, g_TopicWeightGuild).c_str());

    if (!dispatch.lastError.empty())
        handler->PSendSysMessage("|cffff0000Last error:|r %s", dispatch.lastError.c_str());
    else
        handler->SendSysMessage("Last error: none");

    return true;
}

bool OllamaChatConfigCommand::HandleOllamaTestCommand(ChatHandler* handler, char const* args)
{
    std::string text(args ? args : "");
    if (text.empty())
    {
        handler->SendSysMessage("Usage: .ollama test <prompt>");
        handler->SetSentErrorMessage(true);
        return false;
    }

    handler->SendSysMessage("[Ollama Chat] Sending test prompt, please wait...");

    // Blocking HTTP must not run on the world thread, so do the round trip on
    // a scratch thread and report from there. Turns "the bots are quiet" into
    // a one-command diagnosis: you see the raw output and the cleaned output
    // side by side.
    std::thread([text]()
    {
        OllamaApiResult api = QueryOllama(text, OllamaRequestKind::ChatReply);

        if (!api.ok)
        {
            LOG_INFO("server.ollamachat", "[Ollama Chat] TEST FAILED after {}ms: {}",
                     api.latencyMs, api.error.empty() ? "unknown error" : api.error);
            return;
        }

        uint32_t emote = 0;
        const std::string cleaned = ProcessLlmResponse(api.text, "Tester", &emote);

        LOG_INFO("server.ollamachat", "[Ollama Chat] TEST ok in {}ms (think={}).",
                 api.latencyMs, api.thinkUsed ? "yes" : "no");
        LOG_INFO("server.ollamachat", "[Ollama Chat] TEST raw     : {}", api.text);
        LOG_INFO("server.ollamachat", "[Ollama Chat] TEST cleaned : {}", cleaned);
        if (emote)
            LOG_INFO("server.ollamachat", "[Ollama Chat] TEST emote   : {}", emote);
        if (!api.thinking.empty())
            LOG_INFO("server.ollamachat", "[Ollama Chat] TEST thinking: {}", api.thinking);
    }).detach();

    handler->SendSysMessage("[Ollama Chat] Result will appear in the server log (server.ollamachat).");
    return true;
}
