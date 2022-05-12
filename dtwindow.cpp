#include "dtwindow.h"
#include "ui_dtwindow.h"
#include "Convert.h"
#include "PointCollector.h"
#include <QtWebEngineWidgets>
#include <QLineEdit>
#include <QMessageBox>
#include <QDebug>
#include <QByteArray>
#include <QString>
#include <QWebChannel>
#include <QTextCodec>
#include <string>
dtWindow::dtWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::dtWindow),
    collector(nullptr)
{
    ui->setupUi(this);
    //加载网页
    ui->widget->load(QUrl::fromLocalFile("D:/QtDS/taxitrack/map1.html"));
    ui->lineEdit->setPlaceholderText("taxi code");
//    按键
    connect(ui->pushButton, &QPushButton::clicked, this, [ = ]()
    {
        QString che;
        //读取文本框输入字符
        che = ui->lineEdit->text();
        // 判断输入是否合法(是否为0-10357之间的数)
        float ch = che.toFloat();
        int cb = che.toInt();
        if(ch >= 0 && ch <= 10357 && ch == cb)
        {
            // 进入读取文件绘制轨迹程序
            loadFinished(ch);
        }
        else
        {
//            报错

            QString war = QString::fromLocal8Bit("非法输入，请重试");
            QMessageBox::warning(this, QString::fromLocal8Bit("错误!"), war);
        }
    });
}

dtWindow::~dtWindow()
{
    delete ui;
}
void dtWindow::loadFinished(float d)
{
//    清除所有坐标点
    GeoConvert convertor;
    QString cle = QString("cleanpoint()");
    ui->widget->page()->runJavaScript(cle);
//    导入文件
    QFileInfoList fileList;
    QDir dir(TAXI_LOG_PATH);

    if(d != 0)
    {
        // 获取文件夹中名为“d.txt”的文件，并转为QFileInfo保存到fileList中
        QString wj = QString("%1.txt").arg(d);
        fileList = dir.entryInfoList(QStringList() << wj);
    }
    else
    {
        if (collector != nullptr)   // 以前已经加载过了，数据还保存在内存里，此时直接读取
        {
            ui->widget->page()->runJavaScript("showAllTrack()");
            return;
        }
        //加载所有轨迹文件
        fileList = dir.entryInfoList(QStringList() << "*.txt");
        QWebChannel *webChannel = new QWebChannel();
        collector = new PointCollector(ui->widget->page());
        webChannel->registerObject("collector", collector);
        ui->widget->page()->setWebChannel(webChannel);
    }
    // 遍历文件夹中的文件
    for(auto fileInfo : fileList)
    {
        QFile file(fileInfo.filePath());
        bool io = file.open(QFile::ReadOnly);
        // 判断文件是否被打开
        if(io == false)
        {
            QMessageBox::warning(this, "error!", "file error");
            return;
        }
        QTextStream ts(&file);
//        遍历文件
        double convertedLon, convertedLat;
        while (!ts.atEnd())
        {

            const std::string &array = ts.readLine().toStdString();
            int i = 0;
            // 跳过出租车编号和时间
            while (array.at(i) != ',')
            {
                ++i;
            }

            i += 10;
            i += 11;
            char log[20];
            char lat[20];
            int j = 0;
//            获取经纬度
            while (array.at(i) != ',')
            {
                log[j++] = array.at(i++);
            }
            log[j] = 0;
            ++i;
            j = 0;
            while (i < array.size())
            {
                lat[j++] = array.at(i++);
            }
            lat[j] = 0;

            float longitude, latitude;
            sscanf(log, "%f", &longitude);
            sscanf(lat, "%f", &latitude);
            // 坐标转换（由gps坐标转为百度坐标）
            convertor.WGS84ToBD09(longitude, latitude, convertedLon, convertedLat);
            // 经纬度判断，筛选出北京市内的坐标
            if (convertedLon < 115.7 || convertedLon > 117.4 || convertedLat < 39.4 || convertedLat > 41.6)
            {
                continue;
            }
            // 向地图中添加坐标
            if (d != 0)
            {
                ui->widget->page()->runJavaScript(QString::asprintf("addPointInCollection(%f, %f)", convertedLon, convertedLat));
            }
            else
            {
                collector->addPoint(convertedLon, convertedLat);
            }
        }
        file.close();
    }
    // 显示轨迹
    if (d != 0)
    {
        ui->widget->page()->runJavaScript("showCollection()");
        // 以下读取 TaxiRoadMatch
        QFile pathFile(QString("%1/taxi%2.txt").arg(TAXI_MATCH_PATH).arg(d));
        if (!pathFile.open(QFile::ReadOnly))
        {
            QMessageBox::warning(this, "error!", "file error");
            return;
        }
        // 文件过大时，本身轨迹点已经很紧凑，不需要再连线了
        if (pathFile.size() > 2 * 1024 * 1024) {
            pathFile.close();
            return;
        }
        QTextStream ts(&pathFile);
        while (!ts.atEnd()) {
            const std::string& buffer = ts.readLine().toStdString();
            int i = 20, j = 0;
            char number[20];
            // 先读取候选点，判断是否在矩形中
            while (buffer[i] != ',') {
                i++;
                //number[j++] = array[i++].toLatin1();
            }
            //number[j] = 0;
            //float candidateLon;
            //sscanf(number, "%f", &candidateLon);
            // 我们不打开以上注释，不读取候选点；下面同理
            ++i; j = 0;
            while (buffer[i] != ' ') { // 候选点纬度
                i++;
                //number[j++] = array[i++].toLatin1();
            }
            //number[j] = 0;
            //float candidateLat;
            //sscanf(number, "%f", &candidateLat);

            ++i; j = 0;
            while (buffer[i] != ',') { // 起点经度
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float sourceLon;
            sscanf(number, "%f", &sourceLon);

            ++i; j = 0;// 起点纬度
            while (buffer[i] != ' ') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float sourceLat;
            sscanf(number, "%f", &sourceLat);

            ++i; j = 0;
            while (buffer[i] != ',') { // 终点经度
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float destLon;
            sscanf(number, "%f", &destLon);

            ++i; j = 0;// 终点纬度
            while (buffer[i] != ' ') {
                number[j++] = buffer[i++];
            }
            number[j] = 0;
            float destLat;
            sscanf(number, "%f", &destLat);
            double convertedSourceLon, convertedSourceLat, convertedDestLon, convertedDestLat, convertedCandidateLon, convertedCandidateLat;
            convertor.WGS84ToBD09(sourceLon, sourceLat, convertedSourceLon, convertedSourceLat);
            convertor.WGS84ToBD09(destLon, destLat, convertedDestLon, convertedDestLat);
            ui->widget->page()->runJavaScript(QString::asprintf("addline(%f, %f, %f, %f)", convertedSourceLon, convertedSourceLat, convertedDestLon, convertedDestLat));
            // 结束
        }
        pathFile.close();
        ui->widget->page()->runJavaScript("showTrack()");
    }
    else
    {
        ui->widget->page()->runJavaScript("showAllTrack()");
    }

}
