#include "TouchCommand.h"
#include <fstream>
#include <stdexcept>

using namespace std;

string TouchCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    if (hasInput) {
        return "Error: touch cannot accept piped input.";
    }

    if (tokens.size() != 1) {
        return "Error: touch requires exactly one non-quoted filename.";
    }

    const string& filename = tokens[0].text;

    if (filename.size() < 5 || filename.substr(filename.size() - 4) != ".txt") {
        return "Error: filename must end with .txt";
    }

    if (filename.find_first_of("\\/:*?\"<>| ") != string::npos) {
        return "Error: filename contains invalid characters or spaces.";
    }

    ifstream infile(filename);
    if (infile.is_open()) {
        return "Warning: file already exists.";
    }

    ofstream outfile(filename);
    if (!outfile) {
        return "Error: failed to create file.";
    }

    return "File created: " + filename;
}
