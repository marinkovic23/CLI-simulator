#include "BatchCommand.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

BatchCommand::BatchCommand(CommandInterpreter* interpreter)
    : interpreter(interpreter) {}

string BatchCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    string rawInput;

    if (hasInput) {
        rawInput = inputFromPrevious;
    }
    else if (!tokens.empty()) {
        const string& arg = tokens[0].text;

        ifstream file(arg);
        if (file.is_open()) {
            stringstream buffer;
            buffer << file.rdbuf();
            rawInput = buffer.str();
            file.close();
        }
        else {
            rawInput = arg;
        }
    }
    else {
        return "Error: no input provided for batch.\n";
    }

    istringstream iss(rawInput);
    string line;
    ostringstream output;

    while (getline(iss, line)) {
        if (line.empty()) continue;
        interpreter->handleInput(line, output);
    }


    string finalOutput = output.str();

    if (!finalOutput.empty() && finalOutput.back() == '\n') {
        finalOutput.pop_back();
    }

    return finalOutput;

}
