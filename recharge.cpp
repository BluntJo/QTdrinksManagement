#include "recharge.h"
#include "ui_recharge.h"
#include<qmessagebox.h>
recharge::recharge(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::recharge)
{
    ui->setupUi(this);
    QRegExp regExp("[0-9]{1,11}");
       //设置正则表达式，可接受字母，数字类型的数据，但不超过11个

       ui->money->setValidator(new QRegExpValidator(regExp, this));
       //为输入框设置验证，限制可输入的内容（正则表达式regExp


}

recharge::~recharge()
{
    delete ui;
}



void recharge::on_pushButton_clicked(QString id)
{
  this->id=id;
}

void recharge::on_pushButton_clicked()
{
    dblink db;
    int a=ui->money->text().toInt();
    if(ui->money->text().isEmpty())
          {QMessageBox::information(NULL, "提示", "请输入充值金额!", QMessageBox::Yes, QMessageBox::Yes);
           return;}
    int b=db.recharge(id,a);
    QMessageBox::information(NULL, "恭喜", "充值成功!", QMessageBox::Yes, QMessageBox::Yes);
    this->hide();

        C.sendData(id+" 充值"+ui->money->text()+"元");


    QObject::connect(this,SIGNAL(sendData(int)),this,SLOT(receiveMoney(QString money)));//receData(QString id)
    emit sendData(b);
}
