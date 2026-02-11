#include "EchoCommand.h"
#include <fstream>
#include <sstream>

using namespace std;

string EchoCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    //If input comes from pipeline or redirection
    if (hasInput) {
        if (!tokens.empty()) {
            if (tokens[0].text != ">" || tokens[0].text != ">>") {
                cout << "Error. When in a pipeline, echo cannot take an argument that is not output redirection.";
                return "";
            }

        }



        return inputFromPrevious;
    }

    if (!tokens.empty()) {
        if (tokens.size() == 1) {
            std::ifstream file(tokens[0].text);
            if (file) {
                ostringstream ss;
                ss << file.rdbuf();
                return ss.str();
            }
            else if (!tokens[0].quotedArgument) {
                cout << "Error: not a legitimate file name!" << endl;
                return "";
            }
            else if (tokens[0].quotedArgument) {
                return tokens[0].text;
            }
        }
        else if (tokens.size() == 2){
            if (tokens[0].text != "<" && tokens[0].text != ">" && tokens[0].text != ">>") {
                cout << "Error. Invalid arguments for echo";
                return "";
            }
        }
        else if (tokens.size() == 3 || tokens.size() == 4) {
            if (tokens[tokens.size() - 2].text != ">" && tokens[tokens.size() - 2].text != ">>") {
                cout << "Error. Invalid arguments for echo";
                return "";
            }
        }
    }


    //If no input and no tokens ask for input until eof
    //cout << "(Enter text, then Ctrl+Z and Enter to finish)" << endl;
    string result;
    string line;
    while (getline(cin, line)) {
        result += line + "\n";
    }
    if (!result.empty()) result.pop_back();
    cin.clear();
    return result;
}

