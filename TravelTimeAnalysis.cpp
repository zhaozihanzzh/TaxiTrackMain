// 通行时间分析：给定两个矩形区域 A 和 B，分析在不同的时间段，出租车从 A 到 B 的通行时间最短的路径，
// 以及相应的通行时间
// 找最快的通行时间，而不是平均速度最快的（目前很难找到足够样本）

#include "TravelTimeAnalysis.hpp"
#include <omp.h>

extern char** nameTable;
extern const char *TAXI_MATCH_PATH;
namespace TravelTimeAnalysis {
list<RoadSegment *> **fastestRoads = nullptr;
FastestTime *fastestTimes;

inline bool isInRectangle(float lefttopLon, float lefttopLat, float rightbottomLon, float rightbottomLat, float candidateLon, float candidateLat) noexcept {
    return (candidateLon > lefttopLon && candidateLat < lefttopLat && candidateLon < rightbottomLon && candidateLat > rightbottomLat);
}


int readFileInput(float a1longitude, float a1latitude, float a2longitude, float a2latitude,
                   float b1longitude, float b1latitude, float b2longitude, float b2latitude, int interval) {
    #pragma omp parallel for
    for (int taxiNo = 1; taxiNo <= 10357; ++taxiNo) {
        char fileName[40];
        sprintf(fileName, "%s/taxi%d.txt", TAXI_MATCH_PATH, taxiNo);
        ifstream input(fileName);
        if (!input) {
            //cout << "No file input " << fileName << '\n';
            //return -1;
            continue;
        }
        char buffer[128];
        // 2008-02-02 15:36:08 候选点经度,候选点纬度 起点经度,起点纬度 终点经度,终点纬度 道路id,道路编号及名称
        // 道路 id 取值在 [0, 17067]
        char number[20];
        short status = NOT_STARTED; // 上次的状态：0 - 尚未开始到 A，或已到达 B | 1 - 进入 A | 2 - 从 A 离开了
        float lastSrcLon = 0, lastSrcLat = 0, lastDestLon = 0, lastDestLat = 0;

        short currentStartDay, currentStartHour, currentStartMinute, currentStartSecond;
        list<RoadSegment *> *lastRoad = new list<RoadSegment *>;
        while (input.getline(buffer, 128)) { // G1那一行估计有 126 大小
            short day = buffer[9] - '0';
            short hour = (buffer[11] - '0') * 10 + (buffer[12] - '0');
            short minute = (buffer[14] - '0') * 10 + (buffer[15] - '0');
            short second = (buffer[17] - '0') * 10 + (buffer[18] - '0');
            int i = 20, j = 0;

            // 先读取候选点，判断是否在矩形中
            while (buffer[i] != ',') {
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
            sscanf(number, "%f", &candidateLat);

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

            // 和上次是同一路段
            bool isTheSameRoad = (sourceLon == lastSrcLon && destLon == lastDestLon && sourceLat == lastSrcLat && destLat == lastDestLat)
               || (sourceLon == lastDestLon && destLon == lastSrcLon && sourceLat == lastDestLat && destLat == lastSrcLat);
            lastSrcLon = sourceLon; lastSrcLat = sourceLat; lastDestLon = destLon; lastDestLat = destLat;

            ++i; j = 0;
            while (buffer[i] != ',') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            int roadId;
            sscanf(number, "%d", &roadId);
            #pragma omp critical (tta1)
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

            if (isInRectangle(a1longitude, a1latitude, a2longitude, a2latitude, candidateLon, candidateLat)) {
                currentStartDay = day; currentStartHour = hour; currentStartMinute = minute; currentStartSecond = second;
                if (status == IN_START_RECT && isTheSameRoad) continue; // 直接不动（还没出去）
                if (status == LEAVE_FROM_START_RECT || status == IN_START_RECT) {
                    // 上几段是没用的
                    for (RoadSegment * p : *lastRoad) {
                        delete p;
                    }
                    lastRoad->clear();
                }


                status = IN_START_RECT;
                lastRoad->emplace_back(new RoadSegment(roadId, sourceLon, sourceLat, destLon, destLat));

                // cout << "CurrentStart " << currentStartDay<< ' ' <<currentStartHour<< ' ' <<currentStartMinute<< ' ' <<currentStartSecond<<'\n';

            } else if (isInRectangle(b1longitude, b1latitude, b2longitude, b2latitude, candidateLon, candidateLat)) {
                if (status == IN_START_RECT || status == LEAVE_FROM_START_RECT) {
                    // 到达终点了
                    status = NOT_STARTED;
                    if (!isTheSameRoad)
                        lastRoad->emplace_back(new RoadSegment(roadId, sourceLon, sourceLat, destLon, destLat));
                    // 判断是否是同一组的，即天数是否一致，小时数是否在同一组（前闭后开，所以直接取商）
                    if (day == currentStartDay && (hour / interval == currentStartHour / interval)) {
                        if (second < currentStartSecond) {
                            second += 60;
                            minute -= 1;
                        }
                        second -= currentStartSecond;
                        if (minute < currentStartMinute) {
                            minute += 60;
                            hour -= 1;
                        }
                        minute -= currentStartMinute;
                        if (hour < currentStartHour) {
                            hour += 24;
                            day -= 1;
                        }
                        hour -= currentStartHour;
                        day -= currentStartDay;
                        bool isFastest = false;
                        #pragma omp critical (tta2)
                        if (hour < fastestTimes[currentStartHour / interval].fastestHour || (hour == fastestTimes[currentStartHour / interval].fastestHour && (minute < fastestTimes[currentStartHour / interval].fastestMinute
                        || (minute == fastestTimes[currentStartHour / interval].fastestMinute && second < fastestTimes[currentStartHour / interval].fastestSecond)))) {
                            // cout << "Fastest changed from " << fastestDay << ' ' << fastestHour << ' ' << fastestMinute << ' ' << fastestSecond << " to " << day<< ' ' << hour<< ' ' <<minute << ' ' <<second <<'\n';
                            isFastest = true;
                            fastestTimes[currentStartHour / interval].taxiNo = taxiNo; fastestTimes[currentStartHour / interval].fastestHour = hour; fastestTimes[currentStartHour / interval].fastestMinute = minute; fastestTimes[currentStartHour / interval].fastestSecond = second;
                            if (fastestRoads[currentStartHour / interval] != nullptr)
                                for (RoadSegment * p : *fastestRoads[currentStartHour / interval]) {
                                    delete p;
                                }
                            delete fastestRoads[currentStartHour / interval];
                            fastestRoads[currentStartHour / interval] = lastRoad;
                            lastRoad = new list<RoadSegment *>;

                        }
                        if (isFastest) continue;
                    }
                    // 不符合加入 fastestRoads 标准的就删去
                    for (RoadSegment * p : *lastRoad) {
                        delete p;
                    }
                    lastRoad->clear();
//if     (day == 0 && hour == 0 && minute == 0 && second == 2) {cout << taxiNo << ' ' << currentStartDay << ',' << currentStartHour << ',' << currentStartMinute << ',' << currentStartSecond << '\n';abort();}
                }
            } else if (status == LEAVE_FROM_START_RECT || status == IN_START_RECT) {
                status = LEAVE_FROM_START_RECT;
                if (!isTheSameRoad)
                    lastRoad->emplace_back(new RoadSegment(roadId, sourceLon, sourceLat, destLon, destLat));

            }
            //cout<<candidateLon<<','<<candidateLat<<','<<sourceLon<<','<<sourceLat<<' '<<destLon<<','<<destLat<<endl;

        }
        input.close();

        for (RoadSegment *p : *lastRoad) {
            delete p;
        }
        delete lastRoad;
    }
    return 0;
}
/*int main() {
    const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    cout.write(reinterpret_cast<const char*>(bom), sizeof(bom)); // 这两行是为了在 Windows 下输出 UTF 格式所必需的
    
    nameTable = new char*[19000]; // 不小于路的 id 数，如果更换了地图，需要修改
    memset(nameTable, 0, sizeof(char *) * 19000);
    for (int i = 1; i <= 10357; ++i) {
        // 调用者有必要保证两个区域不重叠
        readFileInput(i, 116.35, 39.91, 116.40, 39.8, 116.45, 39.9, 116.55, 39.8, 1, 0, 0, 0, 9, 23, 59, 59);
    }
    // 
    cout << "Fastest time is " << fastestDay << " d " << fastestHour << " h " << fastestMinute << " m " << fastestSecond << "s.\n";
    cout << std::fixed << std::setprecision(7);
    for (RoadSegment * p : *fastestRoad) {
        cout << nameTable[p->roadId] << ' ' << p->sourceLon << ',' << p->sourceLat << ' ' << p->destLon << ',' << p->destLat << '\n';
    }

    // 释放资源
    for (RoadSegment *p : *fastestRoad) {
        delete p;
    }
    delete fastestRoad;

    for (int i = 0; i < 19000; ++i) {
        delete[] nameTable[i];
    }
    delete[] nameTable;
}*/
}
