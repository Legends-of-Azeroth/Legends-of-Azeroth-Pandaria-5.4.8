#ifndef MOD_OLLAMA_CHAT_COMMAND_H
#define MOD_OLLAMA_CHAT_COMMAND_H

#include "ScriptMgr.h"
#include "Chat.h"

// LoA port: the core's command system supports (ChatHandler*, char const*)
// handlers with RBAC permissions, so the typed AC handlers
// (Optional<std::string>, Tail, float) were converted to explicit
// whitespace parsing inside each handler.
class OllamaChatConfigCommand : public CommandScript
{
public:
    OllamaChatConfigCommand();
    ChatCommandTable GetCommands() const override;

    static bool HandleOllamaReloadCommand(ChatHandler* handler, char const* /*args*/);
    static bool HandleOllamaSentimentViewCommand(ChatHandler* handler, char const* args);
    static bool HandleOllamaSentimentSetCommand(ChatHandler* handler, char const* args);
    static bool HandleOllamaSentimentResetCommand(ChatHandler* handler, char const* args);
    static bool HandleOllamaPersonalityGetCommand(ChatHandler* handler, char const* args);
    static bool HandleOllamaPersonalitySetCommand(ChatHandler* handler, char const* args);
    static bool HandleOllamaPersonalityListCommand(ChatHandler* handler, char const* /*args*/);

    // Diagnostics. Half of what was wrong with this module was invisible
    // because there was no way to ask it what it thought it was doing.
    static bool HandleOllamaStatusCommand(ChatHandler* handler, char const* /*args*/);
    static bool HandleOllamaTestCommand(ChatHandler* handler, char const* args);
};

#endif // MOD_OLLAMA_CHAT_COMMAND_H
