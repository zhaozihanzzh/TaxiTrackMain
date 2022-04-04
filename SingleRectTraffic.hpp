#ifndef SINGLERECTTRAFFIC_HPP
#define SINGLERECTTRAFFIC_HPP

#endif // SINGLERECTTRAFFIC_HPP
namespace SingleRectTraffic {
int** freqPerHour(int unit);
int** freqPerDay(short startHour, short startMinute, short startSecond, short endHour, short endMinute, short endSecond);
int readFileInput(int taxiNo, float a1longitude, float a1latitude, float a2longitude, float a2latitude);
}
