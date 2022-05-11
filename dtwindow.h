#ifndef DTWINDOW_H
#define DTWINDOW_H

#include <QMainWindow>
#include <QtWidgets/QMainWindow>
#include "PointCollector.h"

extern const char *TAXI_LOG_PATH;
extern const char *TAXI_MATCH_PATH;

namespace Ui
{
    class dtWindow;
}
class dtWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit dtWindow(QWidget *parent = 0);
    ~dtWindow();
private slots:
    void loadFinished(float d);
private:
    Ui::dtWindow *ui;
    PointCollector *collector;
};

#endif // DTWINDOW_H
