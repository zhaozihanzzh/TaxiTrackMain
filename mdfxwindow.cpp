#include "mdfxwindow.h"
#include "ui_mdfxwindow.h"
#include <QtWebEngineWidgets>
#include<QLineEdit>
#include<QMessageBox>
#include<QDebug>
#include<QByteArray>
#include<QString>
#include <QTableWidget>
#include <QTableWidgetItem>
#include<QByteArray>
#include<QStandardItemModel>
mdfxWindow::mdfxWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::mdfxWindow)
{
    ui->setupUi(this);
    //    按键触发事件
    ui->lineEdit->setPlaceholderText(QString::fromLocal8Bit("必须大于0.1"));
    connect(ui->pushButton, &QPushButton::clicked, this, [ = ]()
    {
//        读取输入数据
        float ch4 = ui->lineEdit->text().toFloat();
        float ch5 = ui->lineEditday1->text().toFloat();
        float ch6 = ui->lineEditday2->text().toFloat();
        float ch7 = ui->lineEdithou1->text().toFloat();
        float ch8 = ui->lineEdithou2->text().toFloat();
        float ch9 = ui->lineEditmin1->text().toFloat();
        float ch10 = ui->lineEditmin2->text().toFloat();
        float ch11 = ui->lineEditsec1->text().toFloat();
        float ch12 = ui->lineEditsec2->text().toFloat();

        if(ch4 >= 0.1 )
        {
            if(ch5 < ch6 && ch6 <= 8 && ch5 >= 2)//判断日期
            {
                if(ch8 < 24 && ch7 >= 0 && ch7 < 24 && ch8 >= 0)
                {
                    if( ch10 < 60 && ch9 >= 0 && ch9 < 60 && ch10 >= 0)
                    {
                        if(ch12 < 60 && ch11 >= 0 && ch11 < 60 && ch12 >= 0)
                        {
                            chaxun( ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
                        }
                        else
                        {
                            //            报错
                            QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("秒有误，请重新输入。"));
                        }
                    }
                    else
                    {
                        //            报错
                        QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("分钟有误，请重新输入。"));
                    }
                }
                else
                {
                    //            报错
                    QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("小时有误，请重新输入。"));
                }

            }
            else if(ch5 == ch6 && ch6 <= 8 && ch5 >= 2)
            {
                if(ch7 < ch8 && ch8 < 24 && ch7 >= 0)//日期相同，比较小时
                {
                    if( ch10 < 60 && ch9 >= 0 && ch9 < 60 && ch10 >= 0)
                    {
                        if(ch12 < 60 && ch11 >= 0 && ch11 < 60 && ch12 >= 0)
                        {
                            chaxun( ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
                        }
                        else
                        {
                            //            报错
                            QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("秒有误，请重新输入。"));
                        }
                    }
                    else
                    {
                        //            报错
                        QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("分钟有误，请重新输入。"));
                    }
                }
                else if(ch7 == ch8 && ch8 < 24 && ch7 >= 0)
                {
                    if(ch9 < ch10 && ch10 < 60 && ch9 >= 0)//小时相同，比较分钟
                    {
                        if(ch12 < 60 && ch11 >= 0 && ch11 < 60 && ch12 >= 0)
                        {
                            chaxun( ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
                        }
                        else
                        {
                            //            报错
                            QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("秒有误，请重新输入。"));
                        }
                    }
                    else if(ch9 == ch10 && ch10 < 60 && ch9 >= 0)
                    {
                        if(ch11 < ch12 && ch12 < 60 && ch11 >= 0)//分钟相同，比较秒
                        {
                            chaxun( ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
                        }
                        else
                        {
                            //            报错
                            QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("秒有误，请重新输入。"));
                        }
                    }
                    else
                    {
                        //            报错
                        QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("分钟有误，请重新输入。"));
                    }
                }
                else
                {
                    //            报错
                    QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("小时有误，请重新输入。"));
                }
            }
            else
            {
                //            报错
                QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("日期有误，请重新输入。"));
            }
        }
        else
        {
//            报错
            QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("网格大小有误，请重新输入。"));
        }
    });
}

mdfxWindow::~mdfxWindow()
{
    delete ui;
}
void mdfxWindow::chaxun(float wg, float day1, float day2, float hou1, float hou2, float min1, float min2, float sec1, float sec2)
{
//    导入文件
    QDir dir(TAXI_LOG_PATH);
    int shuju[27][22] = {0};
    //获取file文件夹中所有后缀名为“.txt”的文件，并转为QFileInfo保存到fileList中
    QFileInfoList fileList = dir.entryInfoList(QStringList() << "*.txt");
    //遍历文件夹
    for(auto fileInfo : fileList)
    {

        QFile file(fileInfo.filePath());
        bool io = file.open(QFile::ReadOnly);
        if(io == false)
        {
            QMessageBox::warning(this, "error!", "file error");
            return;
        }
        int a = 0;
        int b = 0;
        QTextStream ts(&file);
//        遍历文件
        while (!ts.atEnd())
        {
            QString array;
            array = ts.readLine();
            int i = 0;
            float car = 0;
//            读取出租车编号
            while (array.at(i).toLatin1() != ',')
            {
                car = car + array.at(i).toLatin1() - '0';
                car = car * 10;
                ++i;
            }
            i += 10;
//            读取日期和时间
            float day = array.at(i).toLatin1() - '0';
            float hour = (array.at(i + 2).toLatin1() - '0') * 10 + array.at(i + 3).toLatin1() - '0';
            float minute = (array.at(i + 5).toLatin1() - '0') * 10 + array.at(i + 6).toLatin1() - '0';
            float second = (array.at(i + 8).toLatin1() - '0') * 10 + array.at(i + 9).toLatin1() - '0';
            i += 11;
            char log[20];
            char lat[20];
            int j = 0;
//            读取经度
            while (array.at(i).toLatin1() != ',')
            {
                log[j++] = array.at(i++).toLatin1();
            }
            log[j] = 0;
            float lo = atof(log);
            ++i;
            j = 0;
//            读取纬度
            while (i < array.size())
            {
                lat[j++] = array.at(i++).toLatin1();
            }
            lat[j] = 0;
            float la = atof(lat);
//            判断日期和时间是否在范围内
            if(day > day1 && day < day2)
            {
                if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                {
                    while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                    {
                        a += 1;
                    }
                    while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                    {
                        b += 1;
                    }
                }
            }
            else if(day == day1 && day1 != day2)
            {

                if(hour > hou1 )
                {
                    if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                    {
                        while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                        {
                            a += 1;
                        }
                        while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                        {
                            b += 1;
                        }
                    }
                }
                else if(hour == hou1)
                {
                    if(minute > min1)
                    {
                        if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                        {
                            while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                            {
                                a += 1;
                            }
                            while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                            {
                                b += 1;
                            }
                        }
                    }
                    else if(minute == min1 )
                    {
                        if(second > sec1 )
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else
                    {
                        a = b = -1;
                    }
                }
                else
                {
                    a = b = -1;
                }
            }
            else if(day == day2 && day1 != day2)
            {
                if(hour < hou2)
                {
                    if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                    {
                        while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                        {
                            a += 1;
                        }
                        while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                        {
                            b += 1;
                        }
                    }
                }
                else if(hour == hou2)
                {
                    if(minute < min2)
                    {
                        if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                        {
                            while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                            {
                                a += 1;
                            }
                            while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                            {
                                b += 1;
                            }
                        }

                    }
                    else if(minute == min2 )
                    {
                        if(second < sec2 )
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else
                    {
                        a = b = -1;
                    }
                }
                else
                {
                    a = b = -1;
                }
            }
            else if(day1 == day2)
            {
                if(hour > hou1 && hour < hou2)
                {
                    if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                    {
                        while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                        {
                            a += 1;
                        }
                        while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                        {
                            b += 1;
                        }
                    }
                }
                else if(hour == hou1 && hou1 != hou2)
                {
                    if(minute > min1)
                    {
                        if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                        {
                            while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                            {
                                a += 1;
                            }
                            while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                            {
                                b += 1;
                            }
                        }
                    }
                    else if(minute == min1 )
                    {
                        if(second > sec1 )
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else
                    {
                        a = b = -1;
                    }
                }
                else if(hour == hou2 && hou1 != hou2)
                {
                    if(minute < min2)
                    {
                        if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                        {
                            while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                            {
                                a += 1;
                            }
                            while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                            {
                                b += 1;
                            }
                        }

                    }
                    else if(minute == min2 )
                    {
                        if(second < sec2 )
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else
                    {
                        a = b = -1;
                    }
                }
                else if(hou1 == hou2)
                {
                    if(minute > min1 && minute < min2)
                    {
                        if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                        {
                            while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                            {
                                a += 1;
                            }
                            while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                            {
                                b += 1;
                            }
                        }
                    }
                    else if(minute == min1 && min1 != min2)
                    {
                        if(second > sec1 )
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else if(minute == min2 && min1 != min2)
                    {
                        if(second < sec2 )
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else if (min1 == min2)
                    {
                        if(sec1 < second && second < sec2)
                        {
                            if(lo >= 115.7  && lo <= 117.4 && la >= 39.4 && la <= 41.6)
                            {
                                while(lo < 115.7 + a * wg || lo > 115.7 + (a + 1)*wg)
                                {
                                    a += 1;
                                }
                                while(la < 39.4 + b * wg || la > 39.4 + (b + 1)*wg)
                                {
                                    b += 1;
                                }
                            }
                        }
                        else
                        {
                            a = b = -1;
                        }
                    }
                    else
                    {
                        a = b = -1;
                    }
                }
                else
                {
                    a = b = -1;
                }
            }
            else
            {
                a = b = -1;
            }
//            计算在该区域中出租车轨迹的数量
            if(a >= 0 && b >= 0)
            {
                shuju[a][b] += 1;
            }
            a = b = 0;
        }
        file.close();
    }

//    输出最终结果
    int x, y;
    int zsa, zsb;
    zsa = (int)(1.7 / wg);
    zsb = (int)(2.2 / wg);
    QTableWidget *tableWidget = new QTableWidget(zsb, zsa);
    //设置表格标题
    tableWidget->setWindowTitle(QString::fromLocal8Bit("车辆密度（经度和纬度）"));
    tableWidget->resize(350, 200);
    //设置行标题和列标题
    QStringList header;
    for(x = 0; x <= zsa; x++)
    {
        float qian = 115.7 + x * wg;
        float hou = 115.7 + (x + 1) * wg;
        QString qx = QString::fromLocal8Bit("%1~%2").arg(qian).arg(hou);
        char *t;
        QByteArray ta = qx.toLatin1();
        t = ta.data();
        header = header << t ;
    }
    tableWidget->setHorizontalHeaderLabels(header);

    QStringList headerlie;
    for(y = 0; y <= zsb; y++)
    {
        float qian = 39.4 + y  * wg;
        float hou = 39.4 + (y + 1) * wg;
        QString qx = QString::fromLocal8Bit("%1~%2").arg(qian).arg(hou);
        char *t;
        QByteArray ta = qx.toLatin1();
        t = ta.data();
//        qDebug(t);
        headerlie = headerlie << t;
    }
    tableWidget->setVerticalHeaderLabels(headerlie);
//    填入数据
    for(x = 0; x <= zsa ; x++)
    {
        for(y = 0; y <= zsb; y++)
        {
            char xy[20];
            itoa(shuju[x ][y], xy, 10);
            tableWidget->setItem(y, x, new QTableWidgetItem(xy));
        }
    }
//    输出表格
    tableWidget->show();

}
