#include "CommandInterpreter.h"
#include "CommandFactory.h"
#include <fstream>
#include <sstream>



using namespace std;

CommandInterpreter::CommandInterpreter() {
    factory = std::make_unique<CommandFactory>(this, &parser);
}

CommandInterpreter::~CommandInterpreter() = default;


void CommandInterpreter::handleInput(const string& input, ostream& outputStream) {
    try {
        vector<ParsedCommand> pipeline = parser.parsePipeline(input);
        string intermediateOutput;
        bool inputProvided = false;

        //Check for multiple output redirections in last command
        const ParsedCommand& lastCmd = pipeline.back();
        int outputRedirCount = 0;
        token tok = {};

        for (int i = 0; i < lastCmd.tokens.size(); i++) {
            tok = lastCmd.tokens[i];
            if (tok.text == ">" || tok.text == ">>") {
                outputRedirCount++;
            }
        }
        if (outputRedirCount > 1) {
            cerr << "Error: Multiple output redirections are not allowed.\n";
            return;
        }

        //Input redirection for the first command
        const ParsedCommand& firstCmd = pipeline.front();
        if (!firstCmd.inputRedirect.empty()) {
            ifstream in(firstCmd.inputRedirect);
            if (!in) {
                cerr << "Error: Could not open input file.\n";
                return;
            }
            ostringstream ss;
            ss << in.rdbuf();
            intermediateOutput = ss.str();
            inputProvided = true;
        }

        //Execute commands in the pipeline
        for (size_t i = 0; i < pipeline.size(); i++) {
            const auto& cmdDef = pipeline[i];
            bool hasInput = (i > 0) || inputProvided;

            //Remove redirection tokens before sending to the command
            vector<token> cleanedTokens;
            for (size_t j = 0; j < cmdDef.tokens.size(); j++) {
                const string& t = cmdDef.tokens[j].text;

                if ((t == ">" || t == ">>" || t == "<") && j + 1 < cmdDef.tokens.size()) {
                    j++;
                    continue;
                }

                cleanedTokens.push_back(cmdDef.tokens[j]);
            }

            unique_ptr<ICommand> cmd = factory->createCommand(cmdDef.commandName);
            intermediateOutput = cmd->execute(cleanedTokens, intermediateOutput, hasInput);
        }

        //Output redirection for the last command
        if (!lastCmd.outputRedirect.empty()) {
            ofstream out;
            ios_base::openmode mode = ios::out;
            if (lastCmd.appendOutput) {
                mode |= ios::app;
            }

            out.open(lastCmd.outputRedirect, mode);
            if (!out) {
                cerr << "Error: Could not open output file.\n";
                return;
            }

            out << intermediateOutput;
        }
        else {
            outputStream << intermediateOutput << "\n";
        }

    }
    catch (const exception& ex) {
        cerr << "Error: " << ex.what() << "\n";
    }
}


void CommandInterpreter::setPrompt(const std::string& newPrompt) {
    prompt = newPrompt;
}


void CommandInterpreter::run() {
    string line;

    while (running) {
        cout << prompt + " ";
        if (!getline(cin, line)) break;
        handleInput(line);
    }
}


void CommandInterpreter::stop()
{
    running = false;
}
