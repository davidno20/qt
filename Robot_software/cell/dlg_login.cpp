#include "dlg_login.h"
#include "ui_dlg_login.h"
#include <QString>
#include <QMessageBox>

Dlg_Login::Dlg_Login(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dlg_Login)
{
    ui->setupUi(this);
}

Dlg_Login::~Dlg_Login()
{
    delete ui;
}

void Dlg_Login::on_Btn_login_clicked()
{
    QString Username=ui->userEdit->text();
    QString Passwd=ui->passwordEdit->text();
//    if(Username=="2205134"&&Passwd=="123456")
//    {
//       QMessageBox *pmsg1=new QMessageBox;
//       pmsg1->setText("      ----登录成功----      ");
//       pmsg1->exec();
//       setResult(1);
//        hide();
//    }
//    else
//    {
//        QMessageBox *pmsg2=new QMessageBox;
//        pmsg2->setText("账号或密码错误，请重新输入");
//        pmsg2->exec();
//    }
   setResult(1);
   hide();
}


void Dlg_Login::on_Btn_exit_clicked()
{
    setResult(0);
    hide();
}

