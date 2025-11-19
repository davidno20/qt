#include "mainwindow.h"
#include "dlg_login.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //SqlMgr::getInstance()->text();

    Dlg_Login dlg;
    dlg.setWindowTitle("形变检测系统登录界面");
    int ret=dlg.exec();

    if(1==ret)
    {
        MainWindow w;
        w.show();
        return a.exec();
    }
    if(0==ret)
    {
        exit(0);
        return 0;
    }

    return 0;
}
