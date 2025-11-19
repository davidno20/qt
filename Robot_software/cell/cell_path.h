#ifndef CELL_PATH_H
#define CELL_PATH_H

#include <QWidget>
#include <QtDataVisualization>
#include <QBoxLayout>
using namespace QtDataVisualization;
namespace Ui {
class Cell_path;
}

class Cell_path : public QWidget
{
    Q_OBJECT

public:
    explicit Cell_path(QWidget *parent = nullptr);
    ~Cell_path();
private:
    QWidget *graphContainer;  //图表的容器
    Q3DScatter *graphPath;   //散点图
    QScatter3DSeries *pathSeries;  //散点序列
    void initGraphPath();  //初始化
public:
    QScatterDataArray *dataArray;
    QScatterDataItem *ptrToDataArray;
private:
    Ui::Cell_path *ui;
};

#endif // CELL_PATH_H
