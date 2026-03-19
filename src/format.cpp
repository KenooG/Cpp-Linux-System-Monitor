#include <string>
#include "format.h"

using std::string;
using std::to_string;


string TwoDigits(long number) {
    if (number < 10) {
        return "0" + to_string(number);
    }
    return to_string(number);
}

string Format::ElapsedTime(long seconds) { 
    long hours = seconds / 3600;
    long remainder = seconds % 3600;
    long minutes = remainder / 60;
    long secs = remainder % 60;

    
    return TwoDigits(hours) + ":" + TwoDigits(minutes) + ":" + TwoDigits(secs);
}