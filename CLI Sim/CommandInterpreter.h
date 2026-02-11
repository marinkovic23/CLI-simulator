#ifndef ____COMMANDINTERPRETER_H____
#define ____COMMANDINTERPRETER_H____

#include <memory>
#include "Parser.h"


class CommandFactory;






class CommandInterpreter {
public:
    CommandInterpreter();
    ~CommandInterpreter();
    void run(); // main loop
    void handleInput(const std::string& input, std::ostream& outputStream = std::cout);
    void stop();
    void setPrompt(const std::string& newPrompt);
private:

    std::string prompt = "$";

    Parser parser;
    std::unique_ptr<CommandFactory> factory;

    bool running = true;
};












#endif
