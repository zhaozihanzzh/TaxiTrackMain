#include "PointCollector.h"
#include <queue>
void PointCollector::onBoundChange(int zoomLevel, float nwlon, float nwlat, float selon, float selat)
{

    qDebug(QString::asprintf("BoundChanged: %d %f,%f %f,%f", zoomLevel, nwlon, nwlat, selon, selat).toStdString().c_str());
    int depth = 1;
    // 按照实际显示范围的界限进行计算，为了使横向不超过 32 个格子，每个格子的经度大小
    float gridDist = (selon - nwlon) / 32;
    // 这里，四叉树第一层跨度是 122km，每深一层跨度减半，而每格子长度是 gridDist * 111.1 km
    // 因此 depthLimit 为需要折半的次数，即四叉树第 depthLimit 层的结点占据的范围相当于屏幕长度 1/32 的正方形
    int depthLimit = ceil(log2(122.0 / (gridDist * 111.1)));

    std::queue<QuadTreeNode *> level;
    std::queue<QuadTreeNode *> nextLevel;
    level.push(&treeRoot);
    std::list<std::pair<std::pair<float, float>, int>> aggregate;
    // 层序遍历
    while (true) {
        if (level.front()->northWest == nullptr) {
            // 四叉树中当前结点没儿子（已经是叶子了），需要显示当前结点中的点：接下来对遍历每个点 i
            for (auto i : level.front()->points) {
                if (i.first >= nwlon && i.first <= selon && i.second >= selat && i.second <= nwlat) {
                    // i 处在可视范围内
                    if (zoomLevel >= 19) {
                        // 地图缩放等级大于等于 19，使用 百度地图 PointCollection 显示
                        page->runJavaScript(QString::asprintf("addPointInCollection(%f, %f)", i.first, i.second));
                    } else {
                        // https://www.cnblogs.com/LBSer/p/4417127.html
                        // https://cloud.tencent.com/developer/news/736953
                        // 这里调用网格距离算法（Grid-Distance-based Clustering）
                        // 初始时没有任何已知聚合点，然后对每个点进行迭代，计算一个点的外包正方形，
                        // 若此点的外包正方形与现有的聚合点的外包正方形不相交，则新建聚合点；
                        // 若相交，则把该点聚合到距离最近的聚合点中，如此循环，直到所有点都遍历完毕。
                        std::list<std::pair<std::pair<float, float>, int>>::iterator nearestPoint;
                        double minDist = DBL_MAX;
                        for (std::list<std::pair<std::pair<float, float>, int>>::iterator j = aggregate.begin(); j != aggregate.end(); ++j) {

                            if (abs(i.first - j->first.first) < gridDist && abs(i.second - j->first.second) < gridDist / COS40) {
                                // 如果 i 和所选的矩形有交集，计算并更新最小距离
                                double currDist = pow((i.first - j->first.first) * COS40, 2) + pow(i.second - j->first.second, 2);
                                   if (currDist < minDist) {
                                       minDist = currDist;
                                       nearestPoint = j;
                                   }
                            }
                        }
                        if (minDist == DBL_MAX) {
                            aggregate.emplace_back(std::pair<float, float>(i.first, i.second), 1);
                        } else {
                            nearestPoint->second++;
                        }
                    }
                }
            }
        } else {
            // 不是叶子结点，放进下一层
            if (level.front()->northWest->selonBound > nwlon && level.front()->northWest->nwlonBound < selon
                && level.front()->northWest->nwlatBound > selat && level.front()->northWest->selatBound < nwlat) {
                nextLevel.push(level.front()->northWest);
            }
            if (level.front()->northEast->selonBound > nwlon && level.front()->northEast->nwlonBound < selon
                && level.front()->northEast->nwlatBound > selat && level.front()->northEast->selatBound < nwlat) {
                nextLevel.push(level.front()->northEast);
            }
            if (level.front()->southWest->selonBound > nwlon && level.front()->southWest->nwlonBound < selon
                && level.front()->southWest->nwlatBound > selat && level.front()->southWest->selatBound < nwlat) {
                nextLevel.push(level.front()->southWest);
            }
            if (level.front()->southEast->selonBound > nwlon && level.front()->southEast->nwlonBound < selon
                && level.front()->southEast->nwlatBound > selat && level.front()->southEast->selatBound < nwlat) {
                nextLevel.push(level.front()->southEast);
            }
        }

        level.pop();
        if (level.empty()) {
            // 当前层遍历结束，如果 1) 缩放等级小于等于 13 且现在的每个结点对应的范围相当于长边 1/32 的正方形，
            // 或者 2) 现在已经是叶子结点了， 那么停止
            if ((zoomLevel <= 13 && depth >= depthLimit) || nextLevel.empty()) {
                break;
            }
            std::swap(level, nextLevel);
            ++depth;
        }
    }
    while (!nextLevel.empty()) {
        // 聚合剩下的点（此时 level 里的结点都是中间节点，不是叶子节点）。缩放等级小于等于 13 时才会出现此情况
        // 这里的实现较为简单，直接把方格中心作为点显示出
        page->runJavaScript(QString::asprintf("addpoint(%f, %f)", (nextLevel.front()->nwlonBound + nextLevel.front()->selonBound) / 2,
                                              (nextLevel.front()->nwlatBound + nextLevel.front()->selatBound) / 2));
        nextLevel.pop();
    }
    for (auto a : aggregate) {
        // 添加聚合好的点
        page->runJavaScript(QString::asprintf("addlabel(%f, %f, %d)", a.first.first, a.first.second, a.second));
    }
    if (zoomLevel >= 19)
        page->runJavaScript("showCollection()");
    qDebug(QString::asprintf("Showing %d aggregated points", aggregate.size()).toStdString().c_str());
}
void PointCollector::addPoint(float longitude, float latitude) {
    QuadTreeNode *node = &treeRoot;
    // 找到对应的叶子结点
    while (node->northWest != nullptr) {
        if (longitude >= (node->nwlonBound + node->selonBound) / 2) {
            if (latitude >= (node->nwlatBound + node->selatBound) / 2) {
                node = node->northEast;
            } else node = node->southEast;
        } else if (latitude >= (node->nwlatBound + node->selatBound) / 2) {
            node = node->northWest;
        } else node = node->southWest;
    }
    // 如果要添加的结点已经满了，需要分裂出子结点。极端情况下可能分裂后所有的点都处于某个儿子上，这时得循环这一过程
    //int cycleTime = 0;
    while (node->points.size() >= capacity) {
        //++cycleTime;
        node->northEast = new QuadTreeNode((node->nwlonBound + node->selonBound) / 2, node->nwlatBound, node->selonBound, (node->nwlatBound + node->selatBound) / 2);
        node->northWest = new QuadTreeNode(node->nwlonBound, node->nwlatBound, (node->nwlonBound + node->selonBound) / 2, (node->nwlatBound + node->selatBound) / 2);
        node->southEast = new QuadTreeNode((node->nwlonBound + node->selonBound) / 2, (node->nwlatBound + node->selatBound) / 2, node->selonBound, node->selatBound);
        node->southWest = new QuadTreeNode(node->nwlonBound, (node->nwlatBound + node->selatBound) / 2, (node->nwlonBound + node->selonBound) / 2, node->selatBound);
        // 分裂点
        while (!node->points.empty()) {
            if (node->points.back().first >= (node->nwlonBound + node->selonBound) / 2) {
                if (node->points.back().second >= (node->nwlatBound + node->selatBound) / 2) {
                    node->northEast->points.emplace_back(node->points.back());
                } else node->southEast->points.emplace_back(node->points.back());
            } else if (node->points.back().second >= (node->nwlatBound + node->selatBound) / 2) {
                node->northWest->points.emplace_back(node->points.back());
            } else node->southWest->points.emplace_back(node->points.back());
            node->points.pop_back();
        }
        if (longitude >= (node->nwlonBound + node->selonBound) / 2) {
            if (latitude >= (node->nwlatBound + node->selatBound) / 2) {
                node = node->northEast;
            } else node = node->southEast;
        } else if (latitude >= (node->nwlatBound + node->selatBound) / 2) {
            node = node->northWest;
        } else node = node->southWest;
    }

    //if (cycleTime > 1) {
        //qDebug(QString::asprintf("Extreme condition: num is %d", node->points.size()).toStdString().c_str());
    //}
    node->points.emplace_back(longitude, latitude);
}
