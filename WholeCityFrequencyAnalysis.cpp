// 先读入 TaxiRoadMatch 中的记录文件，读入时计算距离，与用户传入的距离参数 X 进行比较，通过的再统计其频率
// 统计完频率后，依次放入大小为 K 的小顶堆中，如果堆满，则拿出堆顶与传入的进行比较，如果堆顶更小，则弹出堆顶把新元素加入，否则不加入
// TODO:更高级一点地，可以让相邻的路径相连成一条路径
#include <queue>
#include <fstream>
#include <omp.h>
#include "WholeCityFrequencyAnalysis.hpp"
#include "GeographyCalc.hpp"
using std::priority_queue; // 默认是大顶堆
using std::ifstream;
using std::endl;
// 统计整个城市中最繁忙的路径
extern char** nameTable;
extern const char *TAXI_MATCH_PATH;
namespace WholeCityFrequencyAnalysis {
list<RoadItem *> *frequency;
int readInput(float minDistance, int itemNum) {
    #pragma omp parallel for
    for (int taxiNo = 1; taxiNo <= 10357; ++taxiNo) {
        char fileName[40];
        sprintf(fileName, "%s/taxi%d.txt", TAXI_MATCH_PATH, taxiNo);
        ifstream input(fileName);
        // 我们保证记录文件要么是格式正常的，要么不存在
        if (!input) {
            //cout << "No input in " << fileName << '\n';
            continue;
            //return -1;
        }
        char buffer[128];
        // 2008-02-02 15:36:08 候选点经度,候选点纬度 起点经度,起点纬度 终点经度,终点纬度 道路id,道路编号及名称
        // 道路 id 取值在 [0, 17067]
        char number[20];
        float lastSrcLon = 0, lastSrcLat = 0, lastDestLon = 0, lastDestLat = 0;
        while (input.getline(buffer, 128)) {
            int i = 20, j = 0;
            while (buffer[i] != ' ') ++i; // 越过候选点
            ++i;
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
            // 如果起点和终点和上一次的一样，就不算“又”一次
            if ( (sourceLon == lastSrcLon && destLon == lastDestLon && sourceLat == lastSrcLat && destLat == lastDestLat)
               || (sourceLon == lastDestLon && destLon == lastSrcLon && sourceLat == lastDestLat && destLat == lastSrcLat)) {
                continue;
            }
            lastSrcLon = sourceLon; lastSrcLat = sourceLat; lastDestLon = destLon; lastDestLat = destLat;
            // cout << haversine(sourceLon, sourceLat, destLon, destLat) << '\n';
            if (haversine(sourceLon, sourceLat, destLon, destLat) < minDistance) {
                continue;
            }

            ++i; j = 0;
            while (buffer[i] != ',') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            int roadId;
            sscanf(number, "%d", &roadId);
            #pragma omp critical (wcfa1)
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
            // cout << "Increase " << roadId <<',' <<  sourceLon <<',' << sourceLat  <<',' << destLon  <<',' << destLat;
            increaseFrequency(roadId, sourceLon, sourceLat, destLon, destLat);
        }
        input.close();
        //cout << "Taxi " << taxiNo << " is OK. \n";
    }
    return 0;
}

/*int main() {
    const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    cout.write(reinterpret_cast<const char*>(bom), sizeof(bom)); // 这两行是为了在 Windows 下输出 UTF 格式所必需的
    
    nameTable = new char*[19000]; // 不小于路的 id 数，如果更换了地图，需要修改
    frequency = new list<RoadItem *>[19000];
    memset(nameTable, 0, sizeof(char *) * 19000);

    float X = 0.1; // 单位 km
    int K = 5;
    for (int i = 1; i <= 10357; ++i) {
        readInput(i, X, K);
    }
    priority_queue<RoadItem *, vector<RoadItem *>, RoadFreqCmp> heap;
    for (int i = 0; i < 19000; ++i) {
        for (RoadItem *rd : frequency[i]) {
            if (heap.size() < K) {
                heap.push(rd);
                ///cout<<"P"<<i;
            } else if (heap.top()->freq < rd->freq) {
                delete heap.top();
                heap.pop();//cout<<"P"<<i;
                heap.push(rd);
            } else delete rd;
        }
    }
    if (heap.empty()) {
        cout << "No path satisfies the given demand. \n";
    }
    while (!heap.empty()) {
        RoadItem *rd = heap.top();
        heap.pop();
        cout << nameTable[rd->roadId] << ' ' << rd->freq << ' ' << rd->sourceLon << ',' << rd->sourceLat
             << ' ' << rd->destLon << ',' << rd->destLat << std::endl;
        delete rd;
    }

    // 释放资源
    for (int i = 0; i < 19000; ++i) {
        delete[] nameTable[i];
    }
    delete[] nameTable;
    delete[] frequency;
}*/
void increaseFrequency(short roadId, float sourceLon, float sourceLat, float destLon, float destLat) {
    #pragma omp critical (wcfa2)
    {
        // 从 Source 到 Dest 还是从 Dest 到 Source 都算的
        list<RoadItem *>::iterator i = frequency[roadId].begin();
        while (i != frequency[roadId].cend()) {
            if ( ((*i)->sourceLon == sourceLon && (*i)->sourceLat == sourceLat && (*i)->destLon == destLon && (*i)->destLat == destLat) ||
               ((*i)->sourceLon == destLon && (*i)->sourceLat == destLat && (*i)->destLon == sourceLon && (*i)->destLat == sourceLat)) {
                break;
            }
            ++i;
        }
        if (i != frequency[roadId].cend()) {
            ++((*i)->freq);
        } else {
            frequency[roadId].emplace_back(new RoadItem(roadId, sourceLon, sourceLat, destLon, destLat, 1));
        }
    }
}
}
