#ifndef TRAVELTIMEANALYSIS_HPP
#define TRAVELTIMEANALYSIS_HPP
#include "RectFrequencyAnalysis.hpp"
struct FastestTime {
    FastestTime(short _taxiNo = 0, short _hour =24, short _minute = 0, short _second = 0): taxiNo(_taxiNo), fastestHour(_hour), fastestMinute(_minute), fastestSecond(_second) {}
    short taxiNo;
    short fastestHour;
    short fastestMinute;
    short fastestSecond;
};
namespace TravelTimeAnalysis {
extern list<RoadSegment *> **fastestRoads;
extern FastestTime *fastestTimes;
int readFileInput(int taxiNo, float a1longitude, float a1latitude, float a2longitude, float a2latitude, float b1longitude,
                  float b1latitude, float b2longitude, float b2latitude, int interval);
}
#endif // TRAVELTIMEANALYSIS_HPP
