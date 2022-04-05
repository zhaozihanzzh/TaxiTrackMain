#include "LoadRoadMap.hpp"
// https://www.codeproject.com/articles/22488/distance-using-longitiude-and-latitude-using-c
// CPOL 协议开源代码
// 半正矢公式（根据球面两点经纬度确定大圆上的距离，返回值是 km）
//4.0*atan(1.0);
const double FACTOR = 33554432;//pow(2, 25);
const double PIdivide180 = 0.0174532925199432954743716805978692718781530857086181640625;
const double cos40 = 0.76604444311897801345168090847437269985675811767578125;
long long callTime = 0;
// 进一步优化可以参考：https://tech.meituan.com/2014/09/05/lucene-distance.html
double haversine(double long1, double lat1, double long2, double lat2) noexcept {
++callTime;
    //main code inside the class
    const double dlat1=lat1*PIdivide180;

    const double dlong1=long1*PIdivide180;
    const double dlat2=lat2*PIdivide180;
    const double dlong2=long2*PIdivide180;

    const double dLong=dlong1-dlong2;
    const double dLat=dlat1-dlat2;

    const double aHarv= pow(sin(dLat/2.0),2.0)+cos(dlat1)*cos(dlat2)*pow(sin(dLong/2),2);
    const double cHarv=2*atan2(sqrt(aHarv),sqrt(1.0-aHarv));
    //earth's radius from wikipedia varies between 6,356.750 km — 6,378.135 km (˜3,949.901 — 3,963.189 miles)
    //The IUGG value for the equatorial radius of the Earth is 6378.137 km (3963.19 mile)
    const double earth=6378.137;//I am doing miles, just change this to radius in kilometers to get distances in km
    /*double distance=*/ return earth*cHarv;
    // return distance;
}
/// https://tech.meituan.com/2014/09/05/lucene-distance.html
/*double distHaversineRAD(float lon1, float lat1, float lon2, float lat2) noexcept {
    lat1=lat1*PIdivide180;

    lon1=lon1*PIdivide180;
    lat2=lat2*PIdivide180;
    lon2=lon2*PIdivide180;
    const double hsinX = sin((lon1 - lon2) * 0.5);
    const double hsinY = sin((lat1 - lat2) * 0.5);
    const double h = hsinY * hsinY +
            (cos(lat1) * cos(lat2) * hsinX * hsinX);
    return 2 * atan2(sqrt(h), sqrt(1 - h)) * 6378.137;
}*/
/*double haversine(list<float>::const_iterator a, list<float>::const_iterator b) noexcept {
    float aLat = *(++a); --a;
    float bLat = *(++b); --b;
    return haversine(*a, aLat, *b, bLat);
}*/
double haversine(const list<Coordinate>::const_iterator & a, const list<Coordinate>::const_iterator & b) noexcept {
    return haversine(a->longitude, a->latitude, b->longitude, b->latitude);
}
inline double calcNormalDistri(double x, double mu, double sigma) noexcept {
    return FACTOR * pow(2.7182818284590452353602874713526624977572, -pow(x - mu, 2) / (2 * pow(sigma, 2))) / (sigma * sqrt(2 * 3.14159265359));
}
inline double getEuclideanDistance(double A_lon, double A_lat, double B_lon, double B_lat) noexcept {
    return sqrt(pow((A_lon - B_lon) * cos40, 2) + pow(A_lat - B_lat, 2));
}
// https://halfrost.com/go_spatial_search/
// 右上开，左下闭 115~117
// TODO:不用这么复杂，直接除一下单位长度就行
short getLongitudeHash(float lon) noexcept {
    lon -= 115;
    short hash = 0;
    for (int i = 0; i < 10; ++i) {
        hash <<= 1;
        if (lon >= 1) {
            ++hash;
            lon -= 1;
        }
        lon *= 2;
    }
    return hash;
}
// 39~41
short getLatitudeHash(float lat) noexcept {
    lat -= 39;
    short hash = 0;
    for (int i = 0; i < 11; ++i) {
        hash <<= 1;
        if (lat >= 1) {
            ++hash;
            lat -= 1;
        }
        lat *= 2;
    }
    return hash;
}
float getLongitudeBlock(short hash) noexcept { // 返回 hash 所在区块的西侧经线经度
    int num = 0;
    float lon = 0;
    for (int i = 0; i < 10; ++i) {
        lon /= 2;
        if (hash % 2) {
            ++lon;
        }
        hash >>= 1;
    }
    return lon + 115;
}
float getLatitudeBlock(short hash) noexcept { // 返回 hash 所在区块的南侧纬线纬度
    int num = 0;
    float lat = 0;
    for (int i = 0; i < 11; ++i) {
        lat /= 2;
        if (hash % 2) {
            ++lat;
        }
        hash >>= 1;
    }
    return lat + 39;
}
struct GeoHashNode {
    Road *road;
    list<Coordinate>::const_iterator coordinate;
    GeoHashNode(Road *_road, list<Coordinate>::const_iterator _coordinate): road(_road), coordinate(_coordinate) {}
};