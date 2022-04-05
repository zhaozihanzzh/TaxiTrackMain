#ifndef RECTFREQUENCYANALYSIS_HPP
#define RECTFREQUENCYANALYSIS_HPP
#include <iostream>
#include <fstream>
#include <list>
#include <cstring>
#include <queue>
#include <vector>
#include <iomanip>
using std::cout;
using std::ifstream;
using std::endl;
using std::list;
using std::priority_queue;
using std::vector;

#define NOT_STARTED 0
#define IN_START_RECT 1 // 两点都在矩形区域里
#define LEAVE_FROM_START_RECT 2

struct RoadSegment {
    RoadSegment(short _roadId, float _srcLon, float _srcLat, float _destLon, float _destLat):
                roadId(_roadId), sourceLon(_srcLon), sourceLat(_srcLat), destLon(_destLon), destLat(_destLat) {}
    short roadId;
    float sourceLon;
    float sourceLat;
    float destLon;
    float destLat;
};
struct RoadChain {
    RoadChain(list<RoadSegment *> *_roadList, int _freq): roadList(_roadList), freq(_freq) {}
    list<RoadSegment *> *roadList;
    int freq;
};
struct RoadChainFreqCmp {
    bool operator()(const RoadChain *a, const RoadChain *b) const {
        return a->freq > b->freq;
    }
};
namespace RectFrequencyAnalysis {
extern list<RoadChain> roadChain;
bool isInRectangle(float lefttopLon, float lefttopLat, float rightbottomLon, float rightbottomLat, float candidateLon, float candidateLat) noexcept;
int readFileInput(int taxiNo, float a1longitude, float a1latitude, float a2longitude, float a2latitude,
                   float b1longitude, float b1latitude, float b2longitude, float b2latitude);
bool compareRoadList(const list<RoadSegment *> & roadList1, const list<RoadSegment *> & roadList2);
}
#endif // RECTFREQUENCYANALYSIS_HPP
