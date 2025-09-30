#ifndef DBLINK_H
#define DBLINK_H
#include <QDebug>
#include<users.h>
#include<drinkdelegate.h>
struct deals{
  //用户
  QString Uname;
  //饮料
  QString Dname;
  //数目
  int num;
  //总价
  int cost;
  //时间
  QString time;

} ;
class dblink
{
public:
    dblink();
    int ifexistorcorrect(QString id,QString password);
    static users m;
    users getauser(QString id,QString password);
    int getdeposit(QString id);
    int getprice(QString drname);
    int getnum(QString drname);
    int recharge(QString id,int num);
    int addrink(QString drink,int num);
    int updatedrink(QString name,int price,int num);
    QList<drinks> getalldrinks();
    QList<users> getallusers();
    QList<deals> getalldeals();
    int newuser(QString id,QString password,int s);
    int drinkpurchase(QString id,QString drink,int num);
};

#endif // DBLINK_H
