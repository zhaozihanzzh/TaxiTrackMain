#ifndef FWCZWINDOW_H
#define FWCZWINDOW_H

#include <QMainWindow>
#include <QtWidgets/QMainWindow>
#include"ui_mainwindow.h"

extern const char *TAXI_LOG_PATH;

namespace Ui {
class fwczWindow;
}

class fwczWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit fwczWindow(QWidget *parent = 0);
    ~fwczWindow();
private slots:
    void chaxun(float lon1,float lat1,float lon2,float lat2,float day1,float day2,float hou1,float hou2,float min1,float min2,float sec1,float sec2);
private:
    Ui::fwczWindow *ui;
};

#endif // FWCZWINDOW_H
