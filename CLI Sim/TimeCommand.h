#ifndef ____TIMECOMMAND_H____
#define ____TIMECOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>

class TimeCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
