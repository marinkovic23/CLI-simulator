#include "PromptCommand.h"
#include "CommandInterpreter.h"

PromptCommand::PromptCommand(CommandInterpreter* interpreter) : interpreter(interpreter) {}

std::string PromptCommand::execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) {


    std::string newPrompt;

    if (hasInput) {
        newPrompt = inputFromPrevious;
    }
    else {
        if (tokens.size() != 1) {
            return "Error: prompt command requires one quoted argument or piped input.";
        }
        newPrompt = tokens[0].text;
    }

    interpreter->setPrompt(newPrompt);
    return "";
}
