#include "dblink.h"
#include <QSqlDatabase>
#include <QDebug>
#include <QMessageBox>
#include <QSqlError>
#include<QSqlQuery>
#include<QSqlRecord>
#include<QDateTime>

dblink::dblink()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL"); //数据库对象
    users m;
   //连接数据库
       db.setHostName("127.0.0.1"); //数据库服务器IP
       db.setUserName("root"); //数据库用户名
       db.setPassword("123456"); //数据库密码
       db.setDatabaseName("autodrinkit"); //使用哪个数据库

       if( !db.open() ){ //数据库打开失败
             QMessageBox::warning(NULL, "warning", "错误!", QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
               return;
           }
}

int dblink::ifexistorcorrect(QString id,QString password)
{

     //开启一个事务
     QSqlDatabase::database().transaction();
     QSqlQuery query;
     query.exec("select*from users where UName = '"+id+"'");
     QSqlRecord rec = query.record();

     if(query.next())//一开始在结果集以外
     {rec = query.record();
     int passwordcol = rec.indexOf("UPassword");
     QString pw = query.value(passwordcol).toString();

     if(QString::compare(password,pw)==0)
     {   m=getauser(id,password);
         return 1;}
     else return -1;
     }
     else return 0;
}

users dblink::getauser(QString id,QString password)
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    query.exec("select*from users where UName = '"+id+"'");
    QSqlRecord rec = query.record();
    users us;
    if(query.next())//一开始在结果集以外
    {
    rec = query.record();
    int passwordcol = rec.indexOf("UPassword");
    us.id=id;
    us.password=password;
    us.deposit=query.value(passwordcol+1).toInt();
    us.status=query.value(passwordcol+2).toInt();
    }
    return us;
}

int dblink::recharge(QString id,int num)
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    int a=m.deposit+num;
    query.exec("update users set UMoney='"+QString::number(a)+"'  where UName = '"+id+"'");
    return a;
}

int dblink::getdeposit(QString id)
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    query.exec("select UMoney from users where UName = '"+id+"'");
    QSqlRecord rec = query.record();
    int deposit;
    if(query.next())//一开始在结果集以外
    {
    rec = query.record();
    int col = rec.indexOf("UMoney");
    deposit=query.value(col).toInt();
    }
    return deposit;
}

 int dblink::getprice(QString drname)
 {
     QSqlDatabase::database().transaction();
     QSqlQuery query;
     query.exec("select Price from drinks where DrName = '"+drname+"'");
     QSqlRecord rec = query.record();
     int price;
     if(query.next())//一开始在结果集以外
     {
     rec = query.record();
     int col = rec.indexOf("Price");
     price=query.value(col).toInt();
     }
     return price;
 }

 int dblink::getnum(QString drname)
 {
     QSqlDatabase::database().transaction();
     QSqlQuery query;
     query.exec("select DrNum from drinks where DrName = '"+drname+"'");
     QSqlRecord rec = query.record();
     int num=0;
     if(query.next())//一开始在结果集以外
     {
     rec = query.record();
     int col = rec.indexOf("DrNum");
     num=query.value(col).toInt();
     }
     return num;
 }

QList<drinks> dblink::getalldrinks()
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    query.exec("select* from drinks");
    QSqlRecord rec = query.record();
    QList<drinks> DR={};

    while(query.next())//一开始在结果集以外
    {
    rec = query.record();
    int namecol = rec.indexOf("DrName");
    drinks i;
    i.name=query.value(namecol).toString();
    i.num=query.value(namecol+2).toInt();
    i.price=query.value(namecol+1).toInt();
    DR.append(i);
    }
    return DR;
}

QList<users> dblink::getallusers()
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    query.exec("select* from users");
    QSqlRecord rec = query.record();
    QList<users> UR={};

    while(query.next())//一开始在结果集以外
    {
    rec = query.record();
    int namecol = rec.indexOf("UName");
    users i;
    i.id=query.value(namecol+0).toString();
    i.deposit=query.value(namecol+2).toInt();
    i.password=query.value(namecol+1).toString();
    i.status=query.value(namecol+3).toInt();
    UR.append(i);
    }
    return UR;
}

QList<deals> dblink::getalldeals()
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    query.exec("select* from deals");
    QSqlRecord rec = query.record();
    QList<deals> DR={};
    while(query.next())//一开始在结果集以外
    {
    rec = query.record();
    int namecol = rec.indexOf("DUName");
    deals i;
    i.Uname=query.value(namecol+0).toString();
    i.Dname=query.value(namecol+1).toString();
    i.num=query.value(namecol+2).toInt();
    i.cost=query.value(namecol+3).toInt();
    i.time=query.value(namecol+4).toString();
    DR.append(i);
    }
    return DR;
}

int dblink::drinkpurchase(QString id,QString drink,int num)
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    int money= this->getdeposit(id);
    int price=this->getprice(drink);
    int remain=money-num*price;
    int remainnum=this->getnum(drink)-num;
    query.exec("update users set UMoney='"+QString::number(remain)+"'  where UName = '"+id+"'");
    query.exec("update drinks set Drnum='"+QString::number(remainnum)+"'  where DrName = '"+drink+"'");
    query.exec("insert into deals(DUname,DDname,DNum,Dcost,Dtime) values('"+id+"','"+drink+"','"+QString::number(num)+"','"+QString::number(num*price)+"','"+QDateTime::currentDateTime().toString()+"')");
    return 0;

}


int dblink::addrink(QString drink,int num)
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    int a=this->getnum(drink);
    query.exec("update drinks set DrNum='"+QString::number(a+num)+"'  where DrName = '"+drink+"'");
    return a;
}

int dblink::newuser(QString id,QString password,int s)
{
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    query.exec("insert into users(Uname,UPassword,UMoney,US) values('"+id+"','"+password+"','"+QString::number(0)+"','"+QString::number(s)+"')");
    return 0;
}

 int dblink::updatedrink(QString name,int price,int num)
 {
     QSqlDatabase::database().transaction();
     QSqlQuery query;
      query.exec("update drinks set Drnum='"+QString::number(num)+"', Price= '"+QString::number(price)+"'  where DrName = '"+name+"'");
     return 0;
 }
