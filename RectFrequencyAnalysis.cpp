// 频繁路径分析二：给定两个矩形区域 A 和 B，分析从 A 到 B 的最为繁忙的前 k 个路径。
// 具体来说，用元素为 list<RoadChain> 的数组作为总表存放访问过的路径（RoadChain 包含频率）
// 取从 A 中“跑出来”的第一条路作为起点，如果有出去后又进来的，那么直接忽略掉；取“跑进 B 的前一条”为终点。
// 
#include "RectFrequencyAnalysis.hpp"
#include <omp.h>

extern char** nameTable;
extern const char *TAXI_MATCH_PATH;
namespace RectFrequencyAnalysis {
list<RoadChain> roadChain;

inline bool isInRectangle(float lefttopLon, float lefttopLat, float rightbottomLon, float rightbottomLat, float candidateLon, float candidateLat) noexcept {
    return (candidateLon > lefttopLon && candidateLat < lefttopLat && candidateLon < rightbottomLon && candidateLat > rightbottomLat);
}
bool compareRoadList(const list<RoadSegment *> & roadList1, const list<RoadSegment *> & roadList2) {
    if (roadList1.size() != roadList2.size()) return false;
    list<RoadSegment *>::const_iterator i1 = roadList1.cbegin(), i2 = roadList2.cbegin();
    while (i1 != roadList1.cend()) {
        if ((*i1)->sourceLon == (*i2)->sourceLon && (*i1)->destLon == (*i2)->destLon && (*i1)->sourceLat == (*i2)->sourceLat && (*i1)->destLat == (*i2)->destLat) {
            ++i1; ++i2;
            continue;
        }
        if ((*i1)->sourceLon == (*i2)->destLon && (*i1)->destLon == (*i2)->sourceLon && (*i1)->sourceLat == (*i2)->destLat && (*i1)->destLat == (*i2)->sourceLat) {
            ++i1; ++i2;
            continue;
        }
        return false;
    }
    return true;
}
int readFileInput(float a1longitude, float a1latitude, float a2longitude, float a2latitude,
                   float b1longitude, float b1latitude, float b2longitude, float b2latitude) {
    #pragma omp parallel for
    for (int taxiNo = 1; taxiNo <= 10357; ++taxiNo) {
        char fileName[40];
        sprintf(fileName, "%s/taxi%d.txt", TAXI_MATCH_PATH, taxiNo);
        ifstream input(fileName);
        if (!input) {
            //cout << "No input in " << fileName << '\n';
            continue;
        }
        char buffer[128];
        // 2008-02-02 15:36:08 候选点经度,候选点纬度 起点经度,起点纬度 终点经度,终点纬度 道路id,道路编号及名称
        // 道路 id 取值在 [0, 17067]
        char number[20];
        short status = NOT_STARTED; // 上次的状态：0 - 尚未开始到 A，或已到达 B | 1 - 进入 A | 2 - 从 A 离开了
        float lastSrcLon = 0, lastSrcLat = 0, lastDestLon = 0, lastDestLat = 0;
        list<RoadSegment *> *roadList = new list<RoadSegment *>;
        while (input.getline(buffer, 128)) {
            int i = 20, j = 0;
            // 先读取候选点，判断是否在矩形中
            /*while (buffer[i] != ',') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float candidateLon;
            sscanf(number, "%f", &candidateLon);

            ++i; j = 0;
            while (buffer[i] != ' ') { // 候选点纬度
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float candidateLat;
            sscanf(number, "%f", &candidateLat);*/
            while (buffer[i] != ' ') ++i; // 越过候选点

            ++i; j = 0;
            while (buffer[i] != ',') { // 起点经度
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float sourceLon;
            sscanf(number, "%f", &sourceLon);

            ++i; j = 0;// 起点纬度
            while (buffer[i] != ' ') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float sourceLat;
            sscanf(number, "%f", &sourceLat);

            ++i; j = 0;
            while (buffer[i] != ',') { // 终点经度
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float destLon;
            sscanf(number, "%f", &destLon);

            ++i; j = 0;// 终点纬度
            while (buffer[i] != ' ') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float destLat;
            sscanf(number, "%f", &destLat);

            if ( (sourceLon == lastSrcLon && destLon == lastDestLon && sourceLat == lastSrcLat && destLat == lastDestLat)
               || (sourceLon == lastDestLon && destLon == lastSrcLon && sourceLat == lastDestLat && destLat == lastSrcLat)) {
                continue; // 和上次是同一路段
            }
            lastSrcLon = sourceLon; lastSrcLat = sourceLat; lastDestLon = destLon; lastDestLat = destLat;

            ++i; j = 0;
            while (buffer[i] != ',') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            int roadId;
            sscanf(number, "%d", &roadId);
            #pragma omp critical (rfa1)
            {
                if (nameTable[roadId] == nullptr) {
                    ++i; j = 0;
                    nameTable[roadId] = new char[32];
                    while (buffer[i] != 0) {
                        nameTable[roadId][j++] = buffer[i++];
                    }
                    nameTable[roadId][j] = 0;
                }
            }
            bool srcInA = isInRectangle(a1longitude, a1latitude, a2longitude, a2latitude, sourceLon, sourceLat);
            bool destInA = isInRectangle(a1longitude, a1latitude, a2longitude, a2latitude, destLon, destLat);
            if (srcInA || destInA) {
                if (status == LEAVE_FROM_START_RECT) {
                    // 上一段是没用的
                    delete *(--(roadList->end()));
                    roadList->pop_back();
                }

                if (srcInA && destInA) status = IN_START_RECT;
                else {
                    status = LEAVE_FROM_START_RECT;
                    roadList->emplace_back(new RoadSegment(roadId, sourceLon, sourceLat, destLon, destLat));
                }
            }
            if (isInRectangle(b1longitude, b1latitude, b2longitude, b2latitude, destLon, destLat) ||
                isInRectangle(b1longitude, b1latitude, b2longitude, b2latitude, sourceLon, sourceLat)) {
                if (status == IN_START_RECT || status == LEAVE_FROM_START_RECT) {
                    // 到达终点了
                    roadList->emplace_back(new RoadSegment(roadId, sourceLon, sourceLat, destLon, destLat));
                    bool hasFound = false;
                    #pragma omp critical (rfa2)
                    {
                        for (RoadChain & a : roadChain) {
                            if (compareRoadList(*(a.roadList), *roadList)) {
                                ++a.freq;
                                hasFound = true;
                                for (list<RoadSegment *>::iterator deleter = roadList->begin(); deleter != roadList->cend(); ++deleter) {
                                    delete *(deleter);
                                }
                                delete roadList;
                                break;
                            }
                        }
                        if (!hasFound) {
                            roadChain.emplace_back(roadList, 1);
                        }
                    }
                    status = NOT_STARTED;
                    roadList = new list<RoadSegment *>;
                }
            } else if (!srcInA && !destInA) {
                 if (status == IN_START_RECT || status == LEAVE_FROM_START_RECT) {
                     status = LEAVE_FROM_START_RECT;
                     roadList->emplace_back(new RoadSegment(roadId, sourceLon, sourceLat, destLon, destLat));
                 }
            }
            //cout<<candidateLon<<','<<candidateLat<<','<<sourceLon<<','<<sourceLat<<' '<<destLon<<','<<destLat<<endl;

        }
        input.close();

        for (RoadSegment *del : *roadList) {
            delete del;
        }
        delete roadList;
    }
    return 0;
}
/*int main() {
    int K = 10;
    for (int i = 1; i <= 10357; ++i) {
        readFileInput(i, 116.35, 39.91, 116.40, 39.8, 116.45,39.9 ,116.55, 39.8, K);
    }

    priority_queue<const RoadChain *, vector<const RoadChain *>, RoadChainFreqCmp> heap;
    for (list<RoadChain>::const_iterator b = roadChain.cbegin(); b != roadChain.cend(); ++b) {
        if (heap.size() < K) {
            heap.push(&(*b));
        } else if (heap.top()->freq < b->freq) {
            //delete heap.top();
            heap.pop();
            heap.push(&(*b));
        } //else delete rd;
    }
    if (heap.empty()) {
        cout << "No path satisfies the given demand. \n";
    } else {
        cout << std::fixed << std::setprecision(7);
        while (!heap.empty()) {
            cout << "Freq: " << heap.top()->freq << ' ';
            for (RoadSegment *b : *(heap.top()->roadList)) {
                cout << nameTable[b->roadId] << ' ' << b->sourceLon << ',' << b->sourceLat << ' ' << b->destLon << ',' << b->destLat << ' ';
            }
            cout << '\n';
            heap.pop();
        }
    }

    // 释放资源
    for (RoadChain & del : roadChain) {
        for (RoadSegment * b : (*del.roadList)) {
            delete b;
        }
        delete del.roadList;
    }
    for (int i = 0; i < 19000; ++i) {
        delete[] nameTable[i];
    }
    delete[] nameTable;
}*/
}
