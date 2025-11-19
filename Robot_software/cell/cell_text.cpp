#include "cell_text.h"
#include "ui_cell_text.h"

#include <QApplication>
#include <QFileDialog>
#include <QDebug>
#include <QString>
#include <ActiveQt/QAxObject>
#include <QVector>
#include <QFile>
#include <QTextCodec>
#include <QTextStream>
#include <QtCharts>
#include <QSplineSeries>
#include <algorithm>


#define preHgt 49.0          //(管道外径(200) - 2 * 壁厚(6)) / 2 - 支撑点高度(40)
#define preAgl 1.028         //cos(preAgl) = preHgt / 臂长(95)
#define range 32767

QStringList Cell_text::datalist_1;
QStringList Cell_text::datalist_2;
QStringList Cell_text::datalist_3;
QStringList Cell_text::datalist_4;
QStringList Cell_text::datalist_5;
QStringList Cell_text::datalist_6;
QStringList Cell_text::datalist_7;
QStringList Cell_text::datalist_8;
QStringList Cell_text::datalist_9;
QStringList Cell_text::datalist_10;
QStringList Cell_text::datalist_11;
QStringList Cell_text::datalist_12;
QStringList Cell_text::datalist_13;
QStringList Cell_text::datalist_14;
QStringList Cell_text::datalist_15;
QStringList Cell_text::datalist_16;
QStringList Cell_text::datalist_17;
QStringList Cell_text::datalist_18;
QStringList Cell_text::datalist_19;
QStringList Cell_text::datalist_20;

QVector<double> Cell_text::vec_s;
QVector<double> Cell_text::vec_1, Cell_text::vec_2, Cell_text::vec_3, Cell_text::vec_4;
QVector<double> Cell_text::vec_5, Cell_text::vec_6, Cell_text::vec_7, Cell_text::vec_8;
QVector<double> Cell_text::vec_9, Cell_text::vec_10, Cell_text::vec_11, Cell_text::vec_12;
QVector<double> Cell_text::vec_13, Cell_text::vec_14, Cell_text::vec_15, Cell_text::vec_16;
QVector<double> Cell_text::offset_1, Cell_text::offset_2, Cell_text::offset_3, Cell_text::offset_4;
QVector<double> Cell_text::offset_5, Cell_text::offset_6, Cell_text::offset_7, Cell_text::offset_8;
QVector<double> Cell_text::offset_9, Cell_text::offset_10, Cell_text::offset_11, Cell_text::offset_12;
QVector<double> Cell_text::offset_13, Cell_text::offset_14, Cell_text::offset_15, Cell_text::offset_16;


Cell_text::Cell_text(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Cell_text) {
    ui->setupUi(this);
    ui->tableView->setModel(&m_model);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_model.setHorizontalHeaderLabels(QStringList{"序号","距离","X轴","Y轴","Z轴",
                                                  "测量点1","测量点2","测量点3","测量点4",
                                                  "测量点5","测量点6","测量点7","测量点8"});
    connect(ui->imputbtn, &QPushButton::clicked, this, &Cell_text::imputData);
    connect(ui->dealbtn, &QPushButton::clicked, this, &Cell_text::dealData);
 #if 1
    QList<QStandardItem*> items0;
    items0.append(new QStandardItem("0"));
    items0.append(new QStandardItem("0"));
    m_model.appendRow(items0);




 #endif
}

Cell_text::~Cell_text() {
    delete ui;
}

void Cell_text::imputData()
{
    QString path = QFileDialog::getOpenFileName(this,"打开文件","D:\\Data");
    QFile file(path);
    //设置编码格式，设置打开方式只读，以stream方式读取
    QTextCodec * codec = QTextCodec::codecForName("gbk");
    QTextCodec::setCodecForLocale(codec);
    file.open(QIODevice::ReadOnly);
    //信息存入data中
    QTextStream data(&file);
    QString row;
    QString chk;
    QString temp;
    int j;
    datalist_1.clear();
    datalist_2.clear();
    datalist_3.clear();
    datalist_4.clear();
    datalist_5.clear();
    datalist_6.clear();
    datalist_7.clear();
    datalist_8.clear();
    datalist_9.clear();
    datalist_10.clear();
    datalist_11.clear();
    datalist_12.clear();
    datalist_13.clear();
    datalist_14.clear();
    datalist_15.clear();
    datalist_16.clear();
    datalist_17.clear();
    //读取各行各列数据，写入不同的QStringlist
    while (!data.atEnd()) {                                 //没读取到data的末尾换行符时循环继续
        row = data.readLine();                             //读取一行字符串
        int lie = 0;
        for (int i = 0; i < row.length(); i++) {                 //逐个检测字符
            chk = row.mid(i,1);                            //mid函数从第i个字符取1个字符，0就是第一个，1是第二个
            if (!(chk == " ")) {                           //不是空格则为一列信息
                j = i;
                while (!((chk == " ") || (chk == ""))) {    //继续挨个读取字符直至读到空格或null
                    i++;
                    chk = row.mid(i, 1);
                }
                lie += 1;
                if (lie == 1) {
                    temp = row.mid(j, i-j);                 //从j取i-j个字符存入第一个表格
                    datalist_1.append(temp);
                }
                if (lie == 2) {
                    temp = row.mid(j, i-j);
                    datalist_2.append(temp);
                }
                if (lie == 3) {
                    temp = row.mid(j, i-j);
                    datalist_3.append(temp);
                }
                if (lie == 4) {
                    temp = row.mid(j, i-j);
                    datalist_4.append(temp);
                }
                if (lie == 5) {
                    temp = row.mid(j, i-j);
                    datalist_5.append(temp);
                }
                if (lie == 6) {
                    temp = row.mid(j, i-j);
                    datalist_6.append(temp);
                }
                if (lie == 7) {
                    temp = row.mid(j, i-j);
                    datalist_7.append(temp);
                }
                if (lie == 8) {
                    temp = row.mid(j, i-j);
                    datalist_8.append(temp);
                }
                if (lie == 9) {
                    temp = row.mid(j, i-j);
                    datalist_9.append(temp);
                }
                if (lie == 10) {
                    temp = row.mid(j, i-j);
                    datalist_10.append(temp);
                }
                if (lie == 11) {
                    temp = row.mid(j, i-j);
                    datalist_11.append(temp);
                }
                if (lie == 12) {
                    temp = row.mid(j, i-j);
                    datalist_12.append(temp);
                }
                if (lie == 13) {
                    temp = row.mid(j, i-j);
                    datalist_13.append(temp);
                }
                if (lie == 14) {
                    temp = row.mid(j, i-j);
                    datalist_14.append(temp);
                }
                if (lie == 15) {
                    temp = row.mid(j, i-j);
                    datalist_15.append(temp);
                }
                if (lie == 16) {
                    temp = row.mid(j, i-j);
                    datalist_16.append(temp);
                }
                if (lie == 17) {
                    temp = row.mid(j, i-j);
                    datalist_17.append(temp);
                }
                if (lie == 18) {
                    temp = row.mid(j, i-j);
                    datalist_18.append(temp);
                }
                if (lie == 19) {
                    temp = row.mid(j, i-j);
                    datalist_19.append(temp);
                }
                if (lie == 20) {
                    temp = row.mid(j, i-j);
                    datalist_20.append(temp);
                }
            }
            if (lie > 20)
                break;
        }
    }
    int n = datalist_20.count();
//    qDebug()<<datalist_16.at(0)<<datalist_16.at(1)<<datalist_16.at(n - 1);
//    qDebug()<<datalist_17.at(0)<<datalist_17.at(1)<<datalist_17.at(n - 1);
//    qDebug()<<datalist_20.at(0)<<datalist_20.at(1)<<datalist_20.at(n - 1);

    for (int i = 0; i < n; i++) {
        temp = datalist_20.at(i);
        vec_s.push_back(temp.toDouble());
        int s_size = vec_s.size();
        if (s_size > 2 && vec_s[vec_s.size() - 1] == vec_s[vec_s.size() - 2]) {
            vec_s.pop_back();
            temp = datalist_1.at(i);
            temp = datalist_2.at(i);
            temp = datalist_3.at(i);
            temp = datalist_4.at(i);
            temp = datalist_5.at(i);
            temp = datalist_6.at(i);
            temp = datalist_7.at(i);
            temp = datalist_8.at(i);
            temp = datalist_9.at(i);
            temp = datalist_10.at(i);
            temp = datalist_11.at(i);
            temp = datalist_12.at(i);
            temp = datalist_13.at(i);
            temp = datalist_14.at(i);
            temp = datalist_15.at(i);
            temp = datalist_16.at(i);
        } else {
            temp = datalist_1.at(i);
            vec_1.push_back(temp.toDouble());

            temp = datalist_2.at(i);
            vec_2.push_back(temp.toDouble());

            temp = datalist_3.at(i);
            vec_3.push_back(temp.toDouble());

            temp = datalist_4.at(i);
            vec_4.push_back(temp.toDouble());

            temp = datalist_5.at(i);
            vec_5.push_back(temp.toDouble());

            temp = datalist_6.at(i);
            vec_6.push_back(temp.toDouble());

            temp = datalist_7.at(i);
            vec_7.push_back(temp.toDouble());

            temp = datalist_8.at(i);
            vec_8.push_back(temp.toDouble());

            temp = datalist_9.at(i);
            vec_9.push_back(temp.toDouble());

            temp = datalist_10.at(i);
            vec_10.push_back(temp.toDouble());

            temp = datalist_11.at(i);
            vec_11.push_back(temp.toDouble());

            temp = datalist_12.at(i);
            vec_12.push_back(temp.toDouble());

            temp = datalist_13.at(i);
            vec_13.push_back(temp.toDouble());

            temp = datalist_14.at(i);
            vec_14.push_back(temp.toDouble());

            temp = datalist_15.at(i);
            vec_15.push_back(temp.toDouble());

            temp = datalist_16.at(i);
            vec_16.push_back(temp.toDouble());
        }
    }
    vec_s.erase(vec_s.begin(), vec_s.begin() + 1);
    vec_1.erase(vec_1.begin(), vec_1.begin() + 1);
    vec_2.erase(vec_2.begin(), vec_2.begin() + 1);
    vec_3.erase(vec_3.begin(), vec_3.begin() + 1);
    vec_4.erase(vec_4.begin(), vec_4.begin() + 1);
    vec_5.erase(vec_5.begin(), vec_5.begin() + 1);
    vec_6.erase(vec_6.begin(), vec_6.begin() + 1);
    vec_7.erase(vec_7.begin(), vec_7.begin() + 1);
    vec_8.erase(vec_8.begin(), vec_8.begin() + 1);
    vec_9.erase(vec_9.begin(), vec_9.begin() + 1);
    vec_10.erase(vec_10.begin(), vec_10.begin() + 1);
    vec_11.erase(vec_11.begin(), vec_11.begin() + 1);
    vec_12.erase(vec_12.begin(), vec_12.begin() + 1);
    vec_13.erase(vec_13.begin(), vec_13.begin() + 1);
    vec_14.erase(vec_14.begin(), vec_14.begin() + 1);
    vec_15.erase(vec_15.begin(), vec_15.begin() + 1);
    vec_16.erase(vec_16.begin(), vec_16.begin() + 1);

//    for (int i = 0; i < vec_s.size(); i++) {
//        qDebug() << vec_s[i];
//    }

//    qDebug() << vec_s.size() << vec_1.size() << vec_2.size() << vec_3.size();
//    QString strData;

//        //首先我们需要创建一个文件选择对话框
//        QString curPash =QDir::currentPath(); //获取当前路径
//        QString dlgTitle="选择检测数据文件";
//        //xls和xlsx格式的文件都可以，xlsx兼容xls，注意每一种类型后面要加两个分号
//        QString filter="表格文件(*.xls *.xlsx);;xls文件(*.xls);;xlsx文件(*.xlsx);;所有文件(*.*)";
//        //创建文件选择对话框
//        QStringList fileList = QFileDialog::getOpenFileNames(this,dlgTitle,curPash,filter);
//        if(fileList.count()<1)
//            return;
//        for(int i = 0;i<fileList.count();i++)
//        {
//            //保存文件地址
//            strData = fileList.at(i);
//        }
//        //连接Excel控件
//        QAxObject excel("Excel.Application");
//        //不显示任何警告信息
//        excel.setProperty("Visible",false);
//        //获取工作簿集合
//        QAxObject *workbooks = excel.querySubObject("WorkBooks");
//        workbooks->dynamicCall("Open (const QString&)",str);
//        //获取活动工作簿
//        QAxObject *workbook = excel.querySubObject("ActiveWorkBook");
//        //获取工作表集合的工作表1，即sheet1
//        QAxObject *worksheet = workbook->querySubObject("Sheets(int)",1);
//        QAxObject *range; //获取cell的值
//        QString strVal="hull";
//        QStringList header;
//        //设置初始表格行列都为0
//        ui->tableWidget->setRowCount(0); //设置行数为0
//        ui->tableWidget->setColumnCount(0); //设置列数为0

//        int count =0;
//        for(int i = 1;i<row;i++)
//        {
//            //注意setRowCount里面的函数不是追加，而是总数，很多人最开始都把这个函数以为是总数，造成程序经常崩溃
//            ui->tableWidget->setRowCount(ui->tableWidget->rowCount()+1);
//            for(int j = 1;j<column;j++)
//            {
//                if(i == 1)
//                {
//                    ui->tableWidget->setColumnCount(ui->tableWidget->columnCount()+1);
//                    range = worksheet->querySubObject("Cells(int,int)",i,j); //获取cell的值
//                    strVal = range->dynamicCall("Value2()").toString();
//                    header<<strVal;
//                    //设置表格头
//                }
//                else
//                {
//                    probar->setValue(++count);
//                    range = worksheet->querySubObject("Cells(int,int)",i,j); //获取cell的值
//                    strVal = range->dynamicCall("Value2()").toString();
//                    ui->tableWidget->setItem(i-2,j-1,new QTableWidgetItem(strVal));
//                }
//            }
//            if(i == 1)
//            {
//                ui->tableWidget->setHorizontalHeaderLabels(header);
//            }
//        }
//        ui->tableWidget->setRowCount(ui->tableWidget->rowCount()-1);
//        }
//    }

}

void Cell_text::dealData() {
    QVector<double> vec2_1(vec_1);
    QVector<double> vec2_2(vec_2);
    QVector<double> vec2_3(vec_3);
    QVector<double> vec2_4(vec_4);
    QVector<double> vec2_5(vec_5);
    QVector<double> vec2_6(vec_6);
    QVector<double> vec2_7(vec_7);
    QVector<double> vec2_8(vec_8);
    QVector<double> vec2_9(vec_9);
    QVector<double> vec2_10(vec_10);
    QVector<double> vec2_11(vec_11);
    QVector<double> vec2_12(vec_12);
    QVector<double> vec2_13(vec_13);
    QVector<double> vec2_14(vec_14);
    QVector<double> vec2_15(vec_15);
    QVector<double> vec2_16(vec_16);

    double e1 = angleInitialValue(vec2_1);
    double e2 = angleInitialValue(vec2_2);
    double e3 = angleInitialValue(vec2_3);
    double e4 = angleInitialValue(vec2_4);
    double e5 = angleInitialValue(vec2_5);
    double e6 = angleInitialValue(vec2_6);
    double e7 = angleInitialValue(vec2_7);
    double e8 = angleInitialValue(vec2_8);
    double e9 = angleInitialValue(vec2_9);
    double e10 = angleInitialValue(vec2_10);
    double e11 = angleInitialValue(vec2_11);
    double e12 = angleInitialValue(vec2_12);
    double e13 = angleInitialValue(vec2_13);
    double e14 = angleInitialValue(vec2_14);
    double e15 = angleInitialValue(vec2_15);
    double e16 = angleInitialValue(vec2_16);
//    qDebug() << e1 << e2 << e3;
//    qDebug() << vec_s.size() << vec_1.size() << vec_2.size() << vec_3.size();
//    qDebug()<<e1<<e2<<e3<<e4<<e15<<e16;

    calculateOffset(vec_1, offset_1, e1);
    calculateOffset(vec_2, offset_2, e2);
    calculateOffset(vec_3, offset_3, e3);
    calculateOffset(vec_4, offset_4, e4);
    calculateOffset(vec_5, offset_5, e5);
    calculateOffset(vec_6, offset_6, e6);
    calculateOffset(vec_7, offset_7, e7);
    calculateOffset(vec_8, offset_8, e8);
    calculateOffset(vec_9, offset_9, e9);
    calculateOffset(vec_10, offset_10, e10);
    calculateOffset(vec_11, offset_11, e11);
    calculateOffset(vec_12, offset_12, e12);
    calculateOffset(vec_13, offset_13, e13);
    calculateOffset(vec_14, offset_14, e14);
    calculateOffset(vec_15, offset_15, e15);
    calculateOffset(vec_16, offset_16, e16);

    double offset =  9.9;
    for (int i = 0; i < vec_s.size(); i++) {
        if (qAbs(offset_1[i]) < offset) {
            offset_1[i] = 0.0;
        }
        if (qAbs(offset_2[i]) < offset) {
            offset_2[i] = 0.0;
        }
        if (qAbs(offset_3[i]) < offset) {
            offset_3[i] = 0.0;
        }
        if (qAbs(offset_4[i]) < offset) {
            offset_4[i] = 0.0;
        }
        if (qAbs(offset_5[i]) < offset) {
            offset_5[i] = 0.0;
        }
        if (qAbs(offset_6[i]) < offset) {
            offset_6[i] = 0.0;
        }
        if (qAbs(offset_7[i]) < offset) {
            offset_7[i] = 0.0;
        }
        if (qAbs(offset_8[i]) < offset) {
            offset_8[i] = 0.0;
        }
        if (qAbs(offset_9[i]) < offset) {
            offset_9[i] = 0.0;
        }
        if (qAbs(offset_10[i]) < offset) {
            offset_10[i] = 0.0;
        }
        if (qAbs(offset_11[i]) < offset) {
            offset_11[i] = 0.0;
        }
        if (qAbs(offset_12[i]) < offset) {
            offset_12[i] = 0.0;
        }
        if (qAbs(offset_13[i]) < offset) {
            offset_13[i] = 0.0;
        }
        if (qAbs(offset_14[i]) < offset) {
            offset_14[i] = 0.0;
        }
        if (qAbs(offset_15[i]) < offset) {
            offset_15[i] = 0.0;
        }
        if (qAbs(offset_16[i]) < offset) {
            offset_16[i] = 0.0;
        }
    }
    float twoPhase = 2 * phase;
    float threePhase = 3 * phase;
    adjustData(vec_s, offset_1, phase);
    adjustData(vec_s, offset_2, phase);
    adjustData(vec_s, offset_3, phase);
    adjustData(vec_s, offset_4, phase);
    adjustData(vec_s, offset_5, threePhase);
    adjustData(vec_s, offset_6, threePhase);
    adjustData(vec_s, offset_7, threePhase);
    adjustData(vec_s, offset_8, threePhase);
    adjustData(vec_s, offset_9, twoPhase);
    adjustData(vec_s, offset_10, twoPhase);
    adjustData(vec_s, offset_11, twoPhase);
    adjustData(vec_s, offset_12, twoPhase);


//    qDebug() << offset_16[0] << offset_16[1];

}

void Cell_text::calculateOffset(QVector<double>& vec, QVector<double>& offset, double preVal) {
    double temp;
    for (int i = 0; i < vec.size(); i++) {
        if ((vec[i] - preVal) >= 0) {
            temp = ((((vec[i] - preVal) / range) * 4.096) / 3.3) * 2 * M_PI;
            offset.push_back((-1) * preHgt * (1 - cos(temp) + tan(preAgl) * sin(temp)));
        } else {
            temp = ((((preVal - vec[i]) / range) * 4.096) / 3.3) * 2 * M_PI;
            offset.push_back(preHgt * (cos(temp) + tan(preAgl) * sin(temp) - 1));
        }
    }
}

void Cell_text::adjustData(QVector<double>& vec_s, QVector<double>& offset, float phase) {
    for (int i = 0; i < offset.size(); i++) {
        if (vec_s[i] >= phase) {
            std::reverse(offset.begin(), offset.begin() + i);
            std::reverse(offset.begin() + i, offset.end());
            std::reverse(offset.begin(), offset.end());
            break;
        }
    }
}

double Cell_text::angleInitialValue(QVector<double>& vec) {
    int gap = vec.size();
    while (gap > 1) {
        //每次对gap折半操作
        gap = gap / 2;
        //单趟排序
        for (int i = 0; i < vec.size() - gap; ++i) {
            int index = i;
            int tem = vec[index + gap];
            while (index >= 0) {
                if (tem < vec[index]) {
                    vec[index + gap] = vec[index];
                    index -= gap;
                } else {
                    break;
                }
            }
            vec[index + gap] = tem;
        }
    }
    int mid = vec.size() / 2;
    int m = 5;
    double sum = 0.0;
    for (int i = mid; i < mid + m; i++) {
        sum += vec[i];
    }
    double preVal = sum / m;
    return preVal;
}

