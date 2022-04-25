#ifndef POINTCOLLECTOR_H
#define POINTCOLLECTOR_H
#include <QObject>
#include <QString>
#include <list>
#include <QWebEnginePage>
#define COS40 0.766044
class PointCollector : public QObject
{
    Q_OBJECT
public slots:
    void onBoundChange(int zoomLevel, float nwlon, float nwlat, float selon, float selat);
public:
    PointCollector(QWebEnginePage *p, QObject *parent = nullptr):
        QObject(parent), page(p), treeRoot(115.114, 41.6, 117.986, 39.4) { // 115.7, 117.4
        // 之所以选取 [115.114, 117.986] 是为了让经纬度数值范围保持 cos40° 的倍数，这样每个方格都是正方形。
        treeRoot.northWest = nullptr;
    }
    void addPoint(float longitude, float latitude);
private:

    const int capacity = 27500; // 每个结点的最大容量
    struct QuadTreeNode {
        float nwlonBound;
        float nwlatBound;
        float selonBound;
        float selatBound;
        std::list<std::pair<float, float>> points;
        QuadTreeNode *northWest; // 如果它是 nullptr，说明来到了叶子结点
        QuadTreeNode *northEast;
        QuadTreeNode *southWest;
        QuadTreeNode *southEast;
        QuadTreeNode(float _nwlonBound, float _nwlatBound, float _selonBound, float _selatBound):
            nwlonBound(_nwlonBound), nwlatBound(_nwlatBound), selonBound(_selonBound), selatBound(_selatBound),
            northWest(nullptr) {}
    };
    QWebEnginePage *page;
    QuadTreeNode treeRoot;
};

#endif // POINTCOLLECTOR_H
