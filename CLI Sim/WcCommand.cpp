#include "WcCommand.h"
#include <iostream>
#include <sstream>
#include <fstream>


using namespace std;

string WcCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    if (tokens.empty()) {
        return "Error: missing modality.";
    }

    string modality = tokens[0].text;
    string input;

    if (hasInput) {
        input = inputFromPrevious;
    }
    else if (tokens.size() >= 2) {
        string source = tokens[1].text;
        ifstream file(source);
        if (file.is_open()) {
            ostringstream buffer;
            buffer << file.rdbuf();
            input = buffer.str();
            file.close();
        }
        else if (tokens[1].quotedArgument) {
            input = source;
        }
        else {
            cout << "Invalid arguments for wc.";
            return "";
        }
    }
    else {
        //cout << "(Enter text, then Ctrl+Z and Enter to finish)\n";
        string line;
        while (getline(cin, line)) {
            input += line + "\n";
        }
        if (!input.empty()) input.pop_back();
        cin.clear();
    }

    if (modality == "-c") {
        return to_string(input.size());
    }
    else if (modality == "-w") {
        istringstream iss(input);
        size_t wordCount = 0;
        string word;
        while (iss >> word) wordCount++;
        return to_string(wordCount);
    }
    else {
        return "Error: Unsupported modality for wc. Use -c or -w.";
    }
}
