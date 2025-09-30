#define STYLE_OFF_STR "QPushButton{border-image: url(:冰红茶.jpg)};"
#define STYLE_ON_STR "QPushButton{border-image: url(:url(:果粒橙.jpg)};"

#include "mainpurchase.h"
#include "ui_mainpurchase.h"
#include<dblink.h>
#include<recharge.h>
#include<drinkdelegate.h>
#include<QListWidget>
#include<QListView>
#include<QAbstractSpinBox>
#include<QCheckBox>
#include<QSpinBox>
#include<mainwindow.h>
#include<QMessageBox>

extern users A;
Mainpurchase::Mainpurchase(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Mainpurchase)
{
    ui->setupUi(this);

    ui->listView->setWrapping(1) ;
    ui->listView->setFlow(QListView::LeftToRight);//让item可以横向排布

    QList<drinks> listItems;
    listViewDelegate *listItemDelegate;
    listItemDelegate = NULL;
    listItems=db.getalldrinks();
      listModel = new QStandardItemModel(this);
      for(int listRow=0; listRow<listItems.count(); listRow++) {
          QStandardItem *pItem = new QStandardItem;
          QSpinBox *widgetnum=new QSpinBox(ui->listView);
          widgetnum->setParent(ui->listView);
          widgetnum->setRange(0,100);//设置范围
          widgetnum->setValue(0);//起始值
          widgetnum->resize(20,40); //大小
          widgetnum->setParent(ui->listView);
          QLabel *label=new QLabel(ui->listView);
          label->resize(40,100);
          QPixmap pix("C:\\Users\\61471\\Desktop\\drinks\\"+QString::number(listRow)+".jpg");
          QPixmap dest=pix.scaled(label->size(),Qt::KeepAspectRatio);
          label->setPixmap(dest);
          label->show();
           listItems[listRow].widgetnum=widgetnum;
           listItems[listRow].pic=label;
          pItem->setData(QVariant::fromValue(listItems.at(listRow)), Qt::UserRole +1);
          listModel->setItem(listRow,0, pItem);
      }
      listItemDelegate = new listViewDelegate(this);
      ui->listView->setItemDelegate(listItemDelegate);
      ui->listView->setModel(listModel);
      ui->listView->setSpacing(15);

         //禁止编辑
      ui->listView->setEditTriggers(QAbstractItemView::NoEditTriggers);
      ui->addgoods->hide();
      ui->addgoods->setDisabled(1);
      connect(ui->exit,&QAction::triggered,this,&Mainpurchase::ext);
      connect(ui->switch_3,&QAction::triggered,this,&Mainpurchase::swi);
      QObject::connect(&C,SIGNAL(send(int)),this,SLOT(receive(int)));
}

Mainpurchase::~Mainpurchase()
{
    delete ui;
}

void Mainpurchase::on_pushButton_clicked()
{

}

 void Mainpurchase::receiveData(QString id,QString money,int s)
 {
    if(s==0)
         {ui->ID->setText("用户"+id);
        ui->admins->setDisabled(1);}
    else
         ui->ID->setText("管理员"+id);
     ui->deposit->setText("您的余额为:"+money);
     A.id=id;
     A.deposit=money.toInt();
     A.status=s;
 }

 void Mainpurchase::receiveMoney(int money)
 {
     ui->deposit->setText("您的余额为:"+QString::number(money));
     A.deposit=money;
 }

void Mainpurchase::on_deal_clicked()//确认购买
{
        QModelIndex selected=ui->listView->selectionModel()->currentIndex();//找不到!
        QStandardItemModel *   standardModel = static_cast < QStandardItemModel*>(listModel);//需先转换为之前设置的listmodel才能继续
        QStandardItem *   currentItem = standardModel->itemFromIndex(selected);
        if(currentItem==0)
            QMessageBox::information(NULL, "提示", "请选择饮料!", QMessageBox::Yes, QMessageBox::Yes);
        else
       { QVariant data = currentItem->data();
       drinks ds=data.value<drinks>();
       int allcost=ds.widgetnum->value()*ds.price;
       if(allcost>A.deposit)
       QMessageBox::information(NULL, "提示", "余额不足,请重新选择!", QMessageBox::Yes, QMessageBox::Yes);
       else if(ds.num<ds.widgetnum->value())
       QMessageBox::information(NULL, "提示", "饮料数目不足,请重新选择!", QMessageBox::Yes, QMessageBox::Yes);
       else if(ds.widgetnum->value()==0)
       QMessageBox::information(NULL, "提示", "请选择购买数目!", QMessageBox::Yes, QMessageBox::Yes);
       else
     { db.drinkpurchase(A.id,ds.name,ds.widgetnum->value());
       this->receiveMoney(A.deposit-allcost);//receData(QString id)
               C.sendData(A.id+" 购买"+ds.name+QString::number(ds.widgetnum->value())+"瓶，花费"+QString::number(allcost)+"元");
       QIcon A=QIcon("C:\\Users\\61471\\Desktop\\drinks\\"+QString::number(0)+".jpg");
       currentItem->setIcon(A);
       ds.num-=ds.widgetnum->value();
       ds.widgetnum->setValue(0);
       QVariant a=QVariant::fromValue(ds);
       currentItem->setData(a,Qt::UserRole+1);

       QMessageBox::information(NULL, "恭喜", "购买成功!", QMessageBox::Yes, QMessageBox::Yes);}}
}



void Mainpurchase::on_listView_clicked(const QModelIndex &index)
{
    QStandardItemModel *   standardModel = static_cast < QStandardItemModel*>(listModel);//需先转换为之前设置的listmodel才能继续
    QStandardItem *   currentItem = standardModel->itemFromIndex(index);

    QVariant data = currentItem->data();
   drinks ds=data.value<drinks>();
   int allcost=ds.widgetnum->value()*ds.price;
   //ui->label_2->setText("总价为"+QString::number(allcost));
}


void Mainpurchase::on_addgoods_clicked()
{
    QModelIndex selected=ui->listView->selectionModel()->currentIndex();//找不到!
    QStandardItemModel *   standardModel = static_cast < QStandardItemModel*>(listModel);//需先转换为之前设置的listmodel才能继续
    QStandardItem *   currentItem = standardModel->itemFromIndex(selected);
    if(currentItem==0)
        QMessageBox::information(NULL, "提示", "请选择饮料!", QMessageBox::Yes, QMessageBox::Yes);
    else{
     QVariant data = currentItem->data();

     drinks ds=data.value<drinks>();
   if(ds.widgetnum->value()==0)
          QMessageBox::information(NULL, "提示", "请选择购买数目!", QMessageBox::Yes, QMessageBox::Yes);
   else
  { ds.num+=ds.widgetnum->value();
     C.sendData("管理员 "+A.id+" 添加"+ds.name+QString::number(ds.widgetnum->value())+"瓶");
   db.addrink(ds.name,ds.widgetnum->value());
   ds.widgetnum->setValue(0);
   QVariant a=QVariant::fromValue(ds);
   currentItem->setData(a,Qt::UserRole+1);//刷新item数据

   QMessageBox::information(NULL, "恭喜", "添货成功!", QMessageBox::Yes, QMessageBox::Yes);}        }
}



void Mainpurchase::on_admins_toggled(bool checked)
{
    if(checked)
   { ui->addgoods->show();
     ui->addgoods->setDisabled(0);
    ui->hint->setText("选中饮料确认数目点击确认添货键进行添加");
    ui->recharge->setDisabled(1);
    ui->deal->setDisabled(1);
    ui->deposit->setDisabled(1);
  }
    else
    {
        ui->addgoods->hide();
        ui->addgoods->setDisabled(1);
        ui->hint->setText("选中饮料确认数目点击确认订购键进行购买");
        ui->recharge->setDisabled(0);
        ui->deal->setDisabled(0);
        ui->deposit->setDisabled(0);

    }
}

void Mainpurchase::on_recharge_clicked()
{
    recharge *o;
    o = new recharge();
    QObject::connect(this,SIGNAL(sendDate(QString)),o,SLOT(on_pushButton_clicked(QString)));//receData(QString id)
    emit sendDate(A.id);
    o->show();
    QObject::connect(o,SIGNAL(sendData(int)),this,SLOT(receiveMoney(int)));
}

void Mainpurchase::ext()
{
    if (!(QMessageBox::information(this,tr("退出登录"),tr("真的要退出登录吗?"),tr("Yes"),tr("No"))))
             {
                    C.sendData(A.id+"退出登录");
                  this->close();
              }
}

void Mainpurchase::swi()
{
    C.sendData(A.id+"退出登录");
    this->close();
    MainWindow *m;
    m = new MainWindow();
    m->show();
}

void Mainpurchase::receive(int s)
{
    if(s==-1)
       { QMessageBox::information(NULL, "提示", "与服务器断开连接!系统退出！", QMessageBox::Yes, QMessageBox::Yes);
        this->close();
    }
}

