// 理论指导：https://blog.csdn.net/qq_43281895/article/details/103145327
// Map-matching for low-sampling-rate GPS trajectories
#include "LoadRoadMap.hpp"
#include "FiveLargest.hpp"
#include "GeographyCalc.hpp"
#include <omp.h>
#include <stack>
using std::stack;
// 先把整个路网 geojson 读进内存里
// 从文件中读取

vector<Road *> roadmap; // 如果在 Qt 中使用，可以放入 Application 中
//list<AdjacencyRoadRelation> *adjacencyRoadList;
list<AdjacencyJunctionRelation> *adjacencyJunctionList;
int roadNum;
int junctionNum;
unordered_map<long long, int> junctionSet;
vector<Coordinate> junctionCoord;
list<GeoHashNode> **hashTable;

int getJunction(float longitude, float latitude) {
    float data[2] = {longitude, latitude};
    long long *p = reinterpret_cast<long long *>(data);
    if (junctionSet.find(*p) == junctionSet.cend()) {
        return -1;
    } 
    return junctionSet.at(*p);
}
void storeJunction(float longitude, float latitude, int id) {
    float data[2] = {longitude, latitude};
    long long *p = reinterpret_cast<long long *>(data);
    junctionSet.insert(std::pair<long long, int>(*p, id));
    junctionCoord.emplace_back(longitude, latitude);
}
void readGeojson() {
    roadNum = 0;
    hashTable = new list<GeoHashNode>*[1024*2048]; // 把 115~117° 分成 1024 份，39~41° 分成 2048 份
    memset(hashTable, 0, sizeof(void*) * 1024 * 2048);

    ifstream geojson("./BeijingRoadMap/BeijingRoadMap.json");
    if (!geojson) {
        // 打不开或找不到文件
        cout << "Error! Can't read road map. " << std::endl;
        abort();
    }
    char buffer[32150]; // 最长的一行 32024 字符
    while (geojson.getline(buffer, 32150)) {
        ++roadNum;
        
        Road *currentRoad = new Road;
        
        int i = 0, j = 0;
        for ( ; buffer[0] != 0; ++i) { // 读出道路编号 RN
            if (buffer[i] == '"') {
                if (buffer[i + 1] == 'R' && buffer[i + 2] == 'N') { // RN":空格
                    if (buffer[i + 6] == '"') {
                        // 保存了编号，要读出编号来
                        i = i + 7;
                        while (buffer[i] != '"') {// 还没到后引号
                            currentRoad->roadName[j++] = buffer[i++];
                        }
                        break; // 当前 i 是后引号
                    } else {
                        i = i + 10;
                        break;
                    } // 编号不以引号开头，只能为 null
                }
            }
        }
        for ( ; buffer[0] != 0; ++i) { // 读出 NAME
            if (buffer[i] == '"') {
                if (buffer[i + 1] == 'N' && buffer[i + 2] == 'A' && buffer[i + 3] == 'M' && buffer[i + 4] == 'E') {
                    // NAME":空格
                    if (buffer[i + 8] == '"') {
                        // 保存了路名，要读出路名来
                        i = i + 9;
                        while (buffer[i] != '"') {// 还没到后引号
                            currentRoad->roadName[j++] = buffer[i++];
                        }
                        break; // 当前 i 是后引号
                    } else {
                        i = i + 12;
                        break; // 路名不以引号开头，只能为 null（指向逗号）
                    }
                }
            }
        }
        currentRoad->roadName[j] = 0;
        /*for ( ; buffer[0] != 0; ++i) { // 读出 ID（暂时不需要）
            if (buffer[i] == '"') {
                if (buffer[i + 1] == 'I' && buffer[i + 2] == 'D') { // ID":空格
                    char id[10];
                    i += 6;
                    int j = 0;
                    while (buffer[i] != ' ') {
                        id[j++] = buffer[i++];
                    }
                    id[j] = 0;
                    sscanf(id, "%d", &(currentRoad->roadId));
                    break;
                }
            }
        }*/
        char number[20];
        for ( ; buffer[0] != 0; ++i) { // 读出 coordinates
            if (buffer[i] == '"') {
                if (buffer[i + 1] == 'c' && buffer[i + 2] == 'o' && buffer[i + 3] == 'o' && buffer[i + 4] == 'r' && buffer[i + 5] == 'd' && buffer[i + 6] == 'i' 
                   && buffer[i + 7] == 'n' && buffer[i + 8] == 'a' && buffer[i + 9] == 't' && buffer[i + 10] == 'e' && buffer[i + 11] == 's') {
                 // coordinates": [ [ 
                    i += 19;
                    bool firstSegment = true;
                    float lastLat, lastLon;
                    while (true) {
                        // i 指向的是经度数字，读出它
                        int j = 0;
                        while (buffer[i] != ',') {
                            number[j++] = buffer[i++];
                        }
                        number[j] = 0;
                        float longitude;
                        sscanf(number, "%f", &longitude);
                        
                        // 下面这一行代码似乎从未触发过，不需要对路网质疑
                        // if (longitude > 120 || longitude < 110) {cout << "line " << roadNum << " Read longitude Error: "<< longitude << std::endl; abort();}
                        //cout << std::fixed << std::setprecision(7) << longitude << ',';
                        i += 2;
                        // i 指向的是纬度数字，读出它
                        j = 0;
                        while (buffer[i] != ' ') {
                            number[j++] = buffer[i++];
                        }
                        number[j] = 0;
                        float latitude;
                        sscanf(number, "%f", &latitude);
                        // if (latitude > 45 || latitude < 35) {cout << "line " << roadNum << " Read latitude Error: "<< latitude << std::endl; abort();}
                        currentRoad->coordinates.emplace_back(longitude, latitude);
                        //cout << std::fixed << std::setprecision(7) << latitude << std::endl;
                        i += 2;

                        // 在这里求直线方程，看看沿途相交的点，加进hash里//int hashIndex = getLongitudeHash(longitude)
                        if (!firstSegment) {
                            // 斜率不存在的情况
                            if (lastLon == longitude) {
                                // cout<<"Note: invalid k!\n";
                                const short south = std::min(getLatitudeHash(lastLat), getLatitudeHash(latitude));
                                const short north = std::max(getLatitudeHash(lastLat), getLatitudeHash(latitude));
                                for (int y = south; y <= north; ++y) {
                                    const int index = (y << 10)/*乘1024，注意必须有括号*/ + getLongitudeHash(lastLon);
                                    if (hashTable[index] == nullptr) {
                                        hashTable[index] = new list<GeoHashNode>;
                                    } 
                                    hashTable[index]->emplace_back(currentRoad, --currentRoad->coordinates.cend());
                                }
                            } else {
                                // 以下运算中的强制类型转换必须有，否则实测误差会很大
                                const double k = ((double)latitude - lastLat) / ((double)longitude - lastLon);
                                const double b = ((double)latitude * lastLon - (double)lastLat * longitude) / ((double)lastLon - longitude);
                                float westLon, eastLon, eastLat;
                                short previousLatHash;
                                if (longitude > lastLon) { // 这次读出的点比上次更靠东，要从上次开始向东
                                    westLon = lastLon;
                                    previousLatHash = getLatitudeHash(lastLat);//上一个点所在的南北网格号
                                    eastLon = longitude;
                                    eastLat = latitude;
                                } else {
                                    westLon = longitude; // 这次读出的点不如上次靠东，从这次开始向东
                                    previousLatHash = getLatitudeHash(latitude);
                                    eastLon = lastLon;
                                    eastLat = lastLat;
                                }
                                // 从西至东，每次把网格线西边的网格中的道路加进表里；起点是最西侧的点的下一个网格（+2.0/1024）
                                // DEBUG
                                // if (getLongitudeHash(eastLon) == getLongitudeHash(westLon)) {cout<<"LEFT and RIGHT in same grid!\n";}
                                for (float x = getLongitudeBlock(getLongitudeHash(westLon)) + 2.0 / 1024; x <= getLongitudeBlock(getLongitudeHash(eastLon)); x += 2.0 / 1024) {
                                    short currentLatHash = getLatitudeHash(k * x + b);
                                    const short start = std::min(previousLatHash, currentLatHash); // 
                                    const short end = std::max(currentLatHash, previousLatHash);
                                    for (int l = start; l <= end; ++l) { // 经过这些网格
                                        const int index = (l << 10) + getLongitudeHash(x - 2.0/1024);
                                        if (hashTable[index] == nullptr) {
                                            hashTable[index] = new list<GeoHashNode>;
                                        }
                                        hashTable[index]->emplace_back(currentRoad, --currentRoad->coordinates.cend());
                                    }
                                    previousLatHash = currentLatHash;
                                }
                                // 来到了最后一格
                                for (int l = std::min(previousLatHash, getLatitudeHash(eastLat)); l <= std::max(previousLatHash, getLatitudeHash(eastLat)); ++l) {
                                    const int index = (l << 10) + getLongitudeHash(eastLon);
                                    if (hashTable[index] == nullptr) {
                                        hashTable[index] = new list<GeoHashNode>;
                                    }
                                    hashTable[index]->emplace_back(currentRoad, --currentRoad->coordinates.cend());
                                }
                            }
                            
                        } else {
                            firstSegment = false;
                        }
                        
                        lastLon = longitude;
                        lastLat = latitude;
                        // 判断是下一组还是结尾
                        if (buffer[i] == ',') {
                            i += 4;
                        } else {
                            break; // 结尾了
                        }
                    }
                    
                    break;
                }
            }
        }
        currentRoad->roadId = roadNum - 1; // 我们的文件是按照 roadId 升序输出的；但是一定要减去 1（从 0 开始）
        roadmap.push_back(currentRoad);
    }
    cout << "Total line: " << roadNum << std::endl;
    // getchar();
    geojson.close();
    // 生成邻接表
}
void generateAdjacencyList() {
    //adjacencyRoadList = new list<AdjacencyRoadRelation>[roadNum];
    ifstream junctionjson("./BeijingRoadMap/Junction.json");
    if (!junctionjson) {
        cout << "Error! Can't open Junction.json. " << std::endl;
        abort(); // TODO: 用不着 abort，否则整个 GUI 就直接没了，最好弹出个对话框之类的
    }
    char buffer[160]; // 实际最大的行应该是 144 字符
    junctionNum = 0;
    while (junctionjson.getline(buffer, 160)) {
        ++junctionNum;
        int i = 43; // ID 号码的偏移量
        char readIn[15];
        int j = 0;
        while (buffer[i] != ',') {
            readIn[j++] = buffer[i++];
        }
        readIn[j] = 0;
        int id1;
        sscanf(readIn, "%d", &id1); // 这里完成了读取 id1

        i += 10;
        j = 0;
        while (buffer[i] != ' ') {
            readIn[j++] = buffer[i++];
        }
        readIn[j] = 0;
        int id2;
        sscanf(readIn, "%d", &id2);

        i += 52;
        j = 0;
        while (buffer[i] != ',') {
            readIn[j++] = buffer[i++];
        }
        readIn[j] = 0;
        float longitude;
        sscanf(readIn, "%f", &longitude);

        i += 2;
        j = 0;
        while (buffer[i] != ' ') {
            readIn[j++] = buffer[i++];
        }
        readIn[j] = 0;
        float latitude;
        sscanf(readIn, "%f", &latitude);
        // cout << id1 << ' ' << id2 << ' ' << std::fixed << std::setprecision(7) << longitude << ' ' << latitude << std::endl;

        //adjacencyRoadList[id1 - 1].emplace_back(id2 - 1, junctionNum - 1, longitude, latitude);
        //adjacencyRoadList[id2 - 1].emplace_back(id1 - 1, junctionNum - 1, longitude, latitude); // 注意，这里已经减了 1，这样下标就和存进去的 ID 相等了

        storeJunction(longitude, latitude, junctionNum - 1);
    }
    cout << "Road junctions generated. " << std::endl;
    // getchar();
    // 现在生成对于点的邻接表
    adjacencyJunctionList = new list<AdjacencyJunctionRelation>[junctionNum];
    for (vector<Road *>::const_iterator i = roadmap.cbegin(); i != roadmap.cend(); ++i) {
        int lastJunctionId = -1;
        float lastLon, lastLat;
        double lastDistance = 0;
        // if ((*i)->coordinates.empty()) {cout << "A!";}
        for (list<Coordinate>::const_iterator coordinate = (*i)->coordinates.cbegin(); coordinate != (*i)->coordinates.cend(); ++coordinate) {
            float longitude = coordinate->longitude;
            float latitude = coordinate->latitude;
            int junctionId = getJunction(longitude, latitude);
            if (junctionId == -1) {
                if (lastJunctionId == -1) continue;
                lastDistance += haversine(longitude, latitude, lastLon, lastLat);
            } else {
                if (lastJunctionId != -1) {
                    if (lastJunctionId != junctionId) {
                        lastDistance += haversine(longitude, latitude, lastLon, lastLat);
                        adjacencyJunctionList[lastJunctionId].emplace_back((*i)->roadId, junctionId, lastDistance);
                        adjacencyJunctionList[junctionId].emplace_back((*i)->roadId, lastJunctionId, lastDistance);
                        lastDistance = 0;
                    }
                }
                lastJunctionId = junctionId;
            }
            lastLon = longitude;
            lastLat = latitude;
        }
    }
    cout << "Adjacency list for junctions generated: junction num is " << junctionNum << std::endl;
    //int num = 0;
    /*for (int j = 0; j < junctionNum; ++j)
    for (auto i : adjacencyJunctionList[j]) {
        cout << j << ' ' << i.junctionId << ' ' << i.roadID << ' ' << i.distance << std::endl;
        //++num;
    }*/
    //getchar();
}
struct AStarNode {
    int junctionId;
    double distanceFromStart;
    double priority;
    AStarNode(int _junctionId, double _distanceFromStart, double _priority):
        junctionId(_junctionId), distanceFromStart(_distanceFromStart), priority(_priority) {}
    bool operator<(const AStarNode & arg) const {
        return priority > arg.priority; // 默认是最大堆，要改最小
    }
};
// 返回返回整个 dijkstra 轨迹、两结点之间的距离（km），输入的必须是结点而不是普通的点
DijkReturn *dijkstra(list<Coordinate>::const_iterator sourcePoint/*lon*/, const list<Coordinate>::const_iterator & sourceBegin, 
        const list<Coordinate>::const_iterator & sourceEnd, short sourceRoadId, short sourceDirection, list<Coordinate>::const_iterator destPoint,
        const list<Coordinate>::const_iterator & destBegin, const list<Coordinate>::const_iterator & destEnd, short destRoadId, short destDirection) {
    // 先判断结点是否是交叉点，如果不是，找出相连的 2 个交叉点计算
    // 用 source_ID 访问邻接表，检查交点坐标
    //int sourceAdjacentId = -1;
    // cout << "dijkstra: " << sourcePoint->longitude << ' ' << sourcePoint->latitude << ' ' << sourceBegin->longitude << ' ' << destPoint->longitude << ' ' << destBegin->longitude << std::endl;
    // float source_lon = *(sourcePoint++);
    if (getJunction(sourcePoint->longitude, sourcePoint->latitude) == -1) {
        // cout <<"F ";
        // 起点的不是交点，是拐点
        /*list<float>::const_iterator sourcePoint = roadmap[source_ID]->coordinates.cbegin();
        while (true) {
            if (sourcePoint == roadmap[source_ID]->coordinates.cend()) {
                cout << "Error: cant find source " << std::fixed << std::setprecision(7) << source_lon << ',' << source_lat << " in road " << source_ID << std::endl;
                abort();
            }
            float sourcePointLon = *(sourcePoint++);
            if (sourcePointLon == source_lon && *(sourcePoint) == source_lat) {
                break;
            }
            ++sourcePoint;
        }*/
        // sourcePoint 指向 source_lat
        // cout << "Find sourcePoint in road. " << std::endl;
        list<Coordinate>::const_iterator nextPoint = sourcePoint;
        list<Coordinate>::const_iterator prevPoint = sourcePoint;
        list<Coordinate>::const_iterator tmpLast = nextPoint;
        ++nextPoint; // 指向下一个//的 longitude
        double nextDist = 0;
        DijkReturn *nextTrack = nullptr;
        if (sourceDirection >= SEARCH_BOTH) {
            while (nextPoint != sourceEnd && getJunction(nextPoint->longitude, nextPoint->latitude) == -1) {

                nextDist += haversine(tmpLast, nextPoint);
                tmpLast = nextPoint;
                //if (nextPoint==roadmap[source_ID]->coordinates.cend()) cout << "265"; // DEBUG02280737
                //if (++nextPoint==roadmap[source_ID]->coordinates.cend()) cout << "266"; // DEBUG02280737
                ++nextPoint;
            }
            // nextPoint 指向下一个
            if (nextPoint != sourceEnd) { // 下一个结点，将用它参与 dijkstra
                //cout << "Ex1 ";
                // const float nextLat = *(nextPoint--);
                // nextPoint 指向 longitude
                nextTrack = dijkstra(nextPoint, sourceBegin, sourceEnd, sourceRoadId, SEARCH_NEXT, destPoint, destBegin, destEnd, destRoadId, destDirection);
                nextDist += nextTrack->distance
                         + haversine(nextPoint, tmpLast);
            } else nextDist = VERY_FAR;
        } else nextDist = VERY_FAR;
        
        //--prevPoint; // 指向这次的 longitude
        bool foundPrevPoint = false;
        double prevDist = 0;
        DijkReturn *prevTrack = nullptr;
        if (sourceDirection <= SEARCH_BOTH) {
            if (prevPoint != sourceBegin) {
                tmpLast = prevPoint;
                //--prevPoint;
                do {
                    //float lat = *(--prevPoint);
                    // if (prevPoint == roadmap[source_ID]->coordinates.cbegin() || getJunction(*(prevPoint--), lat) != -1) {
                    //     break;
                    // }
                    --prevPoint;
                    prevDist += haversine(tmpLast, prevPoint);
                    tmpLast = prevPoint;
                    if (getJunction(prevPoint->longitude, prevPoint->latitude) != -1) {
                        foundPrevPoint = true;
                        break;
                    }
                    //if (prevPoint == roadmap[source_ID]->coordinates.cbegin()) {
                        //cout << "Error: Reached head limit." << std::endl;
                        //abort();
                        //break;
                    //}
                } while (prevPoint != sourceBegin);
                // 结束时，prevPoint 指向 longitude
            } // TODO:说人话

            if (foundPrevPoint) {
                //++prevPoint;
                //float prevLat = *(prevPoint--);
                //cout << "Ex2 ";
                prevTrack = dijkstra(prevPoint, sourceBegin, sourceEnd, sourceRoadId, SEARCH_PREV, destPoint, destBegin, destEnd, destRoadId, destDirection);
                prevDist += prevTrack->distance;
                         //+ haversine(prevPoint->longitude, prevPoint->latitude, sourcePoint->longitude, sourcePoint->latitude);
            } else prevDist = VERY_FAR;//cout<<"Ret ";
        } else prevDist = VERY_FAR;
        if (nextDist < prevDist) {
            delete prevTrack;
            if (!nextTrack) nextTrack = new DijkReturn;
            nextTrack->distance = nextDist;
            nextTrack->roadCoordinate.emplace_front(*nextPoint); // 先插终点，后在新的开头插起点
            nextTrack->roadCoordinate.emplace_front(*sourcePoint);
            nextTrack->roadId.emplace_front(sourceRoadId);
            return nextTrack;
        } else {
            delete nextTrack;
            if (!prevTrack) prevTrack = new DijkReturn;
            prevTrack->distance = prevDist;
            prevTrack->roadCoordinate.emplace_front(*prevPoint);
            prevTrack->roadCoordinate.emplace_front(*sourcePoint);
            prevTrack->roadId.emplace_front(sourceRoadId);
            return prevTrack;
        }
        //return std::min(nextDist, prevDist);
    }
    //float dest_lon = *(destPoint++);
    if (getJunction(destPoint->longitude, destPoint->latitude) == -1) {
        //--sourcePoint; // 回到本来的位置了
        // 终点不是交点，是拐点
        /*list<float>::const_iterator destPoint = roadmap[dest_ID]->coordinates.cbegin();
        while (true) {
            float destPointLon = *(destPoint++);
            if (destPointLon == dest_lon && *(destPoint) == dest_lat) {
                break;
            }
            ++destPoint;
            if (destPoint == roadmap[dest_ID]->coordinates.cend()) {
                cout << "Error: cant find destPoint !" << std::endl;
                abort();
            }
        }*/
        // destPoint 指向 dest_lat
        list<Coordinate>::const_iterator nextPoint = destPoint;
        list<Coordinate>::const_iterator prevPoint = destPoint;
        list<Coordinate>::const_iterator tmpLast = nextPoint;
        ++nextPoint;
        double nextDist = 0;
        DijkReturn *nextTrack = nullptr;
        if (destDirection >= SEARCH_NEXT) {
            while (nextPoint != destEnd && getJunction(nextPoint->longitude, nextPoint->latitude) == -1) {
                //float lon = *(nextPoint++);
                nextDist += haversine(nextPoint, tmpLast);
                tmpLast = nextPoint;
                ++nextPoint;
            }
            if (nextPoint != destEnd) {
                //float nextLat = *(nextPoint--);

                //float nextLon = *(--nextPoint); // 下一个结点，将用它参与 dijkstra
                //cout << "Ex3 ";
                // nextPoint 指向 longitude
                nextTrack = dijkstra(sourcePoint, sourceBegin, sourceEnd, sourceRoadId, sourceDirection, nextPoint, destBegin, destEnd, destRoadId, SEARCH_NEXT);
                nextDist += nextTrack->distance
                         + haversine(nextPoint, tmpLast);
            } else nextDist = VERY_FAR;
        } else nextDist = VERY_FAR;
        // --prevPoint; // dest_longitude
        tmpLast = prevPoint;
        bool foundPrevPoint = false;
        double prevDist = 0;
        DijkReturn *prevTrack = nullptr;
        if (destDirection <= SEARCH_BOTH) {
            if (prevPoint != destBegin) {

                do {
                    //float lat = *(--prevPoint);
                    --prevPoint;
                    prevDist += haversine(tmpLast, prevPoint);
                    tmpLast = prevPoint;
                    if (getJunction(prevPoint->longitude, prevPoint->latitude) != -1) {
                        foundPrevPoint = true;
                        break;
                    }
                } while (prevPoint != destBegin);
            }
            // prevPoint 指向 longitude
            if (foundPrevPoint) {
                //++prevPoint;
                //float prevLat = *(prevPoint--);
                //cout << "Ex4 ";
                prevTrack = dijkstra(sourcePoint, sourceBegin, sourceEnd, sourceRoadId, sourceDirection, prevPoint, destBegin, destEnd, destRoadId, SEARCH_PREV);
                prevDist += prevTrack->distance;
                        // + haversine(prevPoint->longitude, prevPoint->latitude, destPoint->longitude, destPoint->latitude);
            } else {
                prevDist = VERY_FAR;
            }
        } else prevDist = VERY_FAR;
        //cout << "Ret ";
        if (nextDist < prevDist) {
            delete prevTrack;
            if (!nextTrack) nextTrack = new DijkReturn;
            nextTrack->distance = nextDist;
            nextTrack->roadCoordinate.emplace_back(*nextPoint); // 先插终点，后在新的开头插起点
            nextTrack->roadCoordinate.emplace_back(*destPoint);
            nextTrack->roadId.emplace_back(destRoadId);
            return nextTrack;
        } else {
            delete nextTrack;
            if (!prevTrack) prevTrack = new DijkReturn;
            prevTrack->distance = prevDist;
            prevTrack->roadCoordinate.emplace_back(*prevPoint);
            prevTrack->roadCoordinate.emplace_back(*destPoint);
            prevTrack->roadId.emplace_back(destRoadId);
            return prevTrack;
        }
        //return std::min(nextDist, prevDist);
    } else {
        /*priority_queue<AStarNode> openSet; // <junctionId, distanceFromStart, priority> 小顶堆
        //unordered_map<int, double> closeSet; // <junctionId, priority>
        bool *isVisited = new bool[junctionNum];
        memset(isVisited, false, sizeof(bool) * junctionNum);
        const int destJunctionId = getJunction(destPoint->longitude, destPoint->latitude);
        openSet.emplace(getJunction(sourcePoint->longitude, sourcePoint->latitude), 0, 0);
        isVisited[getJunction(sourcePoint->longitude, sourcePoint->latitude)] = true;
        while (!openSet.empty()) {
            if (openSet.top().junctionId == destJunctionId) {
                delete[] isVisited;
                return openSet.top().distanceFromStart;
            }
            //closeSet.emplace(openSet.top().first, openSet.top().second);
            const int nId = openSet.top().junctionId;
            //isVisited[nId] = true;
            const double lastDistanceFromStart = openSet.top().distanceFromStart;
            openSet.pop();
            if (!isVisited[nId]) {
                isVisited[nId] = true;
            for (list<AdjacencyJunctionRelation>::const_iterator i = adjacencyJunctionList[nId].cbegin(); 
            i != adjacencyJunctionList[nId].cend(); ++i) {
                if (!isVisited[i->junctionId]) {
                    openSet.emplace(i->junctionId, lastDistanceFromStart + i->distance, lastDistanceFromStart + i->distance +
                        haversine(junctionCoord[i->junctionId].longitude, junctionCoord[i->junctionId].latitude,
                            junctionCoord[destJunctionId].longitude, junctionCoord[destJunctionId].latitude));
                    //isVisited[i->junctionId] = true;
                }
                //roads.emplace(sourceJunctionId, i->junctionId, i->distance);
            }
            }
        }// TODO:AStarNode独立出来
        return VERY_FAR;*/
        bool *isVisited = new bool[junctionNum];
        memset(isVisited, false, sizeof(bool) * junctionNum);
        double *distanceFromStart = new double[junctionNum];
        std::pair<int, short> *father = new std::pair<int, short>[junctionNum]; // <起点,道路>
        memset(father, -1, sizeof(std::pair<int, short>) * junctionNum);
        const int sourceJunctionId = getJunction(sourcePoint->longitude, sourcePoint->latitude);
        if (sourceJunctionId == -1) {
            cout << "Error: sourceJunctionId = -1 !" << std::endl;
            abort();
        }
        isVisited[sourceJunctionId] = true;
        distanceFromStart[sourceJunctionId] = 0;
        father[sourceJunctionId].first = -1;
        //double *distanceFromSrc = new double[junctionNum];
        //memset(distanceFromSrc, 0, sizeof(double) * junctionNum);

        priority_queue<RoadCmp> roads;
        for (list<AdjacencyJunctionRelation>::const_iterator i = adjacencyJunctionList[sourceJunctionId].cbegin(); 
            i != adjacencyJunctionList[sourceJunctionId].cend(); ++i) {
            
            isVisited[i->junctionId] = true;
            distanceFromStart[i->junctionId] = i->distance;
            roads.emplace(sourceJunctionId, i->junctionId, i->distance);
            father[i->junctionId].first = sourceJunctionId;
            if (i->junctionId == sourceJunctionId) {
                cout<<"Fatal error: Source=" << sourceJunctionId <<", junction="<<i->junctionId<<'\n';
                cout << "Called from: source=" << sourcePoint->longitude <<',' << sourcePoint->latitude << ", dest=" << destPoint->longitude << ',' << destPoint->latitude << '\n';
                abort();
            }
            father[i->junctionId].second = i->roadID;
        }
        while (true) {
            //int nearest;
            if (roads.empty()) {
                //cout << "Warning: roads are empty!" << std::endl; 
                // 不可达
                //abort();
                delete[] isVisited;
                delete[] distanceFromStart;
                delete[] father;
                DijkReturn *track = new DijkReturn;
                track->distance = VERY_FAR;
                return track;
            }
            RoadCmp top = roads.top();
            roads.pop();
            if (top.distanceFromStart <= distanceFromStart[top.junctionId2]) {
                //isVisited[top.junctionId2] = true;
                
                if (top.junctionId2 == getJunction(destPoint->longitude, destPoint->latitude)) {
                    // 找到了
                    
                    DijkReturn *track = new DijkReturn;
                    int fatherId = top.junctionId2;
                    while (father[fatherId].first != -1) {
                        if (fatherId > junctionCoord.size()) {
                            cout << "FatherId=" << fatherId << '\n';
                            abort();
                        }
                        track->roadId.emplace_front(father[fatherId].second);
                        track->roadCoordinate.emplace_front(junctionCoord.at(fatherId));
                        track->roadCoordinate.emplace_front(junctionCoord.at(father[fatherId].first));
                        fatherId = father[fatherId].first;
                    }
                    track->distance = top.distanceFromStart;
                    delete[] isVisited;//cout<<"Ret "<<std::endl;
                    delete[] distanceFromStart;
                    delete[] father;
                    return track;
                }
                //roads.emplace()
                for (list<AdjacencyJunctionRelation>::const_iterator i = adjacencyJunctionList[top.junctionId2].cbegin(); 
                    i != adjacencyJunctionList[top.junctionId2].cend(); ++i) {
                        //cout<<"Enterintoloop\n";
                    // 这条路（i 指向的）通往 i->junctionId，来自 top.junctionId2
                    // top 通往 top.junctionId2
                    // 注意避免构造出环来（浮点数运算误差？），否则路径在上溯到祖先时会死循环
                    if (!isVisited[i->junctionId] || (i->junctionId != father[top.junctionId2].first && distanceFromStart[i->junctionId] > i->distance + top.distanceFromStart/* + haversine(junctionCoord[i->junctionId].longitude, junctionCoord[i->junctionId].latitude, destPoint->longitude, destPoint->latitude)*/)) {// 这里不用管是否是最小距离，反之最小堆会先把最小的送入堆顶
                        distanceFromStart[i->junctionId] = top.distanceFromStart + i->distance;/* + haversine(junctionCoord[i->junctionId].longitude, junctionCoord[i->junctionId].latitude, destPoint->longitude, destPoint->latitude)*/;
                        roads.emplace(top.junctionId2, i->junctionId, i->distance + top.distanceFromStart);
                        //cout<<"top.junctionId2="<<top.junctionId2<<std::endl;
                        father[i->junctionId].second = i->roadID;
                        father[i->junctionId].first = top.junctionId2;
                        isVisited[i->junctionId] = true;
                    }
                }
            }
        
        }
        delete[] distanceFromStart;
        delete[] isVisited;
        delete[] father;
    }
}
void calculateTaxiPath(int taxiNo) {
    int offset = 0, divide = taxiNo;
    while (divide /= 10) {
        ++offset;
    }
    
    char fileName[40];
    sprintf(fileName, "./taxi_log_2008_by_id/%d.txt", taxiNo);
    ifstream taxiLog(fileName);
    //list<list<float> *> candidatePoint;
    if (!taxiLog) {
        cout << "Error! Can't read taxi log. " << std::endl;
        abort();
    }
    char buffer[50];
    int last_date = -1, last_hour = -1, last_minute = -1, last_second = -1;
    float last_lat = 0, last_lon = 0;
    FiveLargest<Candidate> *lastCandidates = nullptr; // 记录上次的候选点，为 nullptr 说明是第一次

    bool isFirstItem = true;
    while (taxiLog.getline(buffer, 50)) {
        int date = (buffer[10 + offset] - '0') * 10 + buffer[11 + offset] - '0';
        int hour = (buffer[13 + offset] - '0') * 10 + buffer[14 + offset] - '0';
        int minute = (buffer[16 + offset] - '0') * 10 + buffer[17 + offset] - '0';
        int second = (buffer[19 + offset] - '0') * 10 + buffer[20 + offset] - '0';
        // 为了筛除重复的点，需要记住上次的时间，如果这次和上次的一样，就直接忽略
        // 坐标一样时也忽略掉；明显不在北京的直接剔除
        if (date == last_date && hour == last_hour && minute == last_minute && second == last_second) {
            continue;
        }

        // 新建一个链表
        int i = 22 + offset;
        char number[20];
        int j = 0;
        while (buffer[i] != ',') {
            number[j++] = buffer[i++];
        }
        number[j] = 0;
        float longitude;
        sscanf(number, "%f", &longitude);
        ++i;

        j = 0;
        while (buffer[i] != 0) {
            number[j++] = buffer[i++];
        }
        number[j] = 0;
        float latitude;
        sscanf(number, "%f", &latitude);
        // cout << longitude << ',' << latitude << std::endl;
        if (latitude < 39.4 || latitude > 41 || longitude < 115.4 || longitude > 117) {
            continue;
        }
        if (latitude == last_lat && longitude == last_lon) {
            last_date = date; last_hour = hour; last_minute = minute; last_second = second;
            continue; // 如果坐标重复了，还是应该更新时间的
        }
        // 判断一下这次读出的点和上次读出的点之间的直线距离，如果直线距离相差太大（超过了这段时间的出租车车速）直接认为是错误的点
        if (!isFirstItem && haversine(last_lon, last_lat, longitude, latitude) / double( ((date * 24 + hour) * 60 + minute) * 60 + second - (((last_date * 24 + last_hour) * 60 + last_minute) * 60 + last_second) ) >= (2.5/60)) { // 每分钟超过 2.5km
            // cout << taxiNo <<", ";
            //cout << taxiNo << ',' << lineNo << ", move=" << move << ", deltasec=" << deltaSecond<< '\n';
            continue;
        }
        last_lat = latitude; last_lon = longitude;
        last_date = date; last_hour = hour; last_minute = minute; last_second = second;
        isFirstItem = false;
        FiveLargest<Candidate> *candidates = new FiveLargest<Candidate>;
        
        // 使用 GeoHash 一劳永逸地解决遍历所有线段的问题
                
        const short latitudeBlockId = getLatitudeHash(latitude), longitudeBlockId = getLongitudeHash(longitude);
        bool notSouthEdge = latitudeBlockId > 0, notNorthEdge = latitudeBlockId < 2047, notWestEdge = longitudeBlockId > 0, notEastEdge = longitudeBlockId < 1023;
        
        list<list<GeoHashNode> *> roadNearby;
        // 取邻接时要看是否有邻接（eg:在41°边缘）
        if (hashTable[latitudeBlockId * 1024 + longitudeBlockId] != nullptr) {
            roadNearby.push_back(hashTable[latitudeBlockId * 1024 + longitudeBlockId]);
        }
        if (notSouthEdge) { // 不是最下面一行
            if (hashTable[(latitudeBlockId - 1) * 1024 + longitudeBlockId] != nullptr)
                roadNearby.push_back(hashTable[(latitudeBlockId - 1) * 1024 + longitudeBlockId]);
            if (notWestEdge && hashTable[(latitudeBlockId - 1) * 1024 + longitudeBlockId - 1] != nullptr) {
                roadNearby.push_back(hashTable[(latitudeBlockId - 1) * 1024 + longitudeBlockId - 1]);
            }
            if (notEastEdge && hashTable[(latitudeBlockId - 1) * 1024 + longitudeBlockId + 1] != nullptr) {
                roadNearby.push_back(hashTable[(latitudeBlockId - 1) * 1024 + longitudeBlockId + 1]);
            }
        }
        if (notNorthEdge) {
            if (hashTable[(latitudeBlockId + 1) * 1024 + longitudeBlockId] != nullptr)
                roadNearby.push_back(hashTable[(latitudeBlockId + 1) * 1024 + longitudeBlockId]);
            if (notWestEdge && hashTable[(latitudeBlockId + 1) * 1024 + longitudeBlockId - 1] != nullptr) {
                roadNearby.push_back(hashTable[(latitudeBlockId + 1) * 1024 + longitudeBlockId - 1]);
            }
            if (notEastEdge && hashTable[(latitudeBlockId + 1) * 1024 + longitudeBlockId + 1] != nullptr) {
                roadNearby.push_back(hashTable[(latitudeBlockId + 1) * 1024 + longitudeBlockId + 1]);
            }
        }
        if (notWestEdge && hashTable[latitudeBlockId * 1024 + longitudeBlockId - 1] != nullptr) {
            roadNearby.push_back(hashTable[latitudeBlockId * 1024 + longitudeBlockId - 1]);
        }
        if (notEastEdge && hashTable[latitudeBlockId * 1024 + longitudeBlockId + 1] != nullptr) {
            roadNearby.push_back(hashTable[latitudeBlockId * 1024 + longitudeBlockId + 1]);
        }
        
        // 计算候选点：首先判断两点构成的线段到路径采集点的垂直距离，如果距离小于阈值且垂足在线段上，取垂足为候选点 https://blog.csdn.net/qq_45735851/article/details/114448767
        
        for (list<list<GeoHashNode>*>::const_iterator roadGrid = roadNearby.cbegin(); roadGrid != roadNearby.cend(); ++roadGrid) {
        //for (vector<Road *>::const_iterator road = roadmap.cbegin(); road != roadmap.cend(); ++road) {
            for (list<GeoHashNode>::const_iterator roadIterator = (*roadGrid)->cbegin(); roadIterator != (*roadGrid)->cend(); ++roadIterator) {
            //for (list<Coordinate>::const_iterator coordinate = (*road)->coordinates.cbegin(); coordinate != (*road)->coordinates.cend(); ) {
                list<Coordinate>::const_iterator a = roadIterator->coordinate;
                --a;
                const float A_lon = a->longitude;
                const float A_lat = a->latitude;
                //if (++coordinate == (*road)->coordinates.cend()) { break; }
                //if (coordinate == (*road)->coordinates.cend()) { cout << "Exceed limit!" <<std::endl; abort(); }
                const float B_lon = roadIterator->coordinate->longitude; 
                const float B_lat = roadIterator->coordinate->latitude; //if (coordinate == (*road)->coordinates.cend()) { cout << "Exceed limit!" <<std::endl; abort(); }
                // --coordinate; // 回退到上一个（B_lon）
                if (A_lon == B_lon && A_lat == B_lat) continue;
                // cout << "A: " << A_lon << ',' << A_lat << " B: " << B_lon << ',' << B_lat << std::endl;
                // PA 叉乘 PB 除以 |AB|
                const float THRESHOLD = 0.1; // 0.1 km = 100 米为我们的阈值
                //if (getEuclideanDistance(A_lon, A_lat, B_lon, B_lat) == 0) {
                    //cout <<"Debug: A-B divided by zero.";
                    //if (A_lon == B_lon && A_lat == B_lat) cout << "In " <<(*road)->roadId << "elapsed " << A_lon << ',' << A_lat << std::endl;abort();
                //}
                if (fabs((A_lon - longitude) * (B_lat - latitude) - (A_lat - latitude) * (B_lon - longitude)) * cos40 / getEuclideanDistance(A_lon, A_lat, B_lon, B_lat) <= 0.001) { // 到所在直线的垂直距离在阈值内
                // cout << "Near.";
                    const float deltaLon = (B_lon - A_lon) * cos40, deltaLat = B_lat - A_lat; // https://www.cnblogs.com/gisarmory/p/15248998.html
                    if ((longitude - A_lon) * cos40 * deltaLon + (latitude - A_lat) * deltaLat <= 0) {// AP·AB<=0
                        // 求 AP 距离，看看它是否能落在阈值内；
                        const double apDistance = haversine(A_lon, A_lat, longitude, latitude);
                        if (apDistance <= THRESHOLD) {
                            // 选端点 A 为候选点
                            // 正态分布 μ=0，δ=20m
                            double probability = calcNormalDistri(apDistance, 0, 0.02);
                            
                            if (lastCandidates != nullptr) {
                                // 计算概率，选出概率最大的 (viterbi 维特比算法)，并算入轨迹之中
                                double maxProbability = 0;
                                FiveLargest<Candidate>::const_iterator maxCandidate;
                                DijkReturn *maxDijk = nullptr;
                                for (FiveLargest<Candidate>::const_iterator curr = lastCandidates->cbegin(); curr != lastCandidates->cend(); ++curr) {
                                    
                                    //cout << "A";
                                    DijkReturn *aToLastBegin = dijkstra(curr->segmentBegin, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_PREV,
                                                    a, /*(*road)*/roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_BOTH);
                                    aToLastBegin->distance += haversine(curr->longitude, curr->latitude, curr->segmentBegin->longitude, curr->segmentBegin->latitude);
                                    //cout << "B";
                                    DijkReturn *aToLastEnd = dijkstra(curr->segmentEnd, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_NEXT,
                                            a, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_BOTH);
                                    aToLastEnd->distance += haversine(curr->longitude, curr->latitude, curr->segmentEnd->longitude, curr->segmentEnd->latitude);
                                    //cout <<"C";
                                    double currentProbability;
                                    // 发生重叠（不会发生的）
                                    if (std::min(aToLastBegin->distance, aToLastEnd->distance) == 0) {
                                        cout<<"Error: overlap not allowed.\n";
                                        abort();
                                        if (haversine(a->longitude, a->latitude, curr->longitude, curr->latitude) == 0) {
                                            currentProbability = curr->probability;
                                        } else {
                                            cout << "Debug: divided by zero AP!\n";
                                            cout << "at: 2008-02-0" << date << " " << hour << ":" << minute << ":" << second <<'\n';
                                        }
                                        //const double currentProbability = curr->probability * (haversine(a->longitude, a->latitude, curr->longitude, curr->latitude) / std::min(aToLastBegin, aToLastEnd));
                                    }
                                    else {
                                        currentProbability = curr->probability * (haversine(a->longitude, a->latitude, curr->longitude, curr->latitude) / std::min(aToLastBegin->distance, aToLastEnd->distance));
                                    }
                                    //cout << currentProbability << '\t';
                                    if (currentProbability > maxProbability) {
                                        delete maxDijk;
                                        if (aToLastBegin->distance < aToLastEnd->distance) {
                                            maxDijk = aToLastBegin;
                                            delete aToLastEnd;
                                        } else {
                                            maxDijk = aToLastEnd;
                                            delete aToLastBegin;
                                        }
                                        maxProbability = currentProbability;
                                        maxCandidate = curr;
                                    } else {
                                        delete aToLastBegin;
                                        delete aToLastEnd;
                                    }
                                }
                                if (maxProbability == 0) {
                                    delete maxDijk;
                                    continue;
                                }
                                Track *maxTrack = new Track(maxCandidate->track);
                                //maxTrack->id.push_back(roadIterator->road->roadId);
                                maxTrack->id.swap(maxDijk->roadId);
                                // 为了对时间展开分析，还要保存当前的时间
                                // TODO：直接去了链表，已经没有用了
                                maxTrack->date = date;
                                maxTrack->hour = hour;
                                maxTrack->minute = minute;
                                maxTrack->second = second;
                                maxTrack->candidate = *a;
                                maxTrack->roadCoordinate.swap(maxDijk->roadCoordinate);
                                //maxTrack->roadCoordinate.emplace_back(*a);
                                //maxTrack->roadCoordinate.emplace_back(*roadIterator->coordinate);
                                
                                candidates->emplace_back(probability * maxProbability, roadIterator->road->roadId, a->longitude, a->latitude, a, roadIterator->coordinate, maxTrack);
                                delete maxDijk;
                            } else {
                                Track *maxTrack = new Track();
                                maxTrack->id.push_back(roadIterator->road->roadId);
                                maxTrack->date = date;
                                maxTrack->hour = hour;
                                maxTrack->minute = minute;
                                maxTrack->second = second;
                                maxTrack->candidate = *a;
                                maxTrack->roadCoordinate.emplace_back(*a);
                                
                                maxTrack->roadCoordinate.emplace_back(*roadIterator->coordinate);
                                
                                
                                candidates->emplace_back(probability, roadIterator->road->roadId, a->longitude, a->latitude, a, roadIterator->coordinate, maxTrack);
                            }
                        }
                    } else if ((B_lon - longitude) * cos40 * deltaLon + (B_lat - latitude) * deltaLat <= 0) { // PB·AB<=0
                        // 求 BP 距离，判断是否在阈值内
                        const double bpDistance = haversine(B_lon, B_lat, longitude, latitude);
                        if (bpDistance <= THRESHOLD) {
                            const double probability = calcNormalDistri(bpDistance, 0, 0.02); // 标准差 20 米
                            
                            if (lastCandidates != nullptr) {
                                // 计算概率，选出概率最大的 (viterbi 维特比算法)，并算入轨迹之中
                                double maxProbability = 0;
                                FiveLargest<Candidate>::const_iterator maxCandidate;
                                DijkReturn *maxDijk = nullptr;
                                for (FiveLargest<Candidate>::const_iterator curr = lastCandidates->cbegin(); curr != lastCandidates->cend(); ++curr) {
                                    //cout << "D";
                                    DijkReturn *bToLastBegin = dijkstra(curr->segmentBegin, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_PREV,
                                             roadIterator->coordinate, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_BOTH);
                                    bToLastBegin->distance += haversine(curr->longitude, curr->latitude, curr->segmentBegin->longitude, curr->segmentBegin->latitude);
                                    //cout << "E";
                                    DijkReturn *bToLastEnd = dijkstra(curr->segmentEnd, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_NEXT,
                                             roadIterator->coordinate, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_BOTH);
                                    bToLastEnd->distance += haversine(curr->longitude, curr->latitude, curr->segmentEnd->longitude, curr->segmentEnd->latitude);
                                    //cout << "F";
                                    double currentProbability;
                                    // 发生重叠，为了避免除以 0 选择乘以 1
                                    // TODO:继续简化表达
                                    if (std::min(bToLastBegin, bToLastEnd) == 0) {
                                        if (haversine(roadIterator->coordinate->longitude, roadIterator->coordinate->latitude, curr->longitude, curr->latitude) == 0) {
                                            currentProbability = curr->probability;
                                        }
                                        else cout << "Debug: divided by zero BP!\n";
                                    }
                                    else currentProbability = curr->probability * (haversine(roadIterator->coordinate->longitude, roadIterator->coordinate->latitude, curr->longitude, curr->latitude) / std::min(bToLastBegin->distance, bToLastEnd->distance));
                                    if (currentProbability > maxProbability) {
                                        maxProbability = currentProbability;
                                        maxCandidate = curr;
                                        delete maxDijk;
                                        if (bToLastBegin->distance < bToLastEnd->distance) {
                                            maxDijk = bToLastBegin;
                                            delete bToLastEnd;
                                        } else {
                                            maxDijk = bToLastEnd;
                                            delete bToLastBegin;
                                        }
                                    } else {
                                        delete bToLastBegin;
                                        delete bToLastEnd;
                                    }
                                }
                                if (maxProbability == 0) {
                                    // 可能是因为道路不连通
                                    delete maxDijk;
                                    //cout <<"Error: maxProbability is 0 in road " << (*road)->roadId <<std::endl;abort();
                                    continue;
                                }
                                Track *maxTrack = new Track(maxCandidate->track);
                                //maxTrack->id.push_back(roadIterator->road->roadId);
                                maxTrack->id.swap(maxDijk->roadId);
                                maxTrack->date = date;
                                maxTrack->hour = hour;
                                maxTrack->minute = minute;
                                maxTrack->second = second;
                                maxTrack->candidate = *roadIterator->coordinate;
                                //maxTrack->roadCoordinate.emplace_back(*a);
                                //maxTrack->roadCoordinate.emplace_back(*roadIterator->coordinate);
                                maxTrack->roadCoordinate.swap(maxDijk->roadCoordinate);
                                candidates->emplace_back(probability * maxProbability, roadIterator->road->roadId, roadIterator->coordinate->longitude, roadIterator->coordinate->latitude, a, roadIterator->coordinate, maxTrack);
                                delete maxDijk;
                            } else {
                                Track *maxTrack = new Track();
                                maxTrack->id.push_back(roadIterator->road->roadId);
                                maxTrack->date = date;
                                maxTrack->hour = hour;
                                maxTrack->minute = minute;
                                maxTrack->second = second;
                                maxTrack->candidate = *roadIterator->coordinate;
                                maxTrack->roadCoordinate.emplace_back(*a);
                                
                                maxTrack->roadCoordinate.emplace_back(*roadIterator->coordinate);
                                
                                candidates->emplace_back(probability, roadIterator->road->roadId, roadIterator->coordinate->longitude, roadIterator->coordinate->latitude, a, roadIterator->coordinate, maxTrack);
                            }
                        }
                    } else {
                        // 垂足作为候选点 https://blog.csdn.net/RJxiaowu/article/details/84046555
                        const double u = (deltaLon * (B_lon - longitude) * cos40 + deltaLat * (B_lat - latitude)) /
                                (pow(deltaLon, 2) + pow(deltaLat, 2));
                        const double footLongitude = (B_lon * cos40 - u * deltaLon) / cos40; // 垂足的经纬度
                        const double footLatitude = B_lat - u * deltaLat;
                        //list<Coordinate> *foot = new list<Coordinate>; // 这里必须放到堆区，否则会出现指向局部变量的指针
                        //foot->emplace_back(footLongitude, footLatitude);
                        //foot->push_back(footLatitude);

                        const double probability = calcNormalDistri(haversine(footLongitude, footLatitude, longitude, latitude), 0, 0.02);
                        if (lastCandidates != nullptr) {
                            // 计算概率，选出概率最大的 (viterbi 维特比算法)，并算入轨迹之中
                            double maxProbability = 0;
                            FiveLargest<Candidate>::const_iterator maxCandidate;
                            DijkReturn *maxDijk = nullptr;
                            for (FiveLargest<Candidate>::const_iterator curr = lastCandidates->cbegin(); curr != lastCandidates->cend(); ++curr) {
                                // 需要找出两端点来计算
                                //cout << "G";
                                DijkReturn *aToLastBegin = dijkstra(curr->segmentBegin, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_PREV,
                                            a, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_PREV);
                                aToLastBegin->distance += haversine(A_lon, A_lat, footLongitude, footLatitude) + haversine(curr->longitude, curr->latitude, curr->segmentBegin->longitude, curr->segmentBegin->latitude);
                                //cout << "H";
                                DijkReturn *aToLastEnd = dijkstra(curr->segmentEnd, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_NEXT,
                                             a, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_PREV);
                                aToLastEnd->distance += haversine(A_lon, A_lat, footLongitude, footLatitude) + haversine(curr->longitude, curr->latitude, curr->segmentEnd->longitude, curr->segmentEnd->latitude);

                                //cout << "I";
                                DijkReturn *bToLastBegin = dijkstra(curr->segmentBegin, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_PREV,
                                             roadIterator->coordinate, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_NEXT);
                                bToLastBegin->distance += haversine(B_lon, B_lat, footLongitude, footLatitude) + haversine(curr->longitude, curr->latitude, curr->segmentBegin->longitude, curr->segmentBegin->latitude);

                                //cout << "J";
                                DijkReturn *bToLastEnd = dijkstra(curr->segmentEnd, roadmap.at(curr->roadId)->coordinates.cbegin(), roadmap.at(curr->roadId)->coordinates.cend(), curr->roadId, SEARCH_NEXT,
                                             roadIterator->coordinate, roadIterator->road->coordinates.cbegin(), roadIterator->road->coordinates.cend(), roadIterator->road->roadId, SEARCH_NEXT);
                                bToLastEnd->distance += haversine(B_lon, B_lat, footLongitude, footLatitude) + haversine(curr->longitude, curr->latitude, curr->segmentEnd->longitude, curr->segmentEnd->latitude);

                                //cout << "K";
                                if (std::min(std::min(aToLastBegin->distance, aToLastEnd->distance), std::min(bToLastBegin->distance, bToLastEnd->distance)) == 0) {
                                    cout << "Debug: Divided by zero.\n";
                                }
                                const double currentProbability = curr->probability * (haversine(footLongitude, footLatitude, curr->longitude, curr->latitude)
                                        / std::min(std::min(aToLastBegin->distance, aToLastEnd->distance), std::min(bToLastBegin->distance, bToLastEnd->distance)));
                                if (currentProbability > maxProbability) {
                                    delete maxDijk;
                                    maxDijk = min(min(aToLastBegin, aToLastEnd), min(bToLastBegin, bToLastEnd));
                                    // 这样写是为了方便删除
                                    if (aToLastBegin == maxDijk) aToLastBegin = nullptr;
                                    else if (aToLastEnd == maxDijk) aToLastEnd = nullptr;
                                    else if (bToLastBegin == maxDijk) bToLastBegin = nullptr;
                                    else bToLastEnd = nullptr;
                                    maxProbability = currentProbability;
                                    maxCandidate = curr;
                                }
                                delete aToLastBegin;
                                delete aToLastEnd;
                                delete bToLastBegin;
                                delete bToLastEnd;
                            }
                            if (maxProbability == 0) {
                                delete maxDijk;
                                continue;
                            }
                            Track *maxTrack = new Track(maxCandidate->track);
                            //maxTrack->id.push_back(roadIterator->road->roadId);
                            maxTrack->id.swap(maxDijk->roadId);
                            maxTrack->date = date;
                            maxTrack->hour = hour;
                            maxTrack->minute = minute;
                            maxTrack->second = second;
                            maxTrack->candidate = Coordinate(footLongitude, footLatitude);
                            //maxTrack->roadCoordinate.emplace_back(*a);
                            //maxTrack->roadCoordinate.emplace_back(*roadIterator->coordinate);
                            maxTrack->roadCoordinate.swap(maxDijk->roadCoordinate);
                            
                            candidates->emplace_back(probability * maxProbability, roadIterator->road->roadId, footLongitude, footLatitude, a, roadIterator->coordinate, maxTrack);
                            delete maxDijk;
                        } else {
                            Track *maxTrack = new Track();
                            maxTrack->id.push_back(roadIterator->road->roadId);
                            maxTrack->date = date;
                            maxTrack->hour = hour;
                            maxTrack->minute = minute;
                            maxTrack->second = second;
                            //Coordinate foot(footLongitude, footLatitude);
                            maxTrack->candidate = Coordinate(footLongitude, footLatitude);
                            maxTrack->roadCoordinate.emplace_back(*a);
                            
                            maxTrack->roadCoordinate.emplace_back(*roadIterator->coordinate);
                            
                            candidates->emplace_back(probability, roadIterator->road->roadId, footLongitude, footLatitude, a, roadIterator->coordinate, maxTrack);
                        }
                    }
                }
                            // 把这次的候选点作为新一次的 lastCandidates
                            // 注意，如果这次的候选点一个也找不到，说明有严重问题，应该 abort 或提示用户【认真的吗？【TODO:如果有了GeoHash，能否放大搜索范围呢？】
                            // 事实上，地图太稀疏了，只能把阈值弄大点，或者我这里干脆跳过去
                // 令一个采样点的最大候选点个数为 5
            }
            //cout<<"Z";
        }
        // cout << "Debug: finish adding.\n";
        // 最后，释放上次的内存
        if (candidates->empty()) {
            //cout << "Warning: " << std::fixed << std::setprecision(7) << longitude << ',' << latitude << " can't find candidiate in the map. " << std::endl;
            // abort();
            // 直接放弃这次的采样点（无法找到合理匹配）
            delete candidates;
        } else {
            // 删除未被引用的
            if (lastCandidates)
            for (FiveLargest<Candidate>::iterator lastFive = lastCandidates->begin(); lastFive != lastCandidates->end(); ++lastFive) {
                if (lastFive->track->referenceCount == 0) {
                    lastFive->track->deleteAncestor();
                }
                else lastFive->track = nullptr;
            }
            delete lastCandidates;
            lastCandidates = candidates;
            // 开始调整大小：
            if (lastCandidates->cbegin() != lastCandidates->cend()) {
                while ((--lastCandidates->cend())->probability > 1048576) {
                    // 如果最小的太大，要调小
                    for (FiveLargest<Candidate>::iterator curr = lastCandidates->begin(); curr != lastCandidates->end(); ++curr) {
                        curr->probability /= 1048576;
                        //cout << curr->probability <<'\t';
                    }
                }
                while (lastCandidates->cbegin()->probability < 1.0 / 1048576) {
                    // 如果最大的太小，要调大
                    for (FiveLargest<Candidate>::iterator curr = lastCandidates->begin(); curr != lastCandidates->end(); ++curr) {
                        curr->probability *= 1048576;
                        //cout << curr->probability <<'\t';
                    }
                }
            }
        }
        // if (!candidates->empty())  candidatePoint.push_back(candidates);
    }
    /*for (auto i : candidatePoint) {
        for (float j : *i) {
            cout << std::fixed << std::setprecision(7) << j << ' ';
        }
        cout << std::endl;
    }*/
    taxiLog.close();
    cout << "Taxi " << taxiNo << " is OK !\n";// << std::endl;
    double resultProbability = 0;
    FiveLargest<Candidate>::const_iterator resultRoad;

    if (lastCandidates) { // 如果 lastCandidates 为空，说明根本没有可以匹配的点，也就不会输出匹配轨迹文件
        for (FiveLargest<Candidate>::const_iterator i = lastCandidates->cbegin(); i != lastCandidates->cend(); ++i) {
            if (i->probability > resultProbability) {
                resultProbability = i->probability;
                resultRoad = i;
            }
        }
//        for (short roadId : resultRoad->track.id) {
//            cout << roadmap[roadId]->roadName << '\t';
//        }
        stack<const Track *> track;
        track.push(resultRoad->track);
        sprintf(fileName, "./TaxiRoadMatchUpd/taxi%d.txt", taxiNo);
        std::ofstream matchResult(fileName);
        if (!matchResult) {
            cout << "Error: cant output result" << std::endl;
            abort();
        }
        const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
        matchResult.write(reinterpret_cast<const char*>(bom), sizeof(bom)); // 这两行是为了在 Windows 下输出 UTF 格式所必需的
        matchResult.fill('0');
        matchResult << std::fixed << std::setprecision(7);
        while (track.top()->father) {
            track.push(track.top()->father);
        }
        while (!track.empty()) {
            const Track *const currTrack = track.top();
            list<Coordinate>::const_iterator road = currTrack->roadCoordinate.cbegin();
            short date = currTrack->date, hour = currTrack->hour, minute = currTrack->minute, second = currTrack->second;
            //Coordinate candidate = currTrack->candidate;
            // cout << "F: " << track.roadCoordinate.size() << " S: " << track.id.size() << std::endl;
            // 输出格式：2008-02-02 15:36:08 候选点经度,候选点纬度 起点经度,起点纬度 终点经度,终点纬度 道路id,道路编号及名称
            list<short>::const_iterator id = currTrack->id.cbegin();
            for (int i = 0; i < currTrack->id.size(); ++i) {
                matchResult << "2008-02-";
                matchResult.width(2);
                matchResult << date << ' ';
                matchResult.width(2);
                matchResult << hour << ':';
                matchResult.width(2);
                matchResult << minute << ':';
                matchResult.width(2);
                if (i != currTrack->id.size() - 1)
                    matchResult << second << ' ' << 0.0 << ',' << 0.0 << ' '
                            << road->longitude << ',' << road->latitude << ' ';
                else matchResult << second << ' ' << currTrack->candidate.longitude << ',' << currTrack->candidate.latitude << ' '
                            << road->longitude << ',' << road->latitude << ' ';
                ++road;
                matchResult << road->longitude << ',' << road->latitude << ' ' << *id << ',';
                const char * rdName = roadmap[*id]->roadName;
                if (rdName[0] != 0) matchResult << roadmap[*id]->roadName << '\n';
                else matchResult <<  "无名道路" << '\n';
                ++road;
                ++id;
            }
        //    delete currTrack;
            track.pop();
        }
        matchResult.close();
        //cout << std::endl;
            // 释放该释放的
        for (FiveLargest<Candidate>::iterator lastFive = lastCandidates->begin(); lastFive != lastCandidates->end(); ++lastFive) {
            lastFive->track->deleteAncestor();
        }
        delete lastCandidates;
    }
}
int main() {
    clock_t start = clock();
    readGeojson();
    generateAdjacencyList();//已经在跑下面这些了
    //int num[] = {2, 3, 6, 7, 9, 10, 12, 14, 15, 16, 17, 18, 19, 20, 21, 24, 25, 26, 27, 28, 31, 34, 35, 36, 37, 38, 39, 41, 42, 44, 48, 49, 51, 52, 53, 54, 55, 56, 58, 59, 60, 61, 66, 69, 70, 72, 73, 74, 75, 76, 79, 84, 86, 89, 91, 94, 98, 100, 102, 103, 106, 107, 113, 115, 116, 118, 120, 122, 123, 124, 126, 127, 129, 130, 131, 132, 133, 135, 136, 141, 142, 146, 147, 150, 152, 153, 154, 157, 161, 163, 164, 166, 167, 168, 175, 176, 177, 179, 181, 183, 188, 191, 193, 196, 201, 203, 205, 207, 208, 215, 216, 218, 219, 220, 222, 225, 230, 233, 238, 242, 248, 249, 250, 251, 252, 253, 255, 257, 258, 260, 261, 262, 263, 264, 265, 266, 269, 270, 273, 274, 275, 276, 277, 278, 280, 281, 282, 283, 284, 285, 286, 287, 288, 289, 291, 293, 294, 297, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 319, 320, 321, 322, 323, 324, 325, 327, 328, 329, 330, 333, 334, 336, 337, 340, 341, 342, 343, 344, 345, 346, 347, 349, 352, 353, 354, 355, 356, 357, 358, 359, 362, 363, 364, 366, 371, 372, 373, 374, 375, 376, 377, 378, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390, 391, 394, 395, 397, 398, 399, 401, 402, 404, 405, 406, 409, 410, 411, 413, 415, 420, 421, 426, 429, 430, 431, 434, 436, 437, 438, 439, 440, 441, 442, 443, 444, 445, 446, 447, 448, 449, 452, 453, 454, 456, 457, 458, 459, 462, 463, 464, 465, 468, 469, 473, 474, 475, 476, 477, 478, 480, 483, 484, 485, 486, 487, 488, 489, 490, 491, 492, 493, 494, 495, 496, 497, 498, 500};
    // https://zhuanlan.zhihu.com/p/51173703
    #pragma omp parallel for //num_threads(2)
    for (int i = 3942; i <= 4035; ++i) { //  8126,8179,8554,8662,8696,8717,9109,9754
        calculateTaxiPath(i); // 上次进行到：2237-7104
    }
    //for (int i = 21; i < sizeof(num) / sizeof(int); ++i) {//已经完成1-8716,8718-10357了，还差8717
    //    calculateTaxiPath(num[i]);
    //}
    // 清除 roadmap
    for (auto i : roadmap) {
        delete i;
    }
    // 清除邻接表
    delete[] adjacencyJunctionList;
    // 清除 hashTable
    for (int i = 0; i < 1024*2048; ++i) {
        delete hashTable[i];
    }
    cout << "Haversine called " << callTime << " times." <<std::endl;
    clock_t finish = clock();
    cout << "Time cost: " << (finish - start) << std::endl;
}