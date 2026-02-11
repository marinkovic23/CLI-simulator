#ifndef DATECOMMAND_H
#define DATECOMMAND_H

#include "ICommand.h"
#include <string>
#include <vector>

class DateCommand : public ICommand {
public:
    std::string execute(const std::vector<token>& tokens, const std::string& inputFromPrevious, bool hasInput) override;
};

#endif
