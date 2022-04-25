#ifndef MDFXWINDOW_H
#define MDFXWINDOW_H

#include <QMainWindow>
#include <QtWidgets/QMainWindow>
//#include"ui_mainwindow.h"

extern const char *TAXI_LOG_PATH;

namespace Ui {
class mdfxWindow;
}

class mdfxWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit mdfxWindow(QWidget *parent = 0);
    ~mdfxWindow();
private slots:
    void chaxun(float wg,float day1,float day2,float hou1,float hou2,float min1,float min2,float sec1,float sec2);
private:
    Ui::mdfxWindow *ui;
};

#endif // MDFXWINDOW_H
