#include "TimeCommand.h"
#include <chrono>
#include <sstream>
#include <stdexcept>

using namespace std;


string pad(int n) {
    return (n < 10 ? "0" : "") + to_string(n);
}

string TimeCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    if (hasInput) {
        return "Error: time cannot accept input from previous command.";
    }

    if (!tokens.empty()) {
        return "Error: time does not accept arguments.";
    }

    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);
    tm localTime;

    localtime_s(&localTime, &timeNow);

    int hour = localTime.tm_hour;
    int minute = localTime.tm_min;
    int second = localTime.tm_sec;

    return pad(hour) + ":" + pad(minute) + ":" + pad(second);
}
