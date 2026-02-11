#ifndef ____COMMANDFACTORY_H____
#define ____COMMANDFACTORY_H____


#include <iostream>
#include <string>
#include <vector>
#include "ICommand.h"

class CommandInterpreter;
class Parser;

class CommandFactory {

public:
	CommandFactory(CommandInterpreter* interpreter, Parser* parser);


	std::unique_ptr<ICommand> createCommand(const std::string& commandName) const;

private:
	CommandInterpreter* interpreter;
	Parser* parser;
};





#endif


