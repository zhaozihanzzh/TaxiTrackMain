#include "window.h"
#include "ui_window.h" // 这是window.ui 自动生成的
#include <QFile>
#include <QTextStream>
#include <QLabel>
#include <cstdio>
#include <QtConcurrent/QtConcurrent>
#include <QtCharts/QBarSet>
#include <QtCharts/QtCharts>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <vector>
#include <QTableWidget>
#include <queue>

#include "components/qtmaterialdialog.h"
#include "components/qtmaterialflatbutton.h"
#include "components/qtmaterialtextfield.h"
#include "components/qtmaterialtabs.h"
#include "components/qtmaterialprogress.h"
#include "components/qtmaterialsnackbar.h"

#include "TrafficBetweenTwoRect.hpp"
#include "SingleRectTraffic.hpp"
#include "WholeCityFrequencyAnalysis.hpp"
#include "RectFrequencyAnalysis.hpp"
#include "TravelTimeAnalysis.hpp"

using std::vector;
using std::priority_queue;

extern char** nameTable;

Window::Window(QWidget *parent)
    : QMainWindow(parent) // 基类构造函数
    , ui(new Ui::Window) //
{
    ui->setupUi(this);

    //ui->
    //QAction::

    ui->webView->load(QUrl("qrc:/baidumap/index.html"));

    //this->setCentralWidget(ui->textEdit);
}

Window::~Window()
{
    delete ui;
}



/*void Window::on_actionTest_triggered() // 测试按钮，已经被删了
{
    ui->webView->page()->runJavaScript("var polyline = new BMapGL.Polyline([\
                                       new BMapGL.Point(116.399, 39.910),\
                                       new BMapGL.Point(116.405, 39.920),\
                                       new BMapGL.Point(116.423493, 39.907445)], {\
                                           strokeColor: 'blue',\
                                           strokeWeight: 2,\
                                           strokeOpacity: 0.5\
                                       }\
                                   );\
                                   map.addOverlay(polyline);");
}*/

void Window::cancel() {
    //dialog->hideDialog();
    dialog->close();
}
void Window::on_actionTrafficBetweenTwoRect_triggered()
{ 
    dialog = new QtMaterialDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
    //dialog->setWindowModality(Qt::WindowModality::WindowModal);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(20, 20, 20, 20);

    // 以下是对话框内容
    QLabel *title = new QLabel(QString::fromLocal8Bit("区域关联分析1"));
    title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
    layout->addWidget(title);
    QLabel *hint = new QLabel(QString::fromLocal8Bit(
                    "用户指定两个矩形区域，统计在不同的时间段，往来这两个区域之间的车流量的变化。\n轨迹在北纬39.4~41.1，东经115.4~117.6之间"));
    layout->addWidget(hint);
    // 输入区域
    QHBoxLayout *a1 = new QHBoxLayout;
    QHBoxLayout *a2 = new QHBoxLayout;
    QtMaterialTextField *a1lon = new QtMaterialTextField();
    a1lon->setLabel(QString::fromLocal8Bit("矩形A左上角经度"));
    QDoubleValidator *lonLimit = new QDoubleValidator;
    lonLimit->setRange(115.4, 117.6);
    lonLimit->setDecimals(5);
    a1lon->setValidator(lonLimit);
    QtMaterialTextField *a1lat = new QtMaterialTextField();
    a1lat->setLabel(QString::fromLocal8Bit("矩形A左上角纬度"));
    QDoubleValidator *latLimit = new QDoubleValidator;
    latLimit->setRange(39.4, 41.1);
    latLimit->setDecimals(5);
    a1lat->setValidator(latLimit);
    QtMaterialTextField *a2lon = new QtMaterialTextField();
    a2lon->setLabel(QString::fromLocal8Bit("矩形A右下角经度"));
    a2lon->setValidator(lonLimit);
    QtMaterialTextField *a2lat = new QtMaterialTextField();
    a2lat->setLabel(QString::fromLocal8Bit("矩形A右下角纬度"));
    a2lat->setValidator(latLimit);
    a1->addWidget(a1lon);
    a1->addWidget(a1lat);
    a2->addWidget(a2lon);
    a2->addWidget(a2lat);
    layout->addLayout(a1);
    layout->addLayout(a2);
    QHBoxLayout *b1 = new QHBoxLayout;
    QHBoxLayout *b2 = new QHBoxLayout;
    QtMaterialTextField *b1lon = new QtMaterialTextField();
    b1lon->setLabel(QString::fromLocal8Bit("矩形B左上角经度"));
    b1lon->setValidator(lonLimit);
    QtMaterialTextField *b1lat = new QtMaterialTextField();
    b1lat->setLabel(QString::fromLocal8Bit("矩形B左上角纬度"));
    b1lat->setValidator(latLimit);
    QtMaterialTextField *b2lon = new QtMaterialTextField();
    b2lon->setLabel(QString::fromLocal8Bit("矩形B右下角经度"));
    b2lon->setValidator(lonLimit);
    QtMaterialTextField *b2lat = new QtMaterialTextField();
    b2lat->setLabel(QString::fromLocal8Bit("矩形B右下角纬度"));
    b2lat->setValidator(latLimit);
    b1->addWidget(b1lon);
    b1->addWidget(b1lat);
    b2->addWidget(b2lon);
    b2->addWidget(b2lat);
    layout->addLayout(b1);
    layout->addLayout(b2);
    // 最下面两个按钮
    QHBoxLayout *buttons = new QHBoxLayout();
    QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
    btnCancel->setForegroundColor(QColor(0xd5, 0x00, 0x00));
    btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnCancel);
    connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
    QtMaterialFlatButton *btnNext = new QtMaterialFlatButton(QString::fromLocal8Bit("下一步"));
    btnNext->setForegroundColor(QColor(0x00, 0x96, 0x88));
    btnNext->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnNext);
    //a1lon->hasAcceptableInput()
    connect(btnNext, &QtMaterialFlatButton::clicked, this, [=](){
        /*emit */trafficBetweenTwoRectWin2(a1lon, a1lat, a2lon, a2lat, b1lon, b1lat, b2lon, b2lat);
    });
    buttons->setAlignment(Qt::AlignRight);
    layout->addLayout(buttons);
    dialog->setWindowLayout(layout);

    ///dialog.layout()->addWidget(new QPushButton("1"));
    //dialog.setLayout(layout);
    dialog->show();
    dialog->showDialog();
    //dialog->raise();
    //dialog->activateWindow();
}

void Window::trafficBetweenTwoRectWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                       QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                                       QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                                       QtMaterialTextField * b2lon, QtMaterialTextField * b2lat)
{
    if (a1lon->hasAcceptableInput() && a1lat->hasAcceptableInput() && a2lon->hasAcceptableInput()
        && a2lat->hasAcceptableInput() && b1lon->hasAcceptableInput() && b1lat->hasAcceptableInput()
        && b2lon->hasAcceptableInput() && b2lat->hasAcceptableInput()) {
        float a1longitude, a1latitude, a2longitude, a2latitude, b1longitude, b1latitude, b2longitude,
              b2latitude;
        a1longitude = a1lon->text().toFloat();
        a1latitude = a1lat->text().toFloat();
        a2longitude = a2lon->text().toFloat();
        a2latitude = a2lat->text().toFloat();
        b1longitude = b1lon->text().toFloat();
        b1latitude = b1lat->text().toFloat();
        b2longitude = b2lon->text().toFloat();
        b2latitude = b2lat->text().toFloat();
        if ((a1longitude >= b1longitude && a1longitude < b2longitude) || (a2longitude > b1longitude && a2longitude <= b2longitude)) {
            if ((a1latitude <= b1latitude && a1latitude > b2latitude) || (a2latitude < b1latitude && a2latitude >= b2latitude)) {
                qDebug("Invalid input");
                QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
                snackBar->addMessage(QString::fromLocal8Bit("输入的 A 和 B 有重叠。"));
                snackBar->show();
                return;
            }
        }
        if ((b1longitude >= a1longitude && b1longitude < a2longitude) || (b2longitude > a1longitude && b2longitude <= a2longitude)) {
            if ((b1latitude <= a1latitude && b1latitude > a2latitude) || (b2latitude < a1latitude && b2latitude >= a2latitude)) {
                qDebug("Invalid input");
                QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
                snackBar->addMessage(QString::fromLocal8Bit("输入的 A 和 B 有重叠。"));
                snackBar->show();
                return;
            }
        }
        if (a1longitude >= a2longitude || a1latitude <= a2latitude || b1longitude >= b2longitude || b1latitude <= b2latitude) {
            qDebug("Invalid input.");
            QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
            snackBar->addMessage(QString::fromLocal8Bit("矩形左上到右下范围错误。"));
            snackBar->show();
            return;
        }
        dialog->close();

        // Load taxi logs and show progress bar dialog
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        QVBoxLayout *progressLayout = new QVBoxLayout;
        progressLayout->setContentsMargins(20, 20, 20, 20);

        QLabel *title = new QLabel(QString::fromLocal8Bit("正在加载"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        progressLayout->addWidget(title);

        QtMaterialProgress *progressBar = new QtMaterialProgress;
        progressBar->setProgressType(Material::ProgressType::DeterminateProgress);
        progressBar->setValue(0);
        progressBar->setMinimum(0);
        progressBar->setMaximum(10357);
        progressBar->setTextVisible(true);
        progressLayout->addWidget(progressBar);
        dialog->setWindowLayout(progressLayout);
        dialog->show();
        dialog->showDialog();
        //dialog->setWindowModality(Qt::WindowModality::WindowModal);

        // 读轨迹

        QEventLoop loop;
        QFutureWatcher<int> watcher;
        connect(&watcher, &QFutureWatcher<int>::finished, &loop, &QEventLoop::quit);
        for (int i = 1; i <= 10357; ++i) {
            // 立即 connect
            QFuture<int> future = QtConcurrent::run(std::bind(&TrafficBetweenTwoRect::readFileInput, i, a1longitude, a1latitude, a2longitude, a2latitude,
                                                    b1longitude, b1latitude, b2longitude, b2latitude));
            watcher.setFuture(future);
            loop.exec();
            progressBar->setValue(i);
        }
        dialog->close();
        delete dialog;

        // 新建窗口
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
        QVBoxLayout *layout = new QVBoxLayout();
        layout->setContentsMargins(20, 20, 20, 20);
        title = new QLabel(QString::fromLocal8Bit("区域关联分析1"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        layout->addWidget(title);

        // Tab
        QtMaterialTabs *tabs = new QtMaterialTabs();
        tabs->addTab(QString::fromLocal8Bit("按天"));
        tabs->addTab(QString::fromLocal8Bit("按小时"));
        switchArea = new QStackedLayout; // 不能是函数作用域的，否则 lambda 表达式里会出错

        QHBoxLayout *perDayLayout = new QHBoxLayout;
        // Tab 0
        QIntValidator *hourLimit = new QIntValidator;
        hourLimit->setRange(0, 23);
        QIntValidator *minsecLimit = new QIntValidator;
        minsecLimit->setRange(0, 59);
        QtMaterialTextField *startHour = new QtMaterialTextField, *startMinute = new QtMaterialTextField, *startSecond = new QtMaterialTextField;
        startHour->setLabel(QString::fromLocal8Bit("起始时"));
        startHour->setValidator(hourLimit);
        startMinute->setLabel(QString::fromLocal8Bit("起始分"));
        startMinute->setValidator(minsecLimit);
        startSecond->setLabel(QString::fromLocal8Bit("起始秒"));
        startSecond->setValidator(minsecLimit);
        QtMaterialTextField *endHour = new QtMaterialTextField, *endMinute = new QtMaterialTextField, *endSecond = new QtMaterialTextField;
        endHour->setLabel(QString::fromLocal8Bit("结束时"));
        endHour->setValidator(hourLimit);
        endMinute->setLabel(QString::fromLocal8Bit("结束分"));
        endMinute->setValidator(minsecLimit);
        endSecond->setLabel(QString::fromLocal8Bit("结束秒"));
        endSecond->setValidator(minsecLimit);
        perDayLayout->addWidget(startHour);
        perDayLayout->addWidget(startMinute);
        perDayLayout->addWidget(startSecond);
        perDayLayout->addWidget(endHour);
        perDayLayout->addWidget(endMinute);
        perDayLayout->addWidget(endSecond);
        QWidget *perDayWidget = new QWidget;
        perDayWidget->setLayout(perDayLayout);
        switchArea->addWidget(perDayWidget);

        // Tab 1
        QtMaterialTextField *interval = new QtMaterialTextField;
        interval->setLabel(QString::fromLocal8Bit("间隔小时数"));
        QIntValidator *intervalLimit = new QIntValidator;
        intervalLimit->setRange(1, 24);
        interval->setValidator(intervalLimit);
        QWidget *perHourWidget = new QWidget;
        QVBoxLayout *perHourLayout = new QVBoxLayout;
        perHourLayout->addWidget(interval);
        perHourWidget->setLayout(perHourLayout);
        switchArea->addWidget(perHourWidget);

        // Handle Tabs
        connect(tabs, &QtMaterialTabs::currentChanged, this, ([&](int index) {
                switchArea->setCurrentIndex(index);
        }));
        layout->addWidget(tabs);
        layout->addLayout(switchArea);
        // 以下是对话框内容
        //QLabel *title = new QLabel(QString::fromLocal8Bit("区域关联分析1"));
        //title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        //layout->addWidget(title);
        //QLabel *hint = new QLabel(QString::fromLocal8Bit("选择"));
        //layout->addWidget(hint);


        // 最下面两个按钮
        QHBoxLayout *buttons = new QHBoxLayout();
        QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
        btnCancel->setForegroundColor(QColor(0xf4, 0x43, 0x36));
        btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        buttons->addWidget(btnCancel);
        connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
        QtMaterialFlatButton *btnAnalyze = new QtMaterialFlatButton(QString::fromLocal8Bit("分析"));
        btnAnalyze->setForegroundColor(QColor(0x00, 0x96, 0x88));
        btnAnalyze->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        buttons->addWidget(btnAnalyze);
        chartView = new QChartView;
        chartView->setMinimumHeight(600);
        chartView->setMinimumWidth(1280);
        layout->addWidget(chartView);
        connect(btnAnalyze, &QtMaterialFlatButton::clicked, this, [=]() {
            int **result;
            int groupNum;
            int maxYValue = 0;
            QBarSet *comeSet = new QBarSet(QString::fromLocal8Bit("从A到B"));
            comeSet->setLabelColor(QColor(0,0,0));
            QBarSet *leaveSet = new QBarSet(QString::fromLocal8Bit("从B到A"));
            leaveSet->setLabelColor(QColor(0,0,0));
            QBarCategoryAxis *axisX = new QBarCategoryAxis;
            QValueAxis *axisY = new QValueAxis;
            QChart *chart = new QChart;
            QBarSeries *series = new QBarSeries();
            if (switchArea->currentIndex() == 0) {
                // Per Day
                chart->setTitle(QString::fromLocal8Bit("按天"));
                QStringList days;
                days << "Mon" << "Tue" << "Wed" << "Thu" << "Fri" << "Sat" << "Sun";
                axisX->append(days);

                result = TrafficBetweenTwoRect::freqPerDay(startHour->text().toInt(), startMinute->text().toInt(),
                                           startSecond->text().toInt(), endHour->text().toInt(),
                                           endMinute->text().toInt(), endSecond->text().toInt());
                groupNum = 7;

            } else {
                // Per Hour
                chart->setTitle(QString::fromLocal8Bit("按小时"));
                int unit = interval->text().toInt();
                groupNum = ceil(24.0 / unit);
                QStringList timeInterval;
                for (int i = 0; i < groupNum; ++i) {
                    //QString tag = () << "" <<  << "" << comeFreq[i] << '\n';
                    timeInterval << QString("%1:00-%2:00").arg(i * unit).arg(std::min(24, i * unit + unit));
                }
                axisX->append(timeInterval);
                result = TrafficBetweenTwoRect::freqPerHour(unit);
            }

            for (int i = 0; i < groupNum; ++i) {
                comeSet->append(result[1][i]);
                if (result[1][i] > maxYValue) {
                    maxYValue = result[1][i];
                }
                leaveSet->append(result[0][i]);
                if (result[0][i] > maxYValue) {
                    maxYValue = result[0][i];
                }
            }
            series->append(comeSet);
            series->append(leaveSet);
            series->setLabelsVisible(true);
            series->setLabelsPosition(QBarSeries::LabelsInsideEnd);
            axisY->setRange(0, maxYValue);
            chart->addSeries(series);

            chart->addAxis(axisX, Qt::AlignBottom);
            series->attachAxis(axisX);
            chart->addAxis(axisY, Qt::AlignLeft);
            series->attachAxis(axisY);

            //chartView->setS
            chartView->setChart(chart);
            chartView->setRenderHint(QPainter::Antialiasing);
            delete[] result;
        });
        buttons->setAlignment(Qt::AlignRight);
        layout->addLayout(buttons);
        dialog->setWindowLayout(layout);

        // 显示
        dialog->show();
        dialog->showDialog();
    }
}

// 区域关联分析2
void Window::on_actionSingleRectTraffic_triggered()
{
    dialog = new QtMaterialDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
    //dialog->setWindowModality(Qt::WindowModality::WindowModal);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(20, 20, 20, 20);

    // 以下是对话框内容
    QLabel *title = new QLabel(QString::fromLocal8Bit("区域关联分析2"));
    title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
    layout->addWidget(title);
    QLabel *hint = new QLabel(QString::fromLocal8Bit(
                  "用户指定一个矩形区域，统计往来该矩形区域和其他区域的车流量随时间的变化。\n轨迹在北纬39.4~41.1，东经115.4~117.6之间"));
    layout->addWidget(hint);
    // 输入区域
    QHBoxLayout *a1 = new QHBoxLayout;
    QHBoxLayout *a2 = new QHBoxLayout;
    QtMaterialTextField *a1lon = new QtMaterialTextField();
    a1lon->setLabel(QString::fromLocal8Bit("矩形左上角经度"));
    QDoubleValidator *lonLimit = new QDoubleValidator;
    lonLimit->setRange(115.4, 117.6);
    lonLimit->setDecimals(5);
    a1lon->setValidator(lonLimit);
    QtMaterialTextField *a1lat = new QtMaterialTextField();
    a1lat->setLabel(QString::fromLocal8Bit("矩形左上角纬度"));
    QDoubleValidator *latLimit = new QDoubleValidator;
    latLimit->setRange(39.4, 41.1);
    latLimit->setDecimals(5);
    a1lat->setValidator(latLimit);
    QtMaterialTextField *a2lon = new QtMaterialTextField();
    a2lon->setLabel(QString::fromLocal8Bit("矩形右下角经度"));
    a2lon->setValidator(lonLimit);
    QtMaterialTextField *a2lat = new QtMaterialTextField();
    a2lat->setLabel(QString::fromLocal8Bit("矩形右下角纬度"));
    a2lat->setValidator(latLimit);
    a1->addWidget(a1lon);
    a1->addWidget(a1lat);
    a2->addWidget(a2lon);
    a2->addWidget(a2lat);
    layout->addLayout(a1);
    layout->addLayout(a2);
    // 最下面两个按钮
    QHBoxLayout *buttons = new QHBoxLayout();
    QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
    btnCancel->setForegroundColor(QColor(0xd5, 0x00, 0x00));
    btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnCancel);
    connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
    QtMaterialFlatButton *btnNext = new QtMaterialFlatButton(QString::fromLocal8Bit("下一步"));
    btnNext->setForegroundColor(QColor(0x00, 0x96, 0x88));
    btnNext->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnNext);
    //a1lon->hasAcceptableInput()
    connect(btnNext, &QtMaterialFlatButton::clicked, this, [=](){
        /*emit */singleRectTrafficWin2(a1lon, a1lat, a2lon, a2lat);
    });
    buttons->setAlignment(Qt::AlignRight);
    layout->addLayout(buttons);
    dialog->setWindowLayout(layout);

    dialog->show();
    dialog->showDialog();
}

void Window::singleRectTrafficWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                   QtMaterialTextField * a2lon, QtMaterialTextField * a2lat)
{
    if (a1lon->hasAcceptableInput() && a1lat->hasAcceptableInput() && a2lon->hasAcceptableInput()
        && a2lat->hasAcceptableInput()) {
        float a1longitude, a1latitude, a2longitude, a2latitude;
        a1longitude = a1lon->text().toFloat();
        a1latitude = a1lat->text().toFloat();
        a2longitude = a2lon->text().toFloat();
        a2latitude = a2lat->text().toFloat();
        if (a1longitude >= a2longitude || a1latitude <= a2latitude) {
            qDebug("Invalid input.");
            QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
            snackBar->addMessage(QString::fromLocal8Bit("矩形左上到右下范围错误"));
            snackBar->show();
            return;
        }
        dialog->close();

        // Load taxi logs and show progress bar dialog
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        QVBoxLayout *progressLayout = new QVBoxLayout;
        progressLayout->setContentsMargins(20, 20, 20, 20);

        QLabel *title = new QLabel(QString::fromLocal8Bit("正在加载"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        progressLayout->addWidget(title);

        QtMaterialProgress *progressBar = new QtMaterialProgress;
        progressBar->setProgressType(Material::ProgressType::DeterminateProgress);
        progressBar->setValue(0);
        progressBar->setMinimum(0);
        progressBar->setMaximum(10357);
        progressBar->setTextVisible(true);
        progressLayout->addWidget(progressBar);
        dialog->setWindowLayout(progressLayout);
        dialog->show();
        dialog->showDialog();
        //dialog->setWindowModality(Qt::WindowModality::WindowModal);

        // 读轨迹

        QEventLoop loop;
        QFutureWatcher<int> watcher;
        connect(&watcher, &QFutureWatcher<int>::finished, &loop, &QEventLoop::quit);
        for (int i = 1; i <= 10357; ++i) {
            // 立即 connect
            //TrafficBetw
            QFuture<int> future = QtConcurrent::run(&SingleRectTraffic::readFileInput, i, a1longitude, a1latitude, a2longitude, a2latitude);
            watcher.setFuture(future);
            loop.exec();
            progressBar->setValue(i);
        }
        dialog->close();
        delete dialog;

        // 新建窗口
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
        QVBoxLayout *layout = new QVBoxLayout();
        layout->setContentsMargins(20, 20, 20, 20);
        title = new QLabel(QString::fromLocal8Bit("区域关联分析2"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        layout->addWidget(title);

        // Tab
        QtMaterialTabs *tabs = new QtMaterialTabs();
        tabs->addTab(QString::fromLocal8Bit("按天"));
        tabs->addTab(QString::fromLocal8Bit("按小时"));
        switchArea = new QStackedLayout; // 不能是函数作用域的，否则 lambda 表达式里会出错

        QHBoxLayout *perDayLayout = new QHBoxLayout;
        // Tab 0
        QIntValidator *hourLimit = new QIntValidator;
        hourLimit->setRange(0, 23);
        QIntValidator *minsecLimit = new QIntValidator;
        minsecLimit->setRange(0, 59);
        QtMaterialTextField *startHour = new QtMaterialTextField,
                *startMinute = new QtMaterialTextField, *startSecond = new QtMaterialTextField;
        startHour->setLabel(QString::fromLocal8Bit("起始时"));
        startHour->setValidator(hourLimit);
        startMinute->setLabel(QString::fromLocal8Bit("起始分"));
        startMinute->setValidator(minsecLimit);
        startSecond->setLabel(QString::fromLocal8Bit("起始秒"));
        startSecond->setValidator(minsecLimit);
        QtMaterialTextField *endHour = new QtMaterialTextField, *endMinute = new QtMaterialTextField, *endSecond = new QtMaterialTextField;
        endHour->setLabel(QString::fromLocal8Bit("结束时"));
        endHour->setValidator(hourLimit);
        endMinute->setLabel(QString::fromLocal8Bit("结束分"));
        endMinute->setValidator(minsecLimit);
        endSecond->setLabel(QString::fromLocal8Bit("结束秒"));
        endSecond->setValidator(minsecLimit);
        perDayLayout->addWidget(startHour);
        perDayLayout->addWidget(startMinute);
        perDayLayout->addWidget(startSecond);
        perDayLayout->addWidget(endHour);
        perDayLayout->addWidget(endMinute);
        perDayLayout->addWidget(endSecond);
        QWidget *perDayWidget = new QWidget;
        perDayWidget->setLayout(perDayLayout);
        switchArea->addWidget(perDayWidget);

        // Tab 1
        QtMaterialTextField *interval = new QtMaterialTextField;
        interval->setLabel(QString::fromLocal8Bit("间隔小时数"));
        QIntValidator *intervalLimit = new QIntValidator;
        intervalLimit->setRange(1, 24);
        interval->setValidator(intervalLimit);
        QWidget *perHourWidget = new QWidget;
        QVBoxLayout *perHourLayout = new QVBoxLayout;
        perHourLayout->addWidget(interval);
        perHourWidget->setLayout(perHourLayout);
        switchArea->addWidget(perHourWidget);

        // Handle Tabs
        connect(tabs, &QtMaterialTabs::currentChanged, this, ([&](int index) {
                switchArea->setCurrentIndex(index);
        }));
        layout->addWidget(tabs);
        layout->addLayout(switchArea);

        // 最下面两个按钮
        QHBoxLayout *buttons = new QHBoxLayout();
        QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
        btnCancel->setForegroundColor(QColor(0xf4, 0x43, 0x36));
        btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        buttons->addWidget(btnCancel);
        connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
        QtMaterialFlatButton *btnAnalyze = new QtMaterialFlatButton(QString::fromLocal8Bit("分析"));
        btnAnalyze->setForegroundColor(QColor(0x00, 0x96, 0x88));
        btnAnalyze->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        buttons->addWidget(btnAnalyze);
        chartView = new QChartView;
        chartView->setMinimumHeight(600);
        chartView->setMinimumWidth(1280);
        layout->addWidget(chartView);
        connect(btnAnalyze, &QtMaterialFlatButton::clicked, this, [=]() {
            int **result;
            int groupNum;
            int maxYValue = 0;
            QBarSet *comeSet = new QBarSet(QString::fromLocal8Bit("从A到B"));
            comeSet->setLabelColor(QColor(0,0,0));
            QBarSet *leaveSet = new QBarSet(QString::fromLocal8Bit("从B到A"));
            leaveSet->setLabelColor(QColor(0,0,0));
            QBarCategoryAxis *axisX = new QBarCategoryAxis;
            QValueAxis *axisY = new QValueAxis;
            QChart *chart = new QChart;
            QBarSeries *series = new QBarSeries();
            if (switchArea->currentIndex() == 0) {
                // Per Day
                chart->setTitle(QString::fromLocal8Bit("按天"));
                QStringList days;
                days << "Mon" << "Tue" << "Wed" << "Thu" << "Fri" << "Sat" << "Sun";
                axisX->append(days);

                result = SingleRectTraffic::freqPerDay(startHour->text().toInt(), startMinute->text().toInt(),
                                           startSecond->text().toInt(), endHour->text().toInt(),
                                           endMinute->text().toInt(), endSecond->text().toInt());
                groupNum = 7;

            } else {
                // Per Hour
                chart->setTitle(QString::fromLocal8Bit("按小时"));
                int unit = interval->text().toInt();
                groupNum = ceil(24.0 / unit);
                QStringList timeInterval;
                for (int i = 0; i < groupNum; ++i) {
                    //QString tag = () << "" <<  << "" << comeFreq[i] << '\n';
                    timeInterval << QString("%1:00-%2:00").arg(i * unit).arg(std::min(24, i * unit + unit));
                }
                axisX->append(timeInterval);
                result = SingleRectTraffic::freqPerHour(unit);
            }

            for (int i = 0; i < groupNum; ++i) {
                comeSet->append(result[1][i]);
                if (result[1][i] > maxYValue) {
                    maxYValue = result[1][i];
                }
                leaveSet->append(result[0][i]);
                if (result[0][i] > maxYValue) {
                    maxYValue = result[0][i];
                }
            }
            series->append(comeSet);
            series->append(leaveSet);
            series->setLabelsVisible(true);
            series->setLabelsPosition(QBarSeries::LabelsInsideEnd);
            axisY->setRange(0, maxYValue);
            chart->addSeries(series);

            chart->addAxis(axisX, Qt::AlignBottom);
            series->attachAxis(axisX);
            chart->addAxis(axisY, Qt::AlignLeft);
            series->attachAxis(axisY);

            //chartView->setS
            chartView->setChart(chart);
            chartView->setRenderHint(QPainter::Antialiasing);
            delete[] result;
        });
        buttons->setAlignment(Qt::AlignRight);
        layout->addLayout(buttons);
        dialog->setWindowLayout(layout);

        // 显示
        dialog->show();
        dialog->showDialog();
    }
}

void Window::on_actionWholeCityFrequencyAnalysis_triggered()
{
    dialog = new QtMaterialDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
    //dialog->setWindowModality(Qt::WindowModality::WindowModal);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(20, 20, 20, 20);

    // 以下是对话框内容
    QLabel *title = new QLabel(QString::fromLocal8Bit("频繁路径分析1"));
    title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));
    layout->addWidget(title);
    QLabel *hint = new QLabel(QString::fromLocal8Bit(
        "一条路径的频繁度可以定义为这条路径上通行的汽车的总数。\n根据用户给定的参数k，距离参数x，统计在整个城市中，长度超过x的最为频繁的前k个路径。"));
    layout->addWidget(hint);
    // 输入区域
    QHBoxLayout *fields = new QHBoxLayout;
    QtMaterialTextField *kField = new QtMaterialTextField();
    kField->setLabel(QString::fromLocal8Bit("前 k 个路径"));
    QIntValidator *kLimit = new QIntValidator;
    kLimit->setRange(0, 100);
    kField->setValidator(kLimit);
    QtMaterialTextField *xField = new QtMaterialTextField();
    xField->setLabel(QString::fromLocal8Bit("距离 x，单位为 km"));
    QDoubleValidator *xLimit = new QDoubleValidator;
    xLimit->setRange(0.0001, 200);
    xLimit->setDecimals(3);
    xField->setValidator(xLimit);
    fields->addWidget(kField);
    fields->addWidget(xField);
    layout->addLayout(fields);

    // 最下面两个按钮
    QHBoxLayout *buttons = new QHBoxLayout();
    QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
    btnCancel->setForegroundColor(QColor(0xd5, 0x00, 0x00));
    btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnCancel);
    connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
    QtMaterialFlatButton *btnAnalyze = new QtMaterialFlatButton(QString::fromLocal8Bit("分析"));
    btnAnalyze->setForegroundColor(QColor(0x00, 0x96, 0x88));
    btnAnalyze->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnAnalyze);
    //a1lon->hasAcceptableInput()
    connect(btnAnalyze, &QtMaterialFlatButton::clicked, this, [=](){
        /*emit */wholeCityFrequencyAnalysisWin2(kField, xField);
    });
    buttons->setAlignment(Qt::AlignRight);
    layout->addLayout(buttons);
    dialog->setWindowLayout(layout);

    ///dialog.layout()->addWidget(new QPushButton("1"));
    //dialog.setLayout(layout);
    dialog->show();
    dialog->showDialog();
}
void Window::wholeCityFrequencyAnalysisWin2(QtMaterialTextField *kField, QtMaterialTextField *xField) {
    if (kField->hasAcceptableInput() && xField->hasAcceptableInput()) {
        int k = kField->text().toInt();
        float x = xField->text().toFloat();

        dialog->close();

        // Load taxi logs and show progress bar dialog
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        QVBoxLayout *progressLayout = new QVBoxLayout;
        progressLayout->setContentsMargins(20, 20, 20, 20);

        QLabel *title = new QLabel(QString::fromLocal8Bit("正在加载"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        progressLayout->addWidget(title);

        QtMaterialProgress *progressBar = new QtMaterialProgress;
        progressBar->setProgressType(Material::ProgressType::DeterminateProgress);
        progressBar->setValue(0);
        progressBar->setMinimum(0);
        progressBar->setMaximum(10357);
        progressBar->setTextVisible(true);
        progressLayout->addWidget(progressBar);
        dialog->setWindowLayout(progressLayout);
        dialog->show();
        dialog->showDialog();
        //dialog->setWindowModality(Qt::WindowModality::WindowModal);

        // 读轨迹
        WholeCityFrequencyAnalysis::frequency = new list<RoadItem *>[19000];
        QEventLoop loop;
        QFutureWatcher<int> watcher;
        connect(&watcher, &QFutureWatcher<int>::finished, &loop, &QEventLoop::quit);
        for (int i = 1; i <= 10357; ++i) {
            // 立即 connect
            //TrafficBetw
            QFuture<int> future = QtConcurrent::run(&WholeCityFrequencyAnalysis::readInput, i, x, k);
            watcher.setFuture(future);
            loop.exec();
            progressBar->setValue(i);
        }
        dialog->close();
        delete dialog;

        // 新建窗口
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
        QVBoxLayout *layout = new QVBoxLayout();
        layout->setContentsMargins(20, 20, 20, 20);
        title = new QLabel(QString::fromLocal8Bit("频繁路径分析1"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));
        layout->addWidget(title);

        // 频率统计
        priority_queue<RoadItem *, vector<RoadItem *>, RoadFreqCmp> heap;
        for (int i = 0; i < 19000; ++i) {
            for (RoadItem *rd : WholeCityFrequencyAnalysis::frequency[i]) {
                if (heap.size() < k) {
                    heap.push(rd);

                } else if (heap.top()->freq < rd->freq) {
                    delete heap.top();
                    heap.pop();
                    heap.push(rd);
                } else delete rd;
            }
        } // TODO:看看卡不卡，如果卡，放到前一个环节
        if (heap.empty()) {
            qDebug("No path satisfies the given demand.");
            QLabel *emptyLabel = new QLabel(QString::fromLocal8Bit("找不到满足要求的路径。"));
            layout->addWidget(emptyLabel);
        } else {

            QTableWidget *table = new QTableWidget(k, 4);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            QStringList header;
            header << QString::fromLocal8Bit("路名") << QString::fromLocal8Bit("频率") << QString::fromLocal8Bit("起点") << QString::fromLocal8Bit("终点");
            table->setHorizontalHeaderLabels(header);
            while (!heap.empty()) {
                RoadItem *rd = heap.top();
                heap.pop();

                table->setItem(heap.size(), 0, new QTableWidgetItem(nameTable[rd->roadId]));
                table->setItem(heap.size(), 1, new QTableWidgetItem(QString::asprintf("%d", rd->freq)));
                table->setItem(heap.size(), 2, new QTableWidgetItem(QString("%1,%2").arg(rd->sourceLon).arg(rd->sourceLat)));
                table->setItem(heap.size(), 3, new QTableWidgetItem(QString("%1,%2").arg(rd->destLon).arg(rd->destLat)));
                delete rd;
            }
            table->setMinimumSize(480, 240);
            table->resizeColumnsToContents();
            layout->addWidget(table);
        }
        // 释放资源
        delete[] WholeCityFrequencyAnalysis::frequency;

        // 按钮
        QHBoxLayout *buttons = new QHBoxLayout();
        QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("关闭"));
        btnCancel->setForegroundColor(QColor(0xf4, 0x43, 0x36));
        btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
        buttons->addWidget(btnCancel);
        buttons->setAlignment(Qt::AlignRight);
        layout->addLayout(buttons);
        dialog->setWindowLayout(layout);

        // 显示
        dialog->show();
        dialog->showDialog();
    }
}

void Window::on_actionRectFrequencyAnalysis_triggered()
{
    dialog = new QtMaterialDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
    //dialog->setWindowModality(Qt::WindowModality::WindowModal);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(20, 20, 20, 20);

    // 以下是对话框内容
    QLabel *title = new QLabel(QString::fromLocal8Bit("频繁路径分析2"));
    title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));
    layout->addWidget(title);
    QLabel *hint = new QLabel(QString::fromLocal8Bit(
                   "给定两个矩形区域A和B，分析从A到B的最为频繁的前k个通行路径。\n轨迹在北纬39.4~41，东经115.4~117之间"));
    layout->addWidget(hint);
    // 输入区域
    QHBoxLayout *a1 = new QHBoxLayout;
    QHBoxLayout *a2 = new QHBoxLayout;
    QtMaterialTextField *a1lon = new QtMaterialTextField();
    a1lon->setLabel(QString::fromLocal8Bit("矩形A左上角经度"));
    QDoubleValidator *lonLimit = new QDoubleValidator;
    lonLimit->setRange(115.4, 117.6);
    lonLimit->setDecimals(5);
    a1lon->setValidator(lonLimit);
    QtMaterialTextField *a1lat = new QtMaterialTextField();
    a1lat->setLabel(QString::fromLocal8Bit("矩形A左上角纬度"));
    QDoubleValidator *latLimit = new QDoubleValidator;
    latLimit->setRange(39.4, 41.1);
    latLimit->setDecimals(5);
    a1lat->setValidator(latLimit);
    QtMaterialTextField *a2lon = new QtMaterialTextField();
    a2lon->setLabel(QString::fromLocal8Bit("矩形A右下角经度"));
    a2lon->setValidator(lonLimit);
    QtMaterialTextField *a2lat = new QtMaterialTextField();
    a2lat->setLabel(QString::fromLocal8Bit("矩形A右下角纬度"));
    a2lat->setValidator(latLimit);
    a1->addWidget(a1lon);
    a1->addWidget(a1lat);
    a2->addWidget(a2lon);
    a2->addWidget(a2lat);
    layout->addLayout(a1);
    layout->addLayout(a2);
    QHBoxLayout *b1 = new QHBoxLayout;
    QHBoxLayout *b2 = new QHBoxLayout;
    QtMaterialTextField *b1lon = new QtMaterialTextField();
    b1lon->setLabel(QString::fromLocal8Bit("矩形B左上角经度"));
    b1lon->setValidator(lonLimit);
    QtMaterialTextField *b1lat = new QtMaterialTextField();
    b1lat->setLabel(QString::fromLocal8Bit("矩形B左上角纬度"));
    b1lat->setValidator(latLimit);
    QtMaterialTextField *b2lon = new QtMaterialTextField();
    b2lon->setLabel(QString::fromLocal8Bit("矩形B右下角经度"));
    b2lon->setValidator(lonLimit);
    QtMaterialTextField *b2lat = new QtMaterialTextField();
    b2lat->setLabel(QString::fromLocal8Bit("矩形B右下角纬度"));
    b2lat->setValidator(latLimit);
    b1->addWidget(b1lon);
    b1->addWidget(b1lat);
    b2->addWidget(b2lon);
    b2->addWidget(b2lat);
    layout->addLayout(b1);
    layout->addLayout(b2);
    QIntValidator *kLimit = new QIntValidator;
    kLimit->setRange(1, 100);
    QtMaterialTextField *kField = new QtMaterialTextField;
    kField->setLabel(QString::fromLocal8Bit("前 k 个"));
    kField->setValidator(kLimit);
    layout->addWidget(kField);

    // 最下面两个按钮
    QHBoxLayout *buttons = new QHBoxLayout();
    QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
    btnCancel->setForegroundColor(QColor(0xd5, 0x00, 0x00));
    btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnCancel);
    connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
    QtMaterialFlatButton *btnNext = new QtMaterialFlatButton(QString::fromLocal8Bit("下一步"));
    btnNext->setForegroundColor(QColor(0x00, 0x96, 0x88));
    btnNext->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnNext);
    connect(btnNext, &QtMaterialFlatButton::clicked, this, [=](){
        /*emit */rectFrequencyAnalysisWin2(a1lon, a1lat, a2lon, a2lat, b1lon, b1lat, b2lon, b2lat, kField);
    });
    buttons->setAlignment(Qt::AlignRight);
    layout->addLayout(buttons);
    dialog->setWindowLayout(layout);
    dialog->show();
    dialog->showDialog();
}

void Window::rectFrequencyAnalysisWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                               QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                               QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                               QtMaterialTextField * b2lon, QtMaterialTextField * b2lat,
                               QtMaterialTextField *kField) {
    if (a1lon->hasAcceptableInput() && a1lat->hasAcceptableInput() && a2lon->hasAcceptableInput()
        && a2lat->hasAcceptableInput() && b1lon->hasAcceptableInput() && b1lat->hasAcceptableInput()
        && b2lon->hasAcceptableInput() && b2lat->hasAcceptableInput()) {
        float a1longitude = a1lon->text().toFloat();
        float a1latitude = a1lat->text().toFloat();
        float a2longitude = a2lon->text().toFloat();
        float a2latitude = a2lat->text().toFloat();
        float b1longitude = b1lon->text().toFloat();
        float b1latitude = b1lat->text().toFloat();
        float b2longitude = b2lon->text().toFloat();
        float b2latitude = b2lat->text().toFloat();
        int k = kField->text().toInt();
        if ((a1longitude >= b1longitude && a1longitude < b2longitude) || (a2longitude > b1longitude && a2longitude <= b2longitude)) {
            if ((a1latitude <= b1latitude && a1latitude > b2latitude) || (a2latitude < b1latitude && a2latitude >= b2latitude)) {
                qDebug("Invalid input");
                QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
                snackBar->addMessage(QString::fromLocal8Bit("输入的 A 和 B 有重叠。"));
                snackBar->show();
                return;
            }
        }
        if ((b1longitude >= a1longitude && b1longitude < a2longitude) || (b2longitude > a1longitude && b2longitude <= a2longitude)) {
            if ((b1latitude <= a1latitude && b1latitude > a2latitude) || (b2latitude < a1latitude && b2latitude >= a2latitude)) {
                qDebug("Invalid input");
                QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
                snackBar->addMessage(QString::fromLocal8Bit("输入的 A 和 B 有重叠。"));
                snackBar->show();
                return;
            }
        }
        if (a1longitude >= a2longitude || a1latitude <= a2latitude || b1longitude >= b2longitude || b1latitude <= b2latitude) {
            qDebug("Invalid input.");
            QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
            snackBar->addMessage(QString::fromLocal8Bit("矩形左上到右下范围错误。"));
            snackBar->show();
            return;
        }

        dialog->close();

        // Load taxi logs and show progress bar dialog
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        QVBoxLayout *progressLayout = new QVBoxLayout;
        progressLayout->setContentsMargins(20, 20, 20, 20);

        QLabel *title = new QLabel(QString::fromLocal8Bit("正在加载"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        progressLayout->addWidget(title);

        QtMaterialProgress *progressBar = new QtMaterialProgress;
        progressBar->setProgressType(Material::ProgressType::DeterminateProgress);
        progressBar->setValue(0);
        progressBar->setMinimum(0);
        progressBar->setMaximum(10357);
        progressBar->setTextVisible(true);
        progressLayout->addWidget(progressBar);
        dialog->setWindowLayout(progressLayout);
        dialog->show();
        dialog->showDialog();

        // 读轨迹
        QEventLoop loop;
        QFutureWatcher<int> watcher;
        connect(&watcher, &QFutureWatcher<int>::finished, &loop, &QEventLoop::quit);
        for (int i = 1; i <= 10357; ++i) {
            // 立即 connect
            //TrafficBetw
            QFuture<int> future = QtConcurrent::run(std::bind(&RectFrequencyAnalysis::readFileInput, i,
                                                              a1longitude, a1latitude,a2longitude, a2latitude,
                                                              b1longitude, b1latitude, b2longitude, b2latitude));
            watcher.setFuture(future);
            loop.exec();
            progressBar->setValue(i);
        }
        dialog->close();
        delete dialog;

        // 新建窗口
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
        QVBoxLayout *layout = new QVBoxLayout();
        layout->setContentsMargins(20, 20, 20, 20);
        title = new QLabel(QString::fromLocal8Bit("频繁路径分析2"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));
        layout->addWidget(title);

        // 频率统计
        priority_queue<const RoadChain *, vector<const RoadChain *>, RoadChainFreqCmp> heap;
        for (list<RoadChain>::const_iterator b = RectFrequencyAnalysis::roadChain.cbegin(); b != RectFrequencyAnalysis::roadChain.cend(); ++b) {
            if (heap.size() < k) {
                heap.push(&(*b));
            } else if (heap.top()->freq < b->freq) {
                heap.pop();
                heap.push(&(*b));
            }
        }
        if (heap.empty()) {
            qDebug("No path satisfies the given demand.");
            QLabel *emptyLabel = new QLabel(QString::fromLocal8Bit("找不到满足要求的路径。"));
            layout->addWidget(emptyLabel);
        } else {
            QTableWidget *table = new QTableWidget(k, 2);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            QStringList header;
            header << QString::fromLocal8Bit("频率") << QString::fromLocal8Bit("通行路径");
            table->setHorizontalHeaderLabels(header);
            while (!heap.empty()) {
                table->setItem(heap.size() - 1, 0, new QTableWidgetItem(QString::asprintf("%d", heap.top()->freq)));
                QString track;
                for (RoadSegment *b : *(heap.top()->roadList)) {
                    track += QString::asprintf("%s (%f,%f) (%f,%f)", nameTable[b->roadId], b->sourceLon,
                                               b->sourceLat, b->destLon, b->destLat);
                }
                table->setItem(heap.size() - 1, 1, new QTableWidgetItem(track));
                heap.pop();
            }
            table->setMinimumSize(960, 480);
            table->resizeColumnsToContents();
            layout->addWidget(table);
        }

        // 释放资源
        for (RoadChain & del : RectFrequencyAnalysis::roadChain) {
            for (RoadSegment * b : (*del.roadList)) {
                delete b;
            }
            delete del.roadList;
        }

        // 按钮
        QHBoxLayout *buttons = new QHBoxLayout();
        QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("关闭"));
        btnCancel->setForegroundColor(QColor(0xf4, 0x43, 0x36));
        btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
        buttons->addWidget(btnCancel);
        buttons->setAlignment(Qt::AlignRight);
        layout->addLayout(buttons);
        dialog->setWindowLayout(layout);

        // 显示
        dialog->show();
        dialog->showDialog();
    }
}

void Window::on_actionTravelTimeAnalysis_triggered()
{
    dialog = new QtMaterialDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
    //dialog->setWindowModality(Qt::WindowModality::WindowModal);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(20, 20, 20, 20);

    // 以下是对话框内容
    QLabel *title = new QLabel(QString::fromLocal8Bit("通行时间分析"));
    title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));
    layout->addWidget(title);
    QLabel *hint = new QLabel(QString::fromLocal8Bit(
        "给定两个矩形区域A和B，分析在不同的时间段，出租车从A到B的通行时间最短的路径，以及相应的通行时间。 \n轨迹在北纬39.4~41，东经115.4~117之间"));
    layout->addWidget(hint);
    // 输入区域

    QHBoxLayout *a1 = new QHBoxLayout;
    QHBoxLayout *a2 = new QHBoxLayout;
    QtMaterialTextField *a1lon = new QtMaterialTextField();
    a1lon->setLabel(QString::fromLocal8Bit("矩形A左上角经度"));
    QDoubleValidator *lonLimit = new QDoubleValidator;
    lonLimit->setRange(115.4, 117.6);
    lonLimit->setDecimals(5);
    a1lon->setValidator(lonLimit);
    QtMaterialTextField *a1lat = new QtMaterialTextField();
    a1lat->setLabel(QString::fromLocal8Bit("矩形A左上角纬度"));
    QDoubleValidator *latLimit = new QDoubleValidator;
    latLimit->setRange(39.4, 41.1);
    latLimit->setDecimals(5);
    a1lat->setValidator(latLimit);
    QtMaterialTextField *a2lon = new QtMaterialTextField();
    a2lon->setLabel(QString::fromLocal8Bit("矩形A右下角经度"));
    a2lon->setValidator(lonLimit);
    QtMaterialTextField *a2lat = new QtMaterialTextField();
    a2lat->setLabel(QString::fromLocal8Bit("矩形A右下角纬度"));
    a2lat->setValidator(latLimit);
    a1->addWidget(a1lon);
    a1->addWidget(a1lat);
    a2->addWidget(a2lon);
    a2->addWidget(a2lat);
    layout->addLayout(a1);
    layout->addLayout(a2);
    QHBoxLayout *b1 = new QHBoxLayout;
    QHBoxLayout *b2 = new QHBoxLayout;
    QtMaterialTextField *b1lon = new QtMaterialTextField();
    b1lon->setLabel(QString::fromLocal8Bit("矩形B左上角经度"));
    b1lon->setValidator(lonLimit);
    QtMaterialTextField *b1lat = new QtMaterialTextField();
    b1lat->setLabel(QString::fromLocal8Bit("矩形B左上角纬度"));
    b1lat->setValidator(latLimit);
    QtMaterialTextField *b2lon = new QtMaterialTextField();
    b2lon->setLabel(QString::fromLocal8Bit("矩形B右下角经度"));
    b2lon->setValidator(lonLimit);
    QtMaterialTextField *b2lat = new QtMaterialTextField();
    b2lat->setLabel(QString::fromLocal8Bit("矩形B右下角纬度"));
    b2lat->setValidator(latLimit);
    b1->addWidget(b1lon);
    b1->addWidget(b1lat);
    b2->addWidget(b2lon);
    b2->addWidget(b2lat);
    layout->addLayout(b1);
    layout->addLayout(b2);

    QtMaterialTextField *intervalField = new QtMaterialTextField;
    intervalField->setLabel(QString::fromLocal8Bit("间隔的小时数"));
    QIntValidator *hourIntervalLimit = new QIntValidator;
    hourIntervalLimit->setRange(1, 23);
    intervalField->setValidator(hourIntervalLimit);
    layout->addWidget(intervalField);

    /*QHBoxLayout *startLayout = new QHBoxLayout;
    QHBoxLayout *endLayout = new QHBoxLayout;
    QIntValidator *dayLimit = new QIntValidator;
    dayLimit->setRange(2, 8);
    QIntValidator *hourLimit = new QIntValidator;
    hourLimit->setRange(0, 23);
    QIntValidator *minsecLimit = new QIntValidator;
    minsecLimit->setRange(0, 59);
    QtMaterialTextField *startDay = new QtMaterialTextField, *startHour = new QtMaterialTextField,
            *startMinute = new QtMaterialTextField, *startSecond = new QtMaterialTextField;
    startDay->setLabel(QString::fromLocal8Bit("2~8"));
    startDay->setValidator(dayLimit);
    startHour->setLabel(QString::fromLocal8Bit("起始时"));
    startHour->setValidator(hourLimit);
    startMinute->setLabel(QString::fromLocal8Bit("起始分"));
    startMinute->setValidator(minsecLimit);
    startSecond->setLabel(QString::fromLocal8Bit("起始秒"));
    startSecond->setValidator(minsecLimit);
    QtMaterialTextField *endDay = new QtMaterialTextField, *endHour = new QtMaterialTextField,
            *endMinute = new QtMaterialTextField, *endSecond = new QtMaterialTextField;
    endDay->setLabel(QString::fromLocal8Bit("2~8"));
    endHour->setLabel(QString::fromLocal8Bit("结束时"));
    endHour->setValidator(hourLimit);
    endMinute->setLabel(QString::fromLocal8Bit("结束分"));
    endMinute->setValidator(minsecLimit);
    endSecond->setLabel(QString::fromLocal8Bit("结束秒"));
    endSecond->setValidator(minsecLimit);
    QLabel *startHint = new QLabel;
    startHint->setText(QString::fromLocal8Bit("起始时间：2008年2月"));
    QLabel *startDayText = new QLabel;
    startDayText->setText(QString::fromLocal8Bit("日"));
    startLayout->addWidget(startHint);
    startLayout->addWidget(startDay);
    startLayout->addWidget(startDayText);
    startLayout->addWidget(startHour);
    startLayout->addWidget(startMinute);
    startLayout->addWidget(startSecond);
    layout->addLayout(startLayout);
    QLabel *endHint = new QLabel;
    endHint->setText(QString::fromLocal8Bit("结束时间：2008年2月"));
    QLabel *endDayText = new QLabel;
    endDayText->setText(QString::fromLocal8Bit("日"));
    endLayout->addWidget(endHint);
    endLayout->addWidget(endDay);
    endLayout->addWidget(endDayText);
    endLayout->addWidget(endHour);
    endLayout->addWidget(endMinute);
    endLayout->addWidget(endSecond);
    layout->addLayout(endLayout);*/

    // 最下面两个按钮
    QHBoxLayout *buttons = new QHBoxLayout();
    QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("取消"));
    btnCancel->setForegroundColor(QColor(0xd5, 0x00, 0x00));
    btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnCancel);
    connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
    QtMaterialFlatButton *btnAnalyze = new QtMaterialFlatButton(QString::fromLocal8Bit("分析"));
    btnAnalyze->setForegroundColor(QColor(0x00, 0x96, 0x88));
    btnAnalyze->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
    buttons->addWidget(btnAnalyze);
    connect(btnAnalyze, &QtMaterialFlatButton::clicked, this, [=](){
        travelTimeAnalysisWin2(a1lon, a1lat, a2lon, a2lat, b1lon, b1lat, b2lon, b2lat, intervalField->text().toShort());
    });
    buttons->setAlignment(Qt::AlignRight);
    layout->addLayout(buttons);
    dialog->setWindowLayout(layout);
    dialog->show();
    dialog->showDialog();

}

void Window::travelTimeAnalysisWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                            QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                            QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                            QtMaterialTextField * b2lon, QtMaterialTextField * b2lat,
                            short interval) {
// TODO:统计每天通行时间最短的路径及其时间；统计每个小时段通行时间最短的路径及其时间（二选一）


    if (a1lon->hasAcceptableInput() && a1lat->hasAcceptableInput() && a2lon->hasAcceptableInput()
        && a2lat->hasAcceptableInput() && b1lon->hasAcceptableInput() && b1lat->hasAcceptableInput()
        && b2lon->hasAcceptableInput() && b2lat->hasAcceptableInput()) {
        float a1longitude = a1lon->text().toFloat();
        float a1latitude = a1lat->text().toFloat();
        float a2longitude = a2lon->text().toFloat();
        float a2latitude = a2lat->text().toFloat();
        float b1longitude = b1lon->text().toFloat();
        float b1latitude = b1lat->text().toFloat();
        float b2longitude = b2lon->text().toFloat();
        float b2latitude = b2lat->text().toFloat();
        if ((a1longitude >= b1longitude && a1longitude < b2longitude) || (a2longitude > b1longitude && a2longitude <= b2longitude)) {
            if ((a1latitude <= b1latitude && a1latitude > b2latitude) || (a2latitude < b1latitude && a2latitude >= b2latitude)) {
                qDebug("Invalid input");
                QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
                snackBar->addMessage(QString::fromLocal8Bit("输入的 A 和 B 有重叠。"));
                snackBar->show();
                return;
            }
        }
        if ((b1longitude >= a1longitude && b1longitude < a2longitude) || (b2longitude > a1longitude && b2longitude <= a2longitude)) {
            if ((b1latitude <= a1latitude && b1latitude > a2latitude) || (b2latitude < a1latitude && b2latitude >= a2latitude)) {
                qDebug("Invalid input");
                QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
                snackBar->addMessage(QString::fromLocal8Bit("输入的 A 和 B 有重叠。"));
                snackBar->show();
                return;
            }
        }
        if (a1longitude >= a2longitude || a1latitude <= a2latitude || b1longitude >= b2longitude || b1latitude <= b2latitude) {
            qDebug("Invalid input.");
            QtMaterialSnackbar *snackBar = new QtMaterialSnackbar(this);
            snackBar->addMessage(QString::fromLocal8Bit("矩形左上到右下范围错误。"));
            snackBar->show();
            return;
        }

        dialog->close();

        // Load taxi logs and show progress bar dialog
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        QVBoxLayout *progressLayout = new QVBoxLayout;
        progressLayout->setContentsMargins(20, 20, 20, 20);

        QLabel *title = new QLabel(QString::fromLocal8Bit("正在加载"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));//color:rgb(00,150,136);//009688 绿色
        progressLayout->addWidget(title);

        QtMaterialProgress *progressBar = new QtMaterialProgress;
        progressBar->setProgressType(Material::ProgressType::DeterminateProgress);
        progressBar->setValue(0);
        progressBar->setMinimum(0);
        progressBar->setMaximum(10357);
        progressBar->setTextVisible(true);
        progressLayout->addWidget(progressBar);
        dialog->setWindowLayout(progressLayout);
        dialog->show();
        dialog->showDialog();

        TravelTimeAnalysis::fastestRoads = new list<RoadSegment *>*[(int)ceil(24.0 / interval)];
        memset(TravelTimeAnalysis::fastestRoads, 0, sizeof(list<RoadSegment *>*) * ceil(24.0 / interval));
        TravelTimeAnalysis::fastestTimes = new FastestTime[(int)ceil(24.0 / interval)];

        // 读轨迹
        QEventLoop loop;
        QFutureWatcher<int> watcher;
        connect(&watcher, &QFutureWatcher<int>::finished, &loop, &QEventLoop::quit);
        for (int i = 1; i <= 10357; ++i) {
            // 立即 connect
            //TrafficBetw
            QFuture<int> future = QtConcurrent::run(std::bind(&TravelTimeAnalysis::readFileInput, i,
                                                              a1longitude, a1latitude,a2longitude, a2latitude,
                                                              b1longitude, b1latitude, b2longitude, b2latitude,
                                                              interval));
            watcher.setFuture(future);
            loop.exec();
            progressBar->setValue(i);
        }
        dialog->close();
        delete dialog;

        // 新建窗口
        dialog = new QtMaterialDialog(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setStyleSheet(QString::fromLocal8Bit("QLabel{font-family:微软雅黑;}"));
        QVBoxLayout *layout = new QVBoxLayout();
        layout->setContentsMargins(20, 20, 20, 20);
        title = new QLabel(QString::fromLocal8Bit("通行时间分析"));
        title->setStyleSheet(QString::fromLocal8Bit("QLabel{font:bold;font-family:微软雅黑;font:24px;}"));
        layout->addWidget(title);

        QTableWidget *table = new QTableWidget(ceil(24.0 / interval), 4);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        QStringList header;
        header << QString::fromLocal8Bit("时间段") << QString::fromLocal8Bit("最短通行时间") << QString::fromLocal8Bit("出租车编号") << QString::fromLocal8Bit("通行时间最短的路径");
        table->setHorizontalHeaderLabels(header);

        // 填充表格
        for (int i = 0; i < ceil(24.0 / interval); ++i) {
            table->setItem(i, 0, new QTableWidgetItem(QString::asprintf("%d:00~%d:00", i * interval, std::min(24, (i + 1) * interval))));
            if (TravelTimeAnalysis::fastestRoads[i] == nullptr) {
                table->setItem(i, 3, new QTableWidgetItem(QString::fromLocal8Bit("该时间段无车辆通行。")));
                continue;
            }
            table->setItem(i, 1, new QTableWidgetItem(QString::asprintf("%d h %d m %d s", TravelTimeAnalysis::fastestTimes[i].fastestHour, TravelTimeAnalysis::fastestTimes[i].fastestMinute, TravelTimeAnalysis::fastestTimes[i].fastestSecond)));
            table->setItem(i, 2, new QTableWidgetItem(QString::asprintf("%d", TravelTimeAnalysis::fastestTimes[i].taxiNo)));
            QString shortestPath;
            for (RoadSegment * p : *TravelTimeAnalysis::fastestRoads[i]) {
                shortestPath += QString::asprintf("%s (%.7f,%.7f) (%.7f,%.7f)\n", nameTable[p->roadId], p->sourceLon, p->sourceLat, p->destLon, p->destLat);
            }
            table->setItem(i, 3, new QTableWidgetItem(shortestPath));

            // 释放资源
            for (RoadSegment *p : *TravelTimeAnalysis::fastestRoads[i]) {
                delete p;
            }
            delete TravelTimeAnalysis::fastestRoads[i];
        }
        delete[] TravelTimeAnalysis::fastestRoads;
        delete[] TravelTimeAnalysis::fastestTimes;
        table->setMinimumSize(960, 480);
        table->resizeColumnsToContents();
        table->resizeRowsToContents();
        layout->addWidget(table);

        // 按钮
        QHBoxLayout *buttons = new QHBoxLayout();
        QtMaterialFlatButton *btnCancel = new QtMaterialFlatButton(QString::fromLocal8Bit("关闭"));
        btnCancel->setForegroundColor(QColor(0xf4, 0x43, 0x36));
        btnCancel->setStyleSheet(QString::fromLocal8Bit("QPushButton{font:bold;font-family:微软雅黑;}"));
        connect(btnCancel, &QtMaterialFlatButton::clicked, this, &Window::cancel);
        buttons->addWidget(btnCancel);
        buttons->setAlignment(Qt::AlignRight);
        layout->addLayout(buttons);
        dialog->setWindowLayout(layout);

        // 显示
        dialog->show();
        dialog->showDialog();
    }
}
