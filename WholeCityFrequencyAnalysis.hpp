#ifndef WHOLECITYFREQUENCYANANYSIS_HPP
#define WHOLECITYFREQUENCYANANYSIS_HPP
#include <list>
using std::list;
struct RoadItem {
    RoadItem(short _roadId, float _sourceLon, float _sourceLat, float _destLon, float _destLat, int _freq):
            roadId(_roadId), sourceLon(_sourceLon), sourceLat(_sourceLat), destLon(_destLon), destLat(_destLat), freq(_freq) {}
    //char roadName[30];
    short roadId;
    float sourceLon;
    float sourceLat;
    float destLon;
    float destLat;
    int freq;
    //double length;
};
struct RoadFreqCmp {
    bool operator()(RoadItem *a, RoadItem *b){
        return a->freq > b->freq;
    }
};
namespace WholeCityFrequencyAnalysis {
extern list<RoadItem *> *frequency;
int readInput(float minDistance, int itemNum);
void increaseFrequency(short roadId, float sourceLon, float sourceLat, float destLon, float destLat);
}
#endif // WHOLECITYFREQUENCYANANYSIS_HPP
