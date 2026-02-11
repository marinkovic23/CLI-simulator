#ifndef ____TOUCHCOMMAND_H____
#define ____TOUCHCOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>

class TouchCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
