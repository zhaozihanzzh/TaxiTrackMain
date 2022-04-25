#include "mainwindow.h"

#include <QApplication> // 所有的 qt 类都有一个以其名字命名的头文件
#include <QWebEngineView>
#include <QtWebChannel/QtWebChannel>
#include <cstring>

#include "components/lib/qtmaterialtheme.h"
#include "components/lib/qtmaterialstyle.h"

const char *TAXI_LOG_PATH = "D:/QtDS/taxi_log_2008_by_id";
const char *TAXI_MATCH_PATH = "D:/QtDS/TaxiRoadMatch";
char** nameTable;

int main(int argc, char *argv[]) // c/c++ 入口点
{
    // 初始化路名表
    nameTable = new char*[19000]; // 不小于路的 id 数，如果更换了地图，需要修改
    memset(nameTable, 0, sizeof(char *) * 19000);

    QApplication App(argc, argv); // 这个对象管理的是 Application 层面的资源
    //Window window;
    MainWindow w;
    w.show();
    //QWebEngineView *webview = new QWebEngineView();
    //qDebug(QDir::currentPath().toStdString().c_str());
    //webview->
    //webview->load(QUrl("qrc:/baidumap/index.html"));
    //webview->setWindowTitle(QString::fromLocal8Bit("中文："));

    //webview->show();
    //window.show(); // 让 widget 可视
    QtMaterialTheme *theme = new QtMaterialTheme();
    theme->setColor("hover", QColor::fromRgb(0x00, 0x00, 0x00)); // 点击的颜色
    theme->setColor("primary", QColor::fromRgb(0x00, 0x96, 0x88)); // Tab
    theme->setColor("opqtxt", QColor::fromRgb(0xFA, 0xFA, 0xFA)); // Tab 文字颜色
    QtMaterialStyle::instance().setTheme(theme);
    return App.exec(); // 让 QApplication 进入事件循环。qt 程序运行时，事件送到应用的 widget 里
}
