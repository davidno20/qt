#include "cell_3d.h"
#include "ui_cell_3d.h"
#include "cell_text.h"
#include "math.h"
#include <QtMath>
#include <QRadialGradient>
#include <QDebug>
#include <QVector>

#define rad 100
#define eighth 0.1

Cell_3d::Cell_3d(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Cell_3d)
{
    ui->setupUi(this);

    connect(ui->pushButton_4, &QPushButton::clicked, this, &Cell_3d::pipeline3DVisualisation);



}
void Cell_3d::on_btnOk_clicked() {
    pipeLength = ui->lineEditLength->text().toInt();
    pipeStart = ui->lineEditStart->text().toInt();
    pipeEnd = ui->lineEditEnd->text().toInt();
    for (int i = 0; i < Cell_text::vec_s.size(); i++) {
        if (Cell_text::vec_s[i] >= pipeStart) {
            pipeStartIndex = i;
            break;
        }
    }
    for (int i = 0; i < Cell_text::vec_s.size(); i++) {
        if (Cell_text::vec_s[i] > pipeEnd) {
            pipeEndIndex = i - 1;
            break;
        }
    }
}

void Cell_3d::deal3DData() {
    dataSize = Cell_text::vec_s.size();
    for (int i = 0; i < dataSize; i++) {
        data_1.push_back(rad + Cell_text::offset_7[i]);
        data_2.push_back(rad + Cell_text::offset_14[i]);
        data_3.push_back(rad + Cell_text::offset_10[i]);
        data_4.push_back(rad + Cell_text::offset_3[i]);
        data_5.push_back(rad + Cell_text::offset_6[i]);
        data_6.push_back(rad + Cell_text::offset_13[i]);
        data_7.push_back(rad + Cell_text::offset_9[i]);
        data_8.push_back(rad + Cell_text::offset_2[i]);
        data_9.push_back(rad + Cell_text::offset_5[i]);
        data_10.push_back(rad + Cell_text::offset_16[i]);
        data_11.push_back(rad + Cell_text::offset_12[i]);
        data_12.push_back(rad + Cell_text::offset_1[i]);
        data_13.push_back(rad + Cell_text::offset_8[i]);
        data_14.push_back(rad + Cell_text::offset_15[i]);
        data_15.push_back(rad + Cell_text::offset_11[i]);
        data_16.push_back(rad + Cell_text::offset_4[i]);
        data_s.push_back(Cell_text::vec_s[i]);
        data_rad.push_back(rad);
    }
}

void Cell_3d::pipeline3DVisualisation() {
    deal3DData();
    groupBox = new Q3DSurface;
    groupBox->axisX()->setTitle("X轴");
    groupBox->axisY()->setTitle("Y轴");
    groupBox->axisZ()->setTitle("Z轴");
    groupBox->axisX()->setRange(-150,150);
    groupBox->axisY()->setRange(-150,150);
    groupBox->axisZ()->setRange(pipeStart,pipeEnd);
//    groupBox->axisX()->setLabelFormat("");
//    groupBox->axisY()->setLabelFormat("");
//    groupBox->axisZ()->setLabelFormat("");
    groupBox->activeTheme()->setGridEnabled(0);
    groupBox->activeTheme()->setLabelBackgroundEnabled(0);
    groupBox->activeTheme()->setBackgroundEnabled(0);

    groupBox->setHorizontalAspectRatio(1);
    groupBox->setAspectRatio(1);

    //将三维图与数据进行绑定
    QSurfaceDataProxy *proxy = new QSurfaceDataProxy;
    series = new QSurface3DSeries(proxy);
    series->setDrawMode(QSurface3DSeries::DrawSurface);

    groupBox->addSeries(series);
    //将三维图在组中显示，布局如果需要的话，在添加一个 #include <QBoxLayout>
    QVBoxLayout* vLayout = new QVBoxLayout();
    vLayout->addWidget(createWindowContainer(groupBox));

    if (ui->dddwidget->layout() != NULL){
        delete ui->dddwidget->layout();
    }

    ui->dddwidget->setLayout(vLayout);
    dataArray = new QSurfaceDataArray;

    len = pipeEndIndex - pipeStartIndex + 1;
    dataArray->reserve(len);

    qDebug() << len;
    for (int i = pipeStartIndex; i <= pipeEndIndex; i++) {
       qDebug() << data_1[i];
    }

    int count = 0;
    fitPartSurface(data_1, data_2, data_16, data_s, count);
    fitPartSurface(data_2, data_3, data_1, data_s, count);
    fitPartSurface(data_3, data_4, data_2, data_s, count);
    fitPartSurface(data_4, data_5, data_3, data_s, count);
    fitPartSurface(data_5, data_6, data_4, data_s, count);
    fitPartSurface(data_6, data_7, data_5, data_s, count);
    fitPartSurface(data_7, data_8, data_6, data_s, count);
    fitPartSurface(data_8, data_9, data_7, data_s, count);
    fitPartSurface(data_9, data_10, data_8, data_s, count);
    fitPartSurface(data_10, data_11, data_9, data_s, count);
    fitPartSurface(data_11, data_12, data_10, data_s, count);
    fitPartSurface(data_12, data_13, data_11, data_s, count);
    fitPartSurface(data_13, data_14, data_12, data_s, count);
    fitPartSurface(data_14, data_15, data_13, data_s, count);
    fitPartSurface(data_15, data_16, data_14, data_s, count);
    fitPartSurface(data_16, data_1, data_15, data_s, count);
    fitPartSurface(data_1, data_2, data_16, data_s, count);

//    int index_1;
//    float x, y, z;
//    for (int i = 0; i < 80; i++) {
//         QSurfaceDataRow *newRow_N = new QSurfaceDataRow(len);
//         index_1 = 0;
//         for(int j = pipeStartIndex; j <= pipeEndIndex; j++) {
//             x = data_rad[j] * qCos(count * 0.125 * M_PI_4);
//             y = data_rad[j] * qSin(count * 0.125 * M_PI_4);
//             z = data_s[j];
//             (*newRow_N)[index_1++].setPosition(QVector3D(x,y,z));
//         }
//         count++;
//         *dataArray << newRow_N;
//    }

    series->dataProxy()->resetArray(dataArray);

}
//void Cell_3d::siLinearInterpolation(QVector<double>& data_a, QVector<double>& data_b, QVector<double>& data_res, int size) {
//    for (int i = 0; i < size; i++) {
//        data_res[i] = 0.7f * data_a[i] + 0.3f * data_b[i];
//    }
//}
//void Cell_3d::siLinearInterpolation_2(QVector<double>& data_a, QVector<double>& data_b, QVector<double>& data_res, int size) {
//    for (int i = 0; i < size; i++) {
//        data_res[i] = 0.3f * data_a[i] + 0.7f * data_b[i];
//    }
//}
void Cell_3d::fitPartSurface(QVector<double> &data, QVector<double> &dataLeft, QVector<double> &dataRight, QVector<double> &data_s, int& count) {
    float x, y, z;
    QVector<double> dataLeft_1;
    QVector<double> dataLeft_2;
    QVector<double> dataRight_1;
    QVector<double> dataRight_2;

    for (int i = 0; i < Cell_text::vec_s.size(); i++) {
            dataLeft_2.push_back(data[i] * 0.6f + dataLeft[i] * 0.4f);
            dataLeft_1.push_back(data[i] * 0.8f + dataLeft[i] * 0.2f);
            dataRight_1.push_back(data[i] * 0.8f + dataRight[i] * 0.2f);
            dataRight_2.push_back(data[i] * 0.6f + dataRight[i] * 0.4f);
    }
    QSurfaceDataRow *newRow1 = new QSurfaceDataRow(len);
    int index = 0;
    for(int i = pipeStartIndex; i <= pipeEndIndex; i++) {
        x = dataRight_2[i] * qCos(count * eighth * M_PI_4);
        y = dataRight_2[i] * qSin(count * eighth * M_PI_4);
        z = data_s[i];
        (*newRow1)[index++].setPosition(QVector3D(x,y,z));
    }
    count++;
    *dataArray << newRow1;

    QSurfaceDataRow *newRow2 = new QSurfaceDataRow(len);
    index = 0;
    for(int i = pipeStartIndex; i <= pipeEndIndex; i++) {
        x = dataRight_1[i] * qCos(count * eighth * M_PI_4);
        y = dataRight_1[i] * qSin(count * eighth * M_PI_4);
        z = data_s[i];
        (*newRow2)[index++].setPosition(QVector3D(x,y,z));
    }
    count++;
    *dataArray << newRow2;

    QSurfaceDataRow *newRow3 = new QSurfaceDataRow(len);
    index = 0;
    for(int i = pipeStartIndex; i <= pipeEndIndex; i++) {
        x = data[i] * qCos(count * eighth * M_PI_4);
        y = data[i] * qSin(count * eighth * M_PI_4);
        z = data_s[i];
        (*newRow3)[index++].setPosition(QVector3D(x,y,z));
    }
    count++;
    *dataArray << newRow3;

    QSurfaceDataRow *newRow4 = new QSurfaceDataRow(len);
    index = 0;
    for(int i = pipeStartIndex; i <= pipeEndIndex; i++) {
        x = dataLeft_1[i] * qCos(count * eighth * M_PI_4);
        y = dataLeft_1[i] * qSin(count * eighth * M_PI_4);
        z = data_s[i];
        (*newRow4)[index++].setPosition(QVector3D(x,y,z));
    }
    count++;
    *dataArray << newRow4;

    QSurfaceDataRow *newRow5 = new QSurfaceDataRow(len);
    index = 0;
    for(int i = pipeStartIndex; i <= pipeEndIndex; i++) {
        x = dataLeft_2[i] * qCos(count * eighth * M_PI_4);
        y = dataLeft_2[i] * qSin(count * eighth * M_PI_4);
        z = data_s[i];
        (*newRow5)[index++].setPosition(QVector3D(x,y,z));
    }
    count++;
    *dataArray << newRow5;

}


Cell_3d::~Cell_3d()
{
    delete ui;
}

//void Cell_3d::on_pushButton_clicked()
//{
//    //首先我们需要创建一个文件选择对话框
//    QString curPash =QDir::currentPath(); //获取当前路径
//    QString dlgTitle="选择检测数据文件";
//    //xls和xlsx格式的文件都可以，xlsx兼容xls，注意每一种类型后面要加两个分号
//    QString filter="表格文件(*.xls *.xlsx);;xls文件(*.xls);;xlsx文件(*.xlsx);;所有文件(*.*)";
//    //创建文件选择对话框
//    QStringList fileList = QFileDialog::getOpenFileNames(this,dlgTitle,curPash,filter);
//        if(fileList.count()<1)
//        return;
//}

