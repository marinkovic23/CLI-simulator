#include "RmCommand.h"
#include <fstream>
#include <cstdio>
#include <stdexcept>

using namespace std;

string RmCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    if (hasInput) {
        return "Error: rm cannot accept piped input.";
    }

    if (tokens.size() != 1) {
        return "Error: rm requires exactly one non-quoted filename.";
    }

    const string& filename = tokens[0].text;

    if (filename.size() < 5 || filename.substr(filename.size() - 4) != ".txt") {
        return "Error: filename must end with .txt";
    }

    if (filename.find_first_of("\\/:*?\"<>| ") != string::npos) {
        return "Error: filename contains invalid characters or spaces.";
    }

    ifstream infile(filename);
    if (!infile) {
        return "Error: file does not exist.";
    }
    infile.close();


    if (std::remove(filename.c_str()) != 0) {
        return "Error: failed to delete file.";
    }

    return "File deleted: " + filename;
}
