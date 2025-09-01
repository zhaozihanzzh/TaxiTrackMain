#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <list>
#include <cmath>
#include <unordered_map>
#include <queue>
#include <cstring>
#include "Coordinate.hpp"

using std::cin;
using std::cout;
using std::ifstream;
using std::vector;
using std::list;
using std::unordered_map;
using std::priority_queue;

//float getDistance(float A_x, float A_y, float B_x, float B_y) noexcept;
// 正态分布 μ=0，δ=20m

struct Road {
    short roadId;
    char roadName[32]; // UTF-8 中文是 3 字节（最长的是G1北京-哈尔滨高速公路）
    list<Coordinate> coordinates; // 先放入经度，后放入纬度
};

struct AdjacencyJunctionRelation {
    AdjacencyJunctionRelation(short _roadId, int _junctionId, double _distance):
        roadID(_roadId), junctionId(_junctionId), distance(_distance) {}
    short roadID; // 邻接的道路的 ID
    int junctionId;
    double distance;
};
struct RoadCmp {
    RoadCmp(int _jId1, int _jId2, double _distanceFromStart): junctionId1(_jId1), junctionId2(_jId2), distanceFromStart(_distanceFromStart) {}
    int junctionId1, junctionId2;
    double distanceFromStart;
    bool operator<(const RoadCmp & arg) const {
        return distanceFromStart > arg.distanceFromStart;
    }
};
struct Track {
    Track(Track *_father = nullptr): father(_father), referenceCount(0) {
        if (_father) {
            ++_father->referenceCount;
        }
    }
    void deleteAncestor() {
        // 自己可以被删除，同时把其父亲的引用计数 - 1
        if (father && ((--father->referenceCount) == 0)) {
            father->deleteAncestor();
            delete father;
        }
        father = nullptr;
    }
    ~Track() {
        if (father) {
            if (father->referenceCount <= 0) cout << "Error: wrong refcount\n";
            --father->referenceCount;
        }
    }
    list<Coordinate> roadCoordinate; // 按照 源经度 - 源纬度 - 终经度 - 终纬度顺序放入
    list<short> id; // 保存的是 id
    Coordinate candidate;
    short date;
    short hour;
    short minute;
    short second;
    Track *father;
    unsigned int referenceCount; // 引用计数
};
// 概率，候选点的坐标，所在的候选路段两端点，链表记录它的轨迹（每个“轨迹”又包括候选路段的两端点坐标和候选路段的 ID）
struct Candidate {
    /* Candidate(double _probability, float _longitude, float _latitude, float _roadSrcLongitude, 
              float _roadSrcLatitude, float _roadDestLongitude, float _roadDestLatitude, Track _track): 
                probability(_probability), longitude(_longitude), latitude(_latitude), roadSrcLongitude(_roadSrcLongitude),
                roadSrcLatitude(_roadSrcLatitude), roadDestLongitude(_roadDestLongitude), roadDestLatitude(_roadDestLatitude),
                track(_track) {} */
    /*Candidate(double _probability, short _roadId, list<Coordinate>::const_iterator _point, list<Coordinate>::const_iterator _segmentBegin,
             list<Coordinate>::const_iterator _segmentEnd, Track _track):
             // 我建议改成保存 roadId 和这一段的局部端点
             probability(_probability), roadId(_roadId), point(_point), segmentBegin(_segmentBegin), segmentEnd(_segmentEnd), track(_track) {}*/
    Candidate(double _probability, short _roadId, float _pointLon, float _pointLat, list<Coordinate>::const_iterator _segmentBegin,
         list<Coordinate>::const_iterator _segmentEnd, Track *_track):
         // 我建议改成保存 roadId 和这一段的局部端点
         probability(_probability), roadId(_roadId), longitude(_pointLon), latitude(_pointLat), segmentBegin(_segmentBegin), segmentEnd(_segmentEnd), track(_track) {}
    double probability;
    short roadId;
    float longitude;
    float latitude;
    /*float roadSrcLongitude;
    float roadSrcLatitude;
    float roadDestLongitude;
    float roadDestLatitude; */
    //list<Coordinate>::const_iterator point;
    list<Coordinate>::const_iterator segmentBegin; // 一小段路的起始点
    list<Coordinate>::const_iterator segmentEnd; // 一小段路的终点
    Track *track;
    bool operator<(const Candidate & arg) const {
        return probability < arg.probability;
    }
    bool operator==(const Candidate & arg) const {
        return (longitude == arg.longitude && latitude == arg.latitude);
        
        //return (point->longitude == arg.point->longitude && point->latitude == arg.point->latitude);
    }
    ~Candidate() {
        /*if (track->father) {
            if (track->father->referenceCount == 0) {
                cout << "Error: ref count err.\n";
            }
            --track->father->referenceCount;
            track->father = nullptr;
        }*/
        delete track;
        track = nullptr;
    }
};
struct DijkReturn {
    double distance;
    list<short> roadId;
    list<Coordinate> roadCoordinate; // 源 - 终
    // bool operator<(const DijkReturn & arg) const {
    //     return distance < arg.distance;
    // }
};
#define DBL_MAX          1.7976931348623158e+308
#define VERY_FAR 1000
#define SEARCH_PREV -1
#define SEARCH_NEXT 1
#define SEARCH_BOTH 0

void readGeojson();
DijkReturn *dijkstra(list<Coordinate>::const_iterator sourcePoint/*lon*/, const list<Coordinate>::const_iterator & sourceBegin,
        const list<Coordinate>::const_iterator & sourceEnd, short sourceRoadId, short sourceDirection, list<Coordinate>::const_iterator destPoint,
        const list<Coordinate>::const_iterator & destBegin, const list<Coordinate>::const_iterator & destEnd, short destRoadId, short destDirection);//(int source_ID, float source_lon, float source_lat, int dest_ID, float dest_lon, float dest_lat);
void calculateTaxiPath(int taxiNo);
void generateAdjacencyList();
// 返回 id，如果不是则直接返回 -1
int getJunction(float longitude, float latitude);
void storeJunction(float longitude, float latitude, int id);
const DijkReturn *min(const DijkReturn *a, const DijkReturn *b) {
    return (a->distance < b->distance ? a : b);
}
DijkReturn *min(DijkReturn *a, DijkReturn *b) {
    return (a->distance < b->distance ? a : b);
}
