// 指定两个矩形区域，统计在不同的时间段，往来这两个区域之间的车流量的变化
// 关键：1. 不同时间段 2. 往来分离
// 先读原始轨迹文件，得出往来的车辆的起始终止时间；再进行分析，可以只按小时统计，得出车流量随小时的分布；也可以让用户自己指定一个时间段
#include "TrafficBetweenTwoRect.hpp"
#include <omp.h>
extern const char *TAXI_LOG_PATH;

namespace TrafficBetweenTwoRect {
list<Traffic> trafficList;
inline bool isInRectangle(float lefttopLon, float lefttopLat, float rightbottomLon, float rightbottomLat, float candidateLon, float candidateLat) noexcept {
    return (candidateLon > lefttopLon && candidateLat < lefttopLat && candidateLon < rightbottomLon && candidateLat > rightbottomLat);
}
// 注意，这个函数是不含天的，只有时分秒
inline bool isInTimeInterval(short hour, short min, short sec, short startHour, short startMin,
                             short startSec, short endHour, short endMin, short endSec) noexcept {
    int mergedTime = sec + (min << 7) + (hour << 14);
    return (mergedTime >= startSec + (startMin << 7) + (startHour << 14)
        && mergedTime <= endSec + (endMin << 7) + (endHour << 14));
}
int readFileInput(float a1longitude, float a1latitude, float a2longitude, float a2latitude, float b1longitude,
                   float b1latitude, float b2longitude, float b2latitude) {
    #pragma omp parallel for
    for (int taxiNo = 1; taxiNo <= 10357; ++taxiNo) {
        char fileName[40];
        sprintf(fileName, "%s/%d.txt", TAXI_LOG_PATH, taxiNo);
        ifstream input(fileName);
        if (!input) {
            //cout << "No input " << fileName << '\n';
            continue;
            //abort();
        }
        char buffer[50];
        // 1,2008-02-02 15:36:08,实际位置经度,实际位置纬度
        char number[20];
        bool isLeave = false; // 往 (A->B)
        bool isCome = false; // 来 (B->A)
        short last_day = -1, last_hour = -1, last_minute = -1, last_second = -1;
        float last_lat = 0, last_lon = 0;
        short currentStartDay, currentStartHour, currentStartMinute, currentStartSecond;
        while (input.getline(buffer, 50)) {
            int i = 0, j = 0;
            while (buffer[i] != ',' && buffer[i] != 0) ++i;
            if (buffer[i] == 0) {break;}//return taxiNo;
            short day = buffer[i + 10] - '0';
            short hour = (buffer[i + 12] - '0') * 10 + (buffer[i + 13] - '0');
            short minute = (buffer[i + 15] - '0') * 10 + (buffer[i + 16] - '0');
            short second = (buffer[i + 18] - '0') * 10 + (buffer[i + 19] - '0');

            if (day == last_day && hour == last_hour && minute == last_minute && second == last_second) {
                continue;
            }
            last_day = day; last_hour = hour; last_minute = minute; last_second = second;


            i += 21;
            while (buffer[i] != ',') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float longitude;
            sscanf(number, "%f", &longitude);

            ++i; j = 0;
            while (buffer[i] != 0) { // 纬度
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float latitude;
            sscanf(number, "%f", &latitude);

            if ((latitude == last_lat && longitude == last_lon) || latitude < 39.4 || latitude > 41.1 || longitude < 115.4 || longitude > 117.6) {
                continue; // 定位有问题，忽略此点（不在北京市）
            }
            last_lat = latitude; last_lon = longitude;


            if (isInRectangle(a1longitude, a1latitude, a2longitude, a2latitude, longitude, latitude)) {
                if (isCome) {
                    #pragma omp critical (tbtr1)
                    trafficList.emplace_back(currentStartDay, currentStartHour, currentStartMinute, currentStartSecond, day, hour, minute, second, false);
                    isCome = false;
                }
                currentStartDay = day; currentStartHour = hour; currentStartMinute = minute; currentStartSecond = second;
                isLeave = true;
            } else if (isInRectangle(b1longitude, b1latitude, b2longitude, b2latitude, longitude, latitude)) {
                if (isLeave) {
                    #pragma omp critical (tbtr1)
                    trafficList.emplace_back(currentStartDay, currentStartHour, currentStartMinute, currentStartSecond, day, hour, minute, second, true);
                    isLeave = false;
                }
                currentStartDay = day; currentStartHour = hour; currentStartMinute = minute; currentStartSecond = second;
                isCome = true;
            }

        }
        input.close();
    }
    return 0;
}
// 传回指针，只销毁第一层
int** freqPerDay(short startHour, short startMinute, short startSecond, short endHour, short endMinute, short endSecond) {
    int *leaveFreq = new int[7]; // 从 2008-02-02 开始，到 2008-02-08
    int *comeFreq = new int[7];
    memset(leaveFreq, 0, sizeof(int) * 7);
    memset(comeFreq, 0, sizeof(int) * 7);
    for (list<Traffic>::const_iterator i = trafficList.cbegin(); i != trafficList.cend(); ++i) {
        if (i->beginDay != i->endDay) continue; // 跨天的不算
        if (isInTimeInterval(i->beginHour, i->beginMin, i->beginSec, startHour, startMinute, startSecond, 
            endHour, endMinute, endSecond) && isInTimeInterval(i->endHour, i->endMin, i->endSec, startHour, startMinute, startSecond, 
            endHour, endMinute, endSecond)) {
            if (i->isLeave) {
                ++leaveFreq[i->beginDay - 2];
            } else {
                ++comeFreq[i->beginDay - 2];
            }
        }
    }
    /*cout << "Leave freq: ";
    for (int i = 0; i < 7; ++i) {
        cout << (i + 2) << " Feb: " << leaveFreq[i] << ' ';
    }
    cout << "\nCome freq: ";
    for (int i = 0; i < 7; ++i) {
        cout << (i + 2) << " Feb: " << comeFreq[i] << ' ';
    }
    cout << '\n';*/
    int **result = new int*[2]{leaveFreq, comeFreq};
    return result;
}
// 传回指针，注意销毁两层
int** freqPerHour(int unit) {
    int groupNum = ceil(24.0 / unit);
    int *leaveFreq = new int[groupNum]; // 从 2008-02-02 开始，到 2008-02-08
    int *comeFreq = new int[groupNum];
    memset(leaveFreq, 0, sizeof(int) * groupNum);
    memset(comeFreq, 0, sizeof(int) * groupNum);
    for (list<Traffic>::const_iterator i = trafficList.cbegin(); i != trafficList.cend(); ++i) {
        if (i->beginDay != i->endDay || i->beginHour != i->endHour) continue; // 跨小时的不算
        if (i->isLeave) {
            ++leaveFreq[i->beginHour / unit];
        } else {
            ++comeFreq[i->beginHour / unit];
        }
    }
    /*cout << "Leave freq: ";
    for (int i = 0; i < groupNum; ++i) {
        cout << (i * unit) << ":00-" << std::min(24, i * unit + unit) << ":00 : " << leaveFreq[i] << '\n';
    }
    cout << "\nCome freq: ";
    for (int i = 0; i < groupNum; ++i) {
        cout << (i * unit) << ":00-" << std::min(24, i * unit + unit) << ":00 : " << comeFreq[i] << '\n';
    }*/
    int **result = new int*[2]{leaveFreq, comeFreq};
    return result;
}
/*int main() {
    const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
    cout.write(reinterpret_cast<const char*>(bom), sizeof(bom)); // 这两行是为了在 Windows 下输出 UTF 格式所必需的
    
    for (int i = 1; i <= 10357; ++i) {
        // 调用者有必要保证两个区域不重叠
        // 北京南 - 天坛东门
        readFileInput(i, 116.35, 39.91, 116.40, 39.8, 116.45, 39.9 ,116.55, 39.8);
    }
    freqPerDay(15, 0, 0, 17, 0, 0);
    freqPerHour(2);
}*/
}
