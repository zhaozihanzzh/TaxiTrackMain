#ifndef WINDOW_H
#define WINDOW_H

#include <QMainWindow>
#include <QtWebEngineWidgets>
#include <QtCharts/QChartView>
#include "components/qtmaterialdialog.h"
#include "components/qtmaterialtextfield.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Window; } // .ui 文件生成的类的命名空间
QT_END_NAMESPACE

class Window : public QMainWindow
{
    Q_OBJECT
 // 宏，必须处于类定义的最前面
public:
    explicit Window(QWidget *parent = nullptr); // parent 是空指针时说明这个widget 已经处于top-level
    ~Window();

private slots:



    void cancel();
    //void on_actionTest_triggered();
    /*void trafficBetweenTwoRectWin2(float a1longitude, float a1latitude, float a2longitude,
                                           float a2latitude, float b1longitude,
                                           float b1latitude, float b2longitude, float b2latitude);*/
    void on_actionTrafficBetweenTwoRect_triggered();
    void trafficBetweenTwoRectWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                   QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                                   QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                                   QtMaterialTextField * b2lon, QtMaterialTextField * b2lat);
    void on_actionSingleRectTraffic_triggered();
    void singleRectTrafficWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                               QtMaterialTextField * a2lon, QtMaterialTextField * a2lat);
    void on_actionWholeCityFrequencyAnalysis_triggered();
private:
    Ui::Window *ui;
    QtMaterialDialog *dialog;
    QStackedLayout *switchArea;
    QtCharts::QChartView *chartView;
    void wholeCityFrequencyAnalysisWin2(QtMaterialTextField *kField, QtMaterialTextField *xField);
};
#endif // WINDOW_H
