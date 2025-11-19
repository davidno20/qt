#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "cell_text.h"
#include <QVector>
#include <QFileDialog>
#include <QFile>
#include <QTextCodec>
#include <QTextStream>
#include <QtCharts>
#include <QSplineSeries>
#include <QPushButton>
#include <QtDebug>


MainWindow::MainWindow(QWidget *parent)//创建 MainWindow 对象
    : QMainWindow(parent)//调用父类(基类） QMainWindow 的构造函数 parent确定父子级
    , ui(new Ui::MainWindow)//创建一个 Ui::MainWindow 类的对象，然后把指针保存到成员变量 ui 里
   , m_textpage(nullptr)
   , m_2dpage(nullptr)
   , m_3dpage(nullptr)

{
//    imput = new Cell_text(this);
    ui->setupUi(this);
    initpage();
}

MainWindow::~MainWindow() {//析构函数（~MainWindow()）在对象销毁时调用。放这里有两个好处：确保窗口结束时释放那块内存；保持一致性——这是 Qt Creator 自动生成的标准做法。
    delete ui;
}

void MainWindow::initpage() {
    m_textpage=new Cell_text(this);
    m_2dpage= new Cell_2d(this);
    m_3dpage= new Cell_3d(this);
    m_pathpage = new Cell_path(this);

    ui->stackedWidget->addWidget(m_textpage);
    ui->stackedWidget->addWidget(m_2dpage);
    ui->stackedWidget->addWidget(m_3dpage);
    ui->stackedWidget->addWidget(m_pathpage);
    ui->stackedWidget->setCurrentIndex(0);
    connect(ui->actionopen, &QAction::triggered, this, &MainWindow::imputData2);
    connect(ui->actiontext, &QAction::triggered, this, &MainWindow::chooseText);
    connect(ui->action2d, &QAction::triggered, this, &MainWindow::choose2D);
    connect(ui->action3d, &QAction::triggered, this, &MainWindow::choose3D);
    connect(ui->actionPath, &QAction::triggered, this, &MainWindow::choosePath);

}
void MainWindow::imputData2() {
    Cell_text ipt;
    ipt.imputData();
}
void MainWindow::chooseText() {
    ui->stackedWidget->setCurrentIndex(0);
}
void MainWindow::choose2D() {
    ui->stackedWidget->setCurrentIndex(1);
}
void MainWindow::choose3D() {
    ui->stackedWidget->setCurrentIndex(2);
}
void MainWindow::choosePath() {
    ui->stackedWidget->setCurrentIndex(3);
}
