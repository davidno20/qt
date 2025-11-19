#ifndef SQLMGR_H
#define SQLMGR_H

#include <QtDebug>
class SqlMgr
{
public:
    SqlMgr();
    ~SqlMgr();
    //采用单列模式
  static SqlMgr* instance;
  static SqlMgr* getInstance(){
      if(nullptr==instance){
        instance=new SqlMgr();
       }
    return instance;
  }
     //登录
    bool login(QString strUser,QString);

    //获取所有数据
    QVector<QStringList>  getData(QString strCondition="");

    //添加数据
    void AddData(QVector<QStringList>);

    //删除数据
     void delData(QVector<QStringList>);

    //数据修改
     void UpData(QVector<QStringList>);

    //数据清空
     void ClearData(QVector<QStringList>);

private:

};

#endif // SQLMGR_H
