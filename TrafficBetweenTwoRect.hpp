#include <iostream>
#include <fstream>
#include <list>
#include <cstring>
#include <cmath>
using std::cout;
using std::ifstream;
using std::list;
namespace TrafficBetweenTwoRect {
int readFileInput(int taxiNo, float a1longitude, float a1latitude, float a2longitude, float a2latitude, float b1longitude,
                   float b1latitude, float b2longitude, float b2latitude);
int** freqPerDay(short startHour, short startMinute, short startSecond, short endHour, short endMinute, short endSecond);
int** freqPerHour(int unit);
}
struct Traffic {
    Traffic(short _beginDay, short _beginHour, short _beginMin, short _beginSec, short _endDay, short _endHour,
            short _endMin, short _endSec, bool _isLeave): beginDay(_beginDay), beginHour(_beginHour), beginMin(_beginMin),
            beginSec(_beginSec), endDay(_endDay), endHour(_endHour), endMin(_endMin), endSec(_endSec), isLeave(_isLeave) {}
    short beginDay, beginHour, beginMin, beginSec, endDay, endHour, endMin, endSec;
    bool isLeave;
};
