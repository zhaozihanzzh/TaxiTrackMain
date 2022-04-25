#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"dtwindow.h"
#include"fwczwindow.h"
#include"mdfxwindow.h"
#include <QtCharts/QChartView>
#include <QStackedLayout>
#include "components/qtmaterialdialog.h"
#include "components/qtmaterialtextfield.h"
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void cancel();
    //void on_actionTest_triggered();
    void on_buttonTrafficBetweenTwoRect_clicked();
    void on_buttonSingleRectTraffic_clicked();
    void on_buttonRectFrequencyAnalysis_clicked();

    void on_buttonWholeCityFrequencyAnalysis_clicked();
    void on_buttonTravelTimeAnalysis_clicked();

private:
    Ui::MainWindow *ui;
    dtWindow dt;
    fwczWindow fw;
    mdfxWindow md;

    QtMaterialDialog *dialog;
    QStackedLayout *switchArea;
    QtCharts::QChartView *chartView;
    void wholeCityFrequencyAnalysisWin2(QtMaterialTextField *kField, QtMaterialTextField *xField);
    void trafficBetweenTwoRectWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                   QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                                   QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                                   QtMaterialTextField * b2lon, QtMaterialTextField * b2lat);
    void singleRectTrafficWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                               QtMaterialTextField * a2lon, QtMaterialTextField * a2lat);
    void rectFrequencyAnalysisWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                   QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                                   QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                                   QtMaterialTextField * b2lon, QtMaterialTextField * b2lat,
                                   QtMaterialTextField *kField);
    void travelTimeAnalysisWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                                QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                                QtMaterialTextField * b2lon, QtMaterialTextField * b2lat,
                                short interval);
};

#endif // MAINWINDOW_H
