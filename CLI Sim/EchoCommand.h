#ifndef ____ECHOCOMMAND_H____
#define ____ECHOCOMMAND_H____

#include "ICommand.h"
#include "CommandInterpreter.h"




class EchoCommand : public ICommand {
public:
    EchoCommand(CommandInterpreter* interpreter) : interpreter(interpreter) {}



    std::string execute(const std::vector<token>& tokens,
        const std::string& inputFromPrevious = "", bool hasInput = false) override;
private:
    CommandInterpreter* interpreter;
};

#endif
