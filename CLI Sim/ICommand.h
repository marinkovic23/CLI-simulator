#ifndef ____ICOMMAND_H____
#define ____ICOMMAND_H____

#include <iostream>
#include <string>
#include <vector>
#include "Parser.h"




class ICommand {
public:
    virtual std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious = "", bool hasInput = false) = 0;
    virtual ~ICommand() = default;
};






#endif
