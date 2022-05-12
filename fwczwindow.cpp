#include "fwczwindow.h"
#include "ui_fwczwindow.h"
#include <QtWebEngineWidgets>
#include<QLineEdit>
#include<QMessageBox>
#include<QDebug>
#include<QByteArray>
#include<QString>
fwczWindow::fwczWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::fwczWindow)
{
    ui->setupUi(this);
//    按键触发事件
    connect(ui->pushButton, &QPushButton::clicked, this, [ = ]()
    {
//        读取输入数据
        float ch1 = ui->lineEditlon1->text().toFloat();
        float ch2 = ui->lineEditlat1->text().toFloat();
        float ch3 = ui->lineEditlon2->text().toFloat();
        float ch4 = ui->lineEditlat2->text().toFloat();
        float ch5 = ui->lineEditday1->text().toFloat();
        float ch6 = ui->lineEditday2->text().toFloat();
        float ch7 = ui->lineEdithou1->text().toFloat();
        float ch8 = ui->lineEdithou2->text().toFloat();
        float ch9 = ui->lineEditmin1->text().toFloat();
        float ch10 = ui->lineEditmin2->text().toFloat();
        float ch11 = ui->lineEditsec1->text().toFloat();
        float ch12 = ui->lineEditsec2->text().toFloat();
        if(ch1 <= ch3 && ch2 >= ch4)
        {
            if(ch5 < ch6 && ch6 <= 8 && ch5 >= 2)//判断日期
            {
                if(ch8 < 24 && ch7 >= 0 && ch7 < 24 && ch8 >= 0)
                {
                    if( ch10 < 60 && ch9 >= 0 && ch9 < 60 && ch10 >= 0)
                    {
                        if(ch12 < 60 && ch11 >= 0 && ch11 < 60 && ch12 >= 0)
                        {
                            chaxun(ch1, ch2, ch3, ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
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
                            chaxun(ch1, ch2, ch3, ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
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
                            chaxun(ch1, ch2, ch3, ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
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
                            chaxun(ch1, ch2, ch3, ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12);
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
            QMessageBox::warning(this, QString::fromLocal8Bit("错误"), QString::fromLocal8Bit("经纬度有误，请重新输入。"));
        }
    });
}

fwczWindow::~fwczWindow()
{
    delete ui;
}
void fwczWindow::chaxun(float lon1, float lat1, float lon2, float lat2,
                        float day1, float day2, float hou1, float hou2, float min1, float min2, float sec1, float sec2)
{
    QDir dir(TAXI_LOG_PATH);
    int num = 0;
    //获取文件夹中所有后缀名为“.txt”的文件，并转为QFileInfo保存到fileList中
    QFileInfoList fileList = dir.entryInfoList(QStringList() << "*.txt");
    //遍历文件夹
    for(auto fileInfo : fileList)
    {
        QFile file(fileInfo.filePath());
//        以只读方式打开
        bool io = file.open(QFile::ReadOnly);
//        判断文件是否被打开
        if(io == false)
        {
            QMessageBox::warning(this, "error!", "file error");
            return;
        }
        QTextStream ts(&file);
//        遍历文件
        while (!ts.atEnd())
        {
            QString array;
            array = ts.readLine();
            int i = 0;
            float car = 0;
//            读取车辆编号
            while (array.at(i).toLatin1() != ',')
            {
                car = car + array.at(i).toLatin1() - '0';
                car = car * 10;
                ++i;
            }
            car = car / 10;
            i += 10;
//            读取日期、时间
            float day = array.at(i).toLatin1() - '0';
            float hour = (array.at(i + 2).toLatin1() - '0') * 10 + array.at(i + 3).toLatin1() - '0';
            float minute = (array.at(i + 5).toLatin1() - '0') * 10 + array.at(i + 6).toLatin1() - '0';
            float second = (array.at(i + 8).toLatin1() - '0') * 10 + array.at(i + 9).toLatin1() - '0';
            i += 11;
            char log[20];
            char lat[20];
            int j = 0;
//读取经纬度
            while (array.at(i).toLatin1() != ',')
            {
                log[j++] = array.at(i++).toLatin1();
            }
            log[j] = 0;
            float lo = atof(log);
            ++i;
            j = 0;
            while (i < array.size())
            {
                lat[j++] = array.at(i++).toLatin1();
            }
            lat[j] = 0;
            float la = atof(lat);
//            判断是否在查找范围内
            if(day > day1 && day < day2)
            {
                if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                {
                    num += 1;
                    break;
                }
            }
            else if(day == day1 && day1 != day2)
            {
                if(hour > hou1 )
                {
                    if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                    {
                        num += 1;
                        break;
                    }
                }
                else if(hour == hou1)
                {
                    if(minute > min1)
                    {
                        if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                        {
                            num += 1;
                            break;
                        }
                    }
                    else if(minute == min1 )
                    {
                        if(second > sec1 )
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                }
            }
            else if(day == day2 && day1 != day2)
            {
                if(hour < hou2)
                {
                    if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                    {
                        num += 1;
                        break;
                    }
                }
                else if(hour == hou2)
                {
                    if(minute < min2)
                    {
                        if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                        {
                            num += 1;
                            break;
                        }
                    }
                    else if(minute == min2 )
                    {
                        if(second < sec2 )
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                }
            }
            else if(day1 == day2)
            {
                if(hour > hou1 && hour < hou2)
                {
                    if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                    {
                        num += 1;
                        break;
                    }
                }
                else if(hour == hou1 && hou1 != hou2)
                {
                    if(minute > min1)
                    {
                        if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                        {
                            num += 1;
                            break;
                        }
                    }
                    else if(minute == min1 )
                    {
                        if(second > sec1 )
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                }
                else if(hour == hou2 && hou1 != hou2)
                {
                    if(minute < min2)
                    {
                        if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                        {
                            num += 1;
                            break;
                        }
                    }
                    else if(minute == min2 )
                    {
                        if(second < sec2 )
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                }
                else if(hou1 == hou2)
                {
                    if(minute > min1 && minute < min2)
                    {
                        if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                        {
                            num += 1;
                            break;
                        }
                    }
                    else if(minute == min1 && min1 != min2)
                    {
                        if(second > sec1 )
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                    else if(minute == min2 && min1 != min2)
                    {
                        if(second < sec2 )
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                    else if (min1 == min2)
                    {
                        if(sec1 < second && second < sec2)
                        {
                            if(lo >= lon1 && lo <= lon2 && la >= lat2 && la <= lat1)
                            {
                                num += 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
//    输出结果
    QString jg = QString::fromLocal8Bit("区域内的出租车有 %1 辆").arg(num);
    QMessageBox::information(this, QString::fromLocal8Bit("结果"), jg);

}
