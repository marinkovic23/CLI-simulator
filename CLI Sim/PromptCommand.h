#ifndef PROMPTCOMMAND_H
#define PROMPTCOMMAND_H

#include "ICommand.h"
#include <string>
#include <vector>

class CommandInterpreter;

class PromptCommand : public ICommand {
private:
    CommandInterpreter* interpreter;
public:
    PromptCommand(CommandInterpreter* interpreter);
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
