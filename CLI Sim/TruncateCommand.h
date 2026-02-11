#ifndef ____TRUNCATECOMMAND_H____
#define ____TRUNCATECOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>

class TruncateCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif 
