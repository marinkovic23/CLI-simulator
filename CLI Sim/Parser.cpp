#include "Parser.h"
using namespace std;




std::vector<token> tokenize(const std::string& input) {
    std::vector<token> tokens;
    token current;
    string currentString;
    bool inQuotes = false;

    for (size_t i = 0; i < input.size(); ++i) {
        char ch = input[i];

        if (ch == '"') {
            if (inQuotes) {
                //Closing quote
                current.text = currentString;
                current.quotedArgument = true;
                tokens.push_back(current);

                current.quotedArgument = false;
                current.text.clear();

                currentString.clear();
                inQuotes = false;
            }
            else {
                //Opening quote
                inQuotes = true;
            }
        }
        else if (isspace(ch) && !inQuotes) {
            if (!currentString.empty()) {

                current.text = currentString;
                if (currentString.size() >= 5 && currentString.substr(currentString.size() - 4, 4) == ".txt") {
                    current.file = true;
                }

                tokens.push_back(current);
                currentString.clear();

                current.text.clear();
                current.file = false;
            }
        }
        else if ((ch == '<' || ch == '>') && !inQuotes) {
            if (!currentString.empty()) {
                current.text = currentString;
                if (currentString.size() >= 5 && currentString.substr(currentString.size() - 4, 4) == ".txt") {
                    current.file = true;
                }



                tokens.push_back(current);
                currentString.clear();

                current.text.clear();
                current.file = false;
            }

            if (ch == '>' && i + 1 < input.size() && input[i + 1] == '>') {
                current.text = ">>";
                tokens.push_back(current);

                
                currentString.clear();
                current.text.clear();
                ++i;
            }
            else {
                current.text = string(1, ch);

          

                tokens.push_back(current);
                currentString.clear();
                current.text.clear();
            }
        }
        else {
            currentString += ch;
        }
    }

    if (!currentString.empty()) {
        current.text = currentString;
        if (currentString.size() >= 5 && currentString.substr(currentString.size() - 4) == ".txt") {
            current.file = true;
        }
        tokens.push_back(current);
    }

    return tokens;
}



vector<ParsedCommand> Parser::parsePipeline(const string& line) {
    vector<ParsedCommand> pipeline;
    string currentSegment;
    bool inQuotes = false;

    for (size_t i = 0; i <= line.size(); ++i) {
        char ch = (i < line.size()) ? line[i] : '\0';

        if (ch == '"') {
            inQuotes = !inQuotes;
            currentSegment += ch;
        }
        else if ((ch == '|' || ch == '\0') && !inQuotes) {
            if (!currentSegment.empty()) {
                vector<token> tokens = tokenize(currentSegment);
                if (!tokens.empty()) {
                    string commandName = tokens[0].text;
                    vector<token> args(tokens.begin() + 1, tokens.end());
                    string inputRedirect;
                    string outputRedirect;
                    bool appendOutput = false;


                    for (size_t j = 0; j + 1 < args.size(); ++j) {
                        const string& op = args[j].text;
                        const string& file = args[j + 1].text;

                        if ((op == ">" || op == ">>") && outputRedirect.empty()) {
                            outputRedirect = file;
                            appendOutput = (op == ">>");
                        }
                        else if (op == "<" && inputRedirect.empty()) {
                            inputRedirect = file;
                        }
                    }

                    pipeline.push_back({
                        commandName,
                        args,
                        inputRedirect,
                        outputRedirect,
                        appendOutput
                        });
                }
            }
            currentSegment.clear();
        }
        else {
            currentSegment += ch;
        }
    }

    if (pipeline.empty()) {
        throw runtime_error("Invalid pipeline input.");
    }

    for (size_t i = 0; i < pipeline.size(); ++i) {
        const ParsedCommand& cmd = pipeline[i];

        if (i != 0 && !cmd.inputRedirect.empty()) {
            throw std::runtime_error("Only the first command in a pipeline may use input redirection.");
        }

        if (i != pipeline.size() - 1 && !cmd.outputRedirect.empty()) {
            throw std::runtime_error("Only the last command in a pipeline may use output redirection.");
        }
    }


    return pipeline;
}


