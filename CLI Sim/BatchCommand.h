#ifndef ____BATCHCOMMAND_H____
#define ____BATCHCOMMAND_H____

#include "ICommand.h"
#include "CommandInterpreter.h"
#include <memory>

class BatchCommand : public ICommand {
public:
    BatchCommand(CommandInterpreter* interpreter);
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
private:
    CommandInterpreter* interpreter;
};


#endif
