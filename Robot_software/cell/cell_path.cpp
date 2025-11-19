#include "cell_path.h"
#include "ui_cell_path.h"
#include <QtMath>

Cell_path::Cell_path(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Cell_path)
{
    ui->setupUi(this);
    initGraphPath();
    ui->verticalLayout->addWidget(graphContainer);
}

void Cell_path::initGraphPath() {
    graphPath = new Q3DScatter();
    graphContainer = QWidget::createWindowContainer(graphPath);
    QScatterDataProxy *proxy = new QScatterDataProxy(); //数据代理
    pathSeries = new QScatter3DSeries(proxy); //创建序列
    pathSeries->setItemLabelFormat("@xLabel @yLabel @zLabel");
    pathSeries->setMeshSmooth(true);
    graphPath->addSeries(pathSeries);
////    QVBoxLayout* vPathLayout = new QVBoxLayout();

////    vPathLayout->addWidget(createWindowContainer(graphPath));

////    if (ui->pathwidget->layout() != NULL){
////        delete ui->pathwidget->layout();
////    }

////    ui->pathwidget->setLayout(vPathLayout);
//    //创建坐标轴

    graphPath->axisX()->setTitleVisible(true);
    graphPath->axisX()->setRange(-75,200);

    graphPath->axisY()->setTitleVisible(true);
    graphPath->axisY()->setRange(0,50);

    graphPath->axisZ()->setTitleVisible(true);
    graphPath->axisZ()->setRange(-75,125);

    graphPath->activeTheme()->setLabelBackgroundEnabled(false);
    graphPath->activeTheme()->setGridEnabled(1);
    graphPath->activeTheme()->setLabelBackgroundEnabled(0);
    graphPath->activeTheme()->setBackgroundEnabled(0);

    pathSeries->setMesh(QAbstract3DSeries::MeshSphere);  //数据点为圆球
    pathSeries->setItemSize(0.2); //取值范围0~1 ，自动放缩因子

    int N = 131;
    int itemCount = N;
    dataArray = new QScatterDataArray();
    dataArray->resize(itemCount); //41*41个点
    ptrToDataArray = &dataArray->first();

    float x,y,z;
    x = 0;
    y = 0;
    z = 0;

    for (int i = 0; i < 25; i++) {
        ptrToDataArray->setPosition(QVector3D(x,z,y));
        ptrToDataArray++;
        x += 5;
    }
    int index = 0;
    for (int i = 25; i < 65; i++) {
        ptrToDataArray->setPosition(QVector3D(x,z,y));
        ptrToDataArray++;
        x = 125 + 50 * qSin(index * M_PI_4 * 0.1);
        y = 50 - 50 * qCos(index * M_PI_4 * 0.1);
        index++;
    }
    for (int i = 65; i < 90; i++) {
        ptrToDataArray->setPosition(QVector3D(x,z,y));
        ptrToDataArray++;
        x -= 5;
    }
    for (int i = 90; i < N; i++) {
        ptrToDataArray->setPosition(QVector3D(x,z,y));
        ptrToDataArray++;
        x = 50 * qSin(index * M_PI_4 * 0.1);
        y = 50 - 50 * qCos(index * M_PI_4 * 0.1);
        index++;
    }
    pathSeries->dataProxy()->resetArray(dataArray);
}
Cell_path::~Cell_path()
{
    delete ui;
}
