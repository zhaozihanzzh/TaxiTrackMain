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

#include "components/qtmaterialdialog.h"
#include "components/qtmaterialflatbutton.h"
#include "components/qtmaterialtextfield.h"
#include "components/qtmaterialtabs.h"
#include "components/qtmaterialprogress.h"

#include "TrafficBetweenTwoRect.hpp"
#include "SingleRectTraffic.hpp"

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
    QLabel *hint = new QLabel(QString::fromLocal8Bit("用户指定两个矩形区域，统计在不同的时间段，往来这两个区域之间的车流量的变化。\n轨迹在北纬39.4~41.1，东经115.4~117.6之间"));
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
    // DEBUG:
    a1lon->setText("116.35");
    a1lat->setText("39.91");
    a2lon->setText("116.4");
    a2lat->setText("39.8");
    b1lon->setText("116.45");
    b1lat->setText("39.9");
    b2lon->setText("116.5");
    b2lat->setText("39.8");
    trafficBetweenTwoRectWin2(a1lon, a1lat, a2lon, a2lat, b1lon, b1lat, b2lon, b2lat);

}

void Window::trafficBetweenTwoRectWin2(QtMaterialTextField * a1lon, QtMaterialTextField * a1lat,
                                       QtMaterialTextField * a2lon, QtMaterialTextField * a2lat,
                                       QtMaterialTextField * b1lon, QtMaterialTextField * b1lat,
                                       QtMaterialTextField * b2lon, QtMaterialTextField * b2lat)//(float a1longitude, float a1latitude, float a2longitude,
                                       //float a2latitude, float b1longitude,
                                       //float b1latitude, float b2longitude, float b2latitude) {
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
        if ((a1longitude > b1longitude && a1longitude < b2longitude) || (a2longitude > b1longitude && a2longitude < b2longitude)) {
            if ((a1latitude < b1latitude && a1latitude > b2latitude) || (a2latitude < b1latitude && a2latitude > b2latitude)) {
                qDebug("Invalid input");
                return;
            }
        }
        if (a1longitude >= a2longitude || a1latitude <= a2latitude || b1longitude >= b2longitude || b1latitude <= b2latitude) {
            qDebug("Invalid input.");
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
    QLabel *hint = new QLabel(QString::fromLocal8Bit("用户指定一个矩形区域，统计往来该矩形区域和其他区域的车流量随时间的变化。\n轨迹在北纬39.4~41.1，东经115.4~117.6之间"));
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
