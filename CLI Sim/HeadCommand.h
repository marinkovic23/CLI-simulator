#ifndef ____HEADCOMMAND_H____
#define ____HEADCOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>

class HeadCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
