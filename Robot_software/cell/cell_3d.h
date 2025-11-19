#ifndef CELL_3D_H
#define CELL_3D_H

#include <QWidget>
#include <QtDataVisualization>
#include <QSurface>
#include <QBoxLayout>
#include <QAbstract3DGraph>
using namespace QtDataVisualization;

namespace Ui {
class Cell_3d;
}

class Cell_3d : public QWidget
{
    Q_OBJECT

public:
    explicit Cell_3d(QWidget *parent = nullptr);
    ~Cell_3d();
    QSurface3DSeries *series;
    Q3DSurface *groupBox;
    QSurfaceDataArray *dataArray;
    int dataSize;
    int len;
    int pipeLength;
    int pipeStart;
    int pipeEnd;
    int pipeStartIndex;
    int pipeEndIndex;

    QVector<double> data_rad;
    QVector<double> data_1;
    QVector<double> data_2;
    QVector<double> data_3;
    QVector<double> data_4;
    QVector<double> data_5;
    QVector<double> data_6;
    QVector<double> data_7;
    QVector<double> data_8;
    QVector<double> data_9;
    QVector<double> data_10;
    QVector<double> data_11;
    QVector<double> data_12;
    QVector<double> data_13;
    QVector<double> data_14;
    QVector<double> data_15;
    QVector<double> data_16;
    QVector<double> data_s;


public:
    void siLinearInterpolation(QVector<double>& data_a, QVector<double>& data_b, QVector<double>& data_res, int size);
    void siLinearInterpolation_2(QVector<double>& data_a, QVector<double>& data_b, QVector<double>& data_res, int size);
    void fitPartSurface(QVector<double>& data, QVector<double>& dataLeft, QVector<double>& dataRight, QVector<double>& data_s, int& count);
    void setGreenToRedGradient();
    void deal3DData();

private slots:
    void pipeline3DVisualisation();
    void on_btnOk_clicked();


private:
    Ui::Cell_3d *ui;
};

#endif // CELL_3D_H
