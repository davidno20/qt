#ifndef CELL_2D_H
#define CELL_2D_H
#include "qchartglobal.h"
#include <QWidget>
QT_CHARTS_USE_NAMESPACE
namespace Ui {
class Cell_2d;
}

class Cell_2d : public QWidget
{
    Q_OBJECT

public:
    explicit Cell_2d(QWidget *parent = nullptr);
    ~Cell_2d();
    void mousePressEvent(QMouseEvent *event);



private slots:
    void pipeline2DVisualisation();

private:
    Ui::Cell_2d *ui;

};

#endif // CELL_2D_H
