#ifndef SINGLERECTTRAFFIC_HPP
#define SINGLERECTTRAFFIC_HPP
#include "TrafficBetweenTwoRect.hpp"
namespace SingleRectTraffic {
int** freqPerHour(int unit);
int** freqPerDay(short startHour, short startMinute, short startSecond, short endHour, short endMinute, short endSecond);
int readFileInput(float a1longitude, float a1latitude, float a2longitude, float a2latitude);
extern list<Traffic> trafficList;
}
#endif // SINGLERECTTRAFFIC_HPP
