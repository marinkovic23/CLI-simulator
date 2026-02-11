#ifndef ____WCCOMMAND_H____
#define ____WCCOMMAND_H____

#include "ICommand.h"
#include <string>
#include <vector>
#include <sstream>




class WcCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens,
        const std::string& inputFromPrevious = "", bool hasInput = false) override;
};






#endif

