#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "cell_2d.h"
#include "cell_3d.h"
#include "cell_text.h"
#include "cell_path.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow //MainWindow 继承 QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    Cell_text *imput;

    void initpage();

private slots:
    void imputData2();
    void chooseText();
    void choose2D();
    void choose3D();
    void choosePath();
private:
    Ui::MainWindow *ui;
    Cell_text *m_textpage;
    Cell_2d *m_2dpage;
    Cell_3d *m_3dpage;
    Cell_path *m_pathpage;

};
#endif // MAINWINDOW_H
