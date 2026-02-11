#ifndef ____RMCOMMAND_H____
#define ____RMCOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>

class RmCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
