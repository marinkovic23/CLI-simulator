#include "CommandFactory.h"
#include "Parser.h"
#include "EchoCommand.h"
#include "WcCommand.h"
#include "TimeCommand.h"
#include "DateCommand.h"
#include "PromptCommand.h"
#include "TouchCommand.h"
#include "TruncateCommand.h"
#include "RmCommand.h"
#include "TrCommand.h"
#include "HeadCommand.h"
#include "BatchCommand.h"








using namespace std;


CommandFactory::CommandFactory(CommandInterpreter* interpreter, Parser* parser)
    : interpreter(interpreter), parser(parser) {}


std::unique_ptr<ICommand> CommandFactory::createCommand(const std::string& commandName) const {
    if (commandName == "echo") {
        return make_unique<EchoCommand>(interpreter);
    }
    if (commandName == "wc") {
        return make_unique<WcCommand>();
    }
    if (commandName == "time") {
        return make_unique<TimeCommand>();
    }
    if (commandName == "date") {
        return make_unique<DateCommand>();
    }
    if (commandName == "prompt") {
        return make_unique<PromptCommand>(interpreter);
    }
    if (commandName == "touch") {
        return make_unique<TouchCommand>();
    }
    if (commandName == "truncate") {
        return make_unique<TruncateCommand>();
    }
    if (commandName == "rm") {
        return make_unique<RmCommand>();
    }
    if (commandName == "tr") {
        return make_unique<TrCommand>();
    }
    if (commandName == "head") {
        return make_unique<HeadCommand>();
    }
    if (commandName == "batch") {
        return make_unique<BatchCommand>(interpreter);
    }
    throw std::runtime_error("Unknown command: " + commandName);
}
