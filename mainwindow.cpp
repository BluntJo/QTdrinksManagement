#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"string.h"
#include"dblink.h"
#include<QMessageBox>
#include"mainpurchase.h"
#include<QHostAddress>
#include<QCryptographicHash>
#include<QLineEdit>
static users A;
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
      ui->password->setEchoMode(QLineEdit::Password);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_login_clicked()
{
   dblink db;
   QString id=ui->id->text();
   QString pw=ui->password->text();

   QByteArray byteArra;
   byteArra.append(pw);
   QByteArray hash = QCryptographicHash::hash(byteArra, QCryptographicHash::Md5);
   QString strMD5 = hash.toHex();

   int a=db.ifexistorcorrect(id,strMD5);

   if(a==-1)
       QMessageBox::information(NULL, "提示", "密码不正确", QMessageBox::Yes , QMessageBox::Yes);
   else if(a==0)
       QMessageBox::information(NULL, "提示", "用户不存在", QMessageBox::Yes , QMessageBox::Yes);
   else if(a==1)
   {
       QMessageBox::information(NULL, "恭喜", "登录成功!", QMessageBox::Yes, QMessageBox::Yes);

       QString msg =ui->id->text() ;//ui->textEdit->toPlainText()

       //C.sendData(ui->id->text()+"登录成功");

       Mainpurchase *m;
       m = new Mainpurchase();




       A=db.getauser(ui->id->text(),strMD5);
       if(A.status==0)
           C.sendData("用户 "+A.id+" 登录成功");
       else if(A.status==1)
           C.sendData("管理员 "+A.id+" 登录成功");

       QObject::connect(this,SIGNAL(sendStr(QString,QString,int)),m,SLOT(receiveData(QString ,QString ,int )));
       emit sendStr(A.id,QString::number(A.deposit),A.status);
       m->show();
       this->hide();
   }
}

