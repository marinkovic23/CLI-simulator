#ifndef ____PARSER_H____
#define ____PARSER_H____

#include <iostream>
#include <string>
#include <vector>


typedef struct token {
    std::string text = "";
    bool file = false;
    bool quotedArgument = false;
} token;



struct ParsedCommand {
    std::string commandName;
    std::vector <token> tokens; // everything after the command name
    std::string inputRedirect;
    std::string outputRedirect;
    bool appendOutput = false;
};



class Parser {
public:
    ParsedCommand parse(const std::string& line);
    std::vector<ParsedCommand> parsePipeline(const std::string& line);
};




#endif
