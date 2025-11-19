#include "cell_2d.h"
#include "ui_cell_2d.h"
#include "cell_text.h"
#include <QApplication>
#include <QDebug>
#include <QString>
#include <ActiveQt/QAxObject>
#include <QFileDialog>
#include <QFile>
#include <QTextCodec>
#include <QTextStream>
#include <QtCharts>
#include <QSplineSeries>
#include <QChartView>
#include "math.h"


Cell_2d::Cell_2d(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Cell_2d)
{
    ui->setupUi(this);
    connect(ui->ddbtn, &QPushButton::clicked, this, &Cell_2d::pipeline2DVisualisation);
}

void Cell_2d::pipeline2DVisualisation() {
    QChart* chart = new QChart();
    QSplineSeries *series_1 = new QSplineSeries;
    QSplineSeries *series_2 = new QSplineSeries;
    QSplineSeries *series_3 = new QSplineSeries;
    QSplineSeries *series_4 = new QSplineSeries;
    QSplineSeries *series_5 = new QSplineSeries;
    QSplineSeries *series_6 = new QSplineSeries;
    QSplineSeries *series_7 = new QSplineSeries;
    QSplineSeries *series_8 = new QSplineSeries;
    QSplineSeries *series_9 = new QSplineSeries;
    QSplineSeries *series_10 = new QSplineSeries;
    QSplineSeries *series_11 = new QSplineSeries;
    QSplineSeries *series_12 = new QSplineSeries;
    QSplineSeries *series_13 = new QSplineSeries;
    QSplineSeries *series_14 = new QSplineSeries;
    QSplineSeries *series_15 = new QSplineSeries;
    QSplineSeries *series_16 = new QSplineSeries;


    for(int i = 0; i < Cell_text::vec_s.size(); i++) { //相位差 128
        series_1->append(Cell_text::vec_s[i], Cell_text::offset_7[i]+25.0);
        series_2->append(Cell_text::vec_s[i], Cell_text::offset_14[i]+75.0);
        series_3->append(Cell_text::vec_s[i], Cell_text::offset_10[i] + 125.0);
        series_4->append(Cell_text::vec_s[i], Cell_text::offset_3[i] + 175.0);
        series_5->append(Cell_text::vec_s[i], Cell_text::offset_6[i] + 225.0);
        series_6->append(Cell_text::vec_s[i], Cell_text::offset_13[i] + 275.0);
        series_7->append(Cell_text::vec_s[i], Cell_text::offset_9[i] + 325.0);
        series_8->append(Cell_text::vec_s[i], Cell_text::offset_2[i] + 375.0);
        series_9->append(Cell_text::vec_s[i], Cell_text::offset_5[i] + 425.0);
        series_10->append(Cell_text::vec_s[i], Cell_text::offset_16[i] + 475.0);
        series_11->append(Cell_text::vec_s[i], Cell_text::offset_12[i] + 525.0);
        series_12->append(Cell_text::vec_s[i], Cell_text::offset_1[i] + 575.0);
        series_13->append(Cell_text::vec_s[i], Cell_text::offset_8[i] + 625.0);
        series_14->append(Cell_text::vec_s[i], Cell_text::offset_15[i] + 675.0);
        series_15->append(Cell_text::vec_s[i], Cell_text::offset_11[i] + 725.0);
        series_16->append(Cell_text::vec_s[i], Cell_text::offset_4[i] + 775.0);
    }

    QPen pen(QColor(0,0,0));
    pen.setWidth(2);
    series_1->setPen(pen);
    series_2->setPen(pen);
    series_3->setPen(pen);
    series_4->setPen(pen);
    series_5->setPen(pen);
    series_6->setPen(pen);
    series_7->setPen(pen);
    series_8->setPen(pen);
    series_9->setPen(pen);
    series_10->setPen(pen);
    series_11->setPen(pen);
    series_12->setPen(pen);
    series_13->setPen(pen);
    series_14->setPen(pen);
    series_15->setPen(pen);
    series_16->setPen(pen);

    chart->addSeries(series_1);
    chart->addSeries(series_2);
    chart->addSeries(series_3);
    chart->addSeries(series_4);
    chart->addSeries(series_5);
    chart->addSeries(series_6);
    chart->addSeries(series_7);
    chart->addSeries(series_8);
    chart->addSeries(series_9);
    chart->addSeries(series_10);
    chart->addSeries(series_11);
    chart->addSeries(series_12);
    chart->addSeries(series_13);
    chart->addSeries(series_14);
    chart->addSeries(series_15);
    chart->addSeries(series_16);

    chart->createDefaultAxes();
    chart->setTitle("管道二维图");

    chart->axes().at(1)->gridVisibleChanged(0);
    chart->axes().at(0)->gridVisibleChanged(0);
    chart->axes().at(1)->labelsVisibleChanged(0);
    chart->axes().at(1)->lineVisibleChanged(0);
    chart->axes().at(0)->setTitleText("单位/mm");
    chart->legend()->hide();

    ui->graphicsView->setChart(chart);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);



//    ChartView *chartView = new ChartView(chart);        //使用自定义ChartView
//    chartView->setChart(chart);
//    chartView->setRenderHint(QPainter::Antialiasing);

////    ui->graphicsView->setChart(chartView);
////    this->takeCentralWidget();
////    this->setCentralWidget(chartView);
//    chartView->show();
}
void Cell_2d::mousePressEvent(QMouseEvent *event) {
    qDebug() <<"鼠标按下了";


}

Cell_2d::~Cell_2d()
{
    delete ui;
}



