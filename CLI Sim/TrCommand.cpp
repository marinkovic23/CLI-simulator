#include "TrCommand.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

string TrCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    string input;
    string fromStr, toStr;

    if (!hasInput) {
        if (tokens.size() == 3) {
            // 3 tokens: input source, from, to
            const string& inputSource = tokens[0].text;
            fromStr = tokens[1].text;
            toStr = tokens[2].text;

            if (!tokens[1].quotedArgument || !tokens[2].quotedArgument) {
                cout << "Error. You must use quoted arguments for From and To strings of tr.";
                return "";
            }

            ifstream file(inputSource);
            if (file.is_open()) {
                stringstream buffer;
                buffer << file.rdbuf();
                input = buffer.str();
                file.close();
            }
            else {
                input = inputSource;
            }
        }
        else if (tokens.size() == 1) {
            // Only fromStr provided, prompt for multiline input
            fromStr = tokens[0].text;
            toStr = "";

            if (!tokens[0].quotedArgument) {
                cout << "Error. The From string in tr must be quoted.";
                return "";
            }

            //cout << "(Enter multiline input, then Ctrl+Z and Enter to finish)\n";
            string line;
            while (getline(cin, line)) {
                input += line + "\n";
            }
            if (!input.empty()) input.pop_back();
            cin.clear();
        }
        else {
            return "Error: tr requires either 1 or 3 arguments when not in pipeline.";
        }
    }
    else {
        //Pipe input: 1 or 2 tokens expected
        if (tokens.empty() || tokens.size() > 2) {
            return "Error: tr in pipeline must have 1 or 2 arguments.";
        }

        if (!tokens[0].quotedArgument) {
            cout << "Error. The From argument in tr must be quoted.";
            return "";
        }

        if (tokens.size() == 2 && !tokens[1].quotedArgument) {
            cout << "Error. The To argument in tr must be quoted.";
            return "";
        }

        fromStr = tokens[0].text;
        toStr = (tokens.size() == 2) ? tokens[1].text : "";
        input = inputFromPrevious;
    }

    size_t pos = 0;
    while ((pos = input.find(fromStr, pos)) != string::npos) {
        input.replace(pos, fromStr.length(), toStr);
        pos += toStr.length();
    }

    return input;
}

