#include "DateCommand.h"
#include <chrono>
#include <stdexcept>

using namespace std;

string DateCommand::execute(const vector<token>& tokens, const string& inputFromPrevious, bool hasInput) {
    if (hasInput) {
        return "Error: date cannot accept input from previous command.";
    }

    if (!tokens.empty()) {
        return "Error: date does not accept arguments.";
    }

    auto now = chrono::system_clock::now();
    time_t timeNow = chrono::system_clock::to_time_t(now);
    tm localTime;

    localtime_s(&localTime, &timeNow);

    int day = localTime.tm_mday;
    int month = localTime.tm_mon + 1;
    int year = localTime.tm_year + 1900;

    auto pad = [](int n) -> string {
        return (n < 10 ? "0" : "") + to_string(n);
        };

    return pad(day) + "." + pad(month) + "." + to_string(year);
}
