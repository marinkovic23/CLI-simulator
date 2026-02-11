#ifndef ____TRCOMMAND_H____
#define ____TRCOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>

class TrCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
