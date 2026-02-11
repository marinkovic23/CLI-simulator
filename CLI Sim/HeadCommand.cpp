#include "HeadCommand.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

using namespace std;

string HeadCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    if (tokens.empty()) {
        return "Error: head requires a modality like -5.";
    }

    const string& mod = tokens[0].text;
    if (mod.size() < 2 || mod.substr(0, 2) != "-n") {
        return "Error: head modality must be in the form -n<number>.";
    }

    string numStr = mod.substr(2);
    for (char c : numStr) {
        if (!isdigit(c)) {
            return "Error: line count must be a valid number.";
        }
    }

    int n = stoi(numStr);
    if (n < 0 || n > 99999) {
        return "Error: line count must be between 0 and 99999.";
    }

    string input;

    if (hasInput) {
        input = inputFromPrevious;
    }

    else if (tokens.size() >= 2) {
        const string& arg = tokens[1].text;
        ifstream file(arg);
        if (file.is_open()) {
            stringstream buffer;
            buffer << file.rdbuf();
            input = buffer.str();
            file.close();
        }
        else if (tokens[1].quotedArgument){
            input = arg;
        }
        else {
            cout << "Invalid argument for head";
        }
    }
    else if (tokens.size() == 1){
        //cout << Enter multiline input << endl;
        string line;
        while (getline(cin, line)) {
            input += line + "\n";
        }
        if (!input.empty()) input.pop_back();
        cin.clear();
    }

    istringstream iss(input);
    ostringstream oss;
    string line;
    int count = 0;

    while (getline(iss, line) && count < n) {
        oss << line << "\n";
        ++count;
    }
    string result = oss.str();

    if (!oss.str().empty()) result.pop_back();
   


    return result;
}
