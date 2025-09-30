#include "server.h"
#include "ui_server.h"
#include<QMessageBox>
#include<readonly.h>
#include<QCryptographicHash>
server::server(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::server)
{

    ui->setupUi(this);
    this->showusers();
    this->showdrinks();
    this->showdeals();

    connect(&server1, &QTcpServer::newConnection, this, &server::new_client);
    server1.listen(QHostAddress::AnyIPv4,8001);
}



server::~server()
{
    delete ui;

}

void server::on_confirm_clicked()
{
    QString id=ui->id->text();
    int a=db.ifexistorcorrect(id,"0");
    if(a!=0)
         QMessageBox::information(NULL, "提示", "此用户已存在!", QMessageBox::Yes, QMessageBox::Yes);
    else
   {
        QByteArray byteArray;
        byteArray.append(ui->password->text());
        QByteArray hash = QCryptographicHash::hash(byteArray, QCryptographicHash::Md5);
        QString strMD5 = hash.toHex();

        db.newuser(ui->id->text(),strMD5,ui->au->currentIndex());
    QMessageBox::information(NULL, "恭喜", "添加用户成功!", QMessageBox::Yes, QMessageBox::Yes);}
}

void server::showusers()
{
    QStandardItemModel *modeluser = new QStandardItemModel();
    modeluser->setColumnCount(4);
    modeluser->setHeaderData(0,Qt::Horizontal,QString::fromLocal8Bit("id"));
    modeluser->setHeaderData(1,Qt::Horizontal,"密码");
    modeluser->setHeaderData(2,Qt::Horizontal,"余额");
    modeluser->setHeaderData(3,Qt::Horizontal,"权限");
    ui->users->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);//列宽自动适应
    ui->users->setShowGrid(1);//显示格子
    /* 行颜色交替显示 */
    ui->users->setAlternatingRowColors(true);
    /* 不允许在图形界面修改内容 */
    ui->users->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->users->setModel(modeluser);
    //表头信息显示居左
    ui->users->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    QList<users> listItems;
    listViewDelegate *listItemDelegate;
    listItemDelegate = NULL;
    listItems=db.getallusers();
      for(int listRow=0; listRow<listItems.count(); listRow++)
      {
          modeluser->setItem(listRow,0,new QStandardItem(listItems[listRow].id));
          modeluser->setItem(listRow,1,new QStandardItem(listItems[listRow].password));
          modeluser->setItem(listRow,2,new QStandardItem(QString::number(listItems[listRow].deposit)));
          if(listItems[listRow].status==0)
              modeluser->setItem(listRow,3,new QStandardItem("用户"));
          else if(listItems[listRow].status==1)
              modeluser->setItem(listRow,3,new QStandardItem("管理员"));
      }
    ui->users->show();
}

void server::showdrinks()
{
    modeld = new QStandardItemModel();
    modeld->setColumnCount(3);
    modeld->setHeaderData(0,Qt::Horizontal,"饮料名");
    modeld->setHeaderData(1,Qt::Horizontal,"单价");
    modeld->setHeaderData(2,Qt::Horizontal,"剩余数量");
    ui->drinks->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);//列宽自动适应
    ui->drinks->setShowGrid(1);//显示格子
    /* 行颜色交替显示 */
    ui->drinks->setAlternatingRowColors(true);
    /* 不允许在图形界面修改内容 */
   // ui->drinks->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ReadOnlyDelegate* readOnlyDelegate = new ReadOnlyDelegate();
    ui->drinks->setItemDelegateForColumn(0, readOnlyDelegate);    //设置某行只读



    ui->drinks->setModel(modeld);
    //表头信息显示居左
    ui->drinks->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    QList<drinks> listItems;
    listViewDelegate *listItemDelegate;
    listItemDelegate = NULL;
    listItems=db.getalldrinks();
      for(int listRow=0; listRow<listItems.count(); listRow++)
      {
          modeld->setItem(listRow,0,new QStandardItem(listItems[listRow].name));
          modeld->setItem(listRow,1,new QStandardItem(QString::number(listItems[listRow].price)));
          modeld->setItem(listRow,2,new QStandardItem(QString::number(listItems[listRow].num)));
      }
    ui->drinks->show();
}

void server::showdeals()
{
    QStandardItemModel *modelde = new QStandardItemModel();
    modelde->setColumnCount(5);
    modelde->setHeaderData(0,Qt::Horizontal,"用户id");
    modelde->setHeaderData(1,Qt::Horizontal,"饮料名");
    modelde->setHeaderData(2,Qt::Horizontal,"数目");
    modelde->setHeaderData(3,Qt::Horizontal,"金额");
    modelde->setHeaderData(4,Qt::Horizontal,"交易时间");
   // ui->deals->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);//列宽自动适应

    ui->deals->setShowGrid(1);//显示格子
    /* 行颜色交替显示 */
    ui->deals->setAlternatingRowColors(true);
    /* 不允许在图形界面修改内容 */
    ui->deals->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->deals->setModel(modelde);
    //表头信息显示居左
    ui->deals->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    QList<deals> listItems;
    listViewDelegate *listItemDelegate;
    listItemDelegate = NULL;
    listItems=db.getalldeals();
      for(int listRow=0; listRow<listItems.count(); listRow++)
      {
          modelde->setItem(listRow,0,new QStandardItem(listItems[listRow].Uname));
          modelde->setItem(listRow,1,new QStandardItem(listItems[listRow].Dname));
          modelde->setItem(listRow,2,new QStandardItem(QString::number(listItems[listRow].num)));
          modelde->setItem(listRow,3,new QStandardItem(QString::number(listItems[listRow].cost)));
          modelde->setItem(listRow,4,new QStandardItem(listItems[listRow].time));

      }

      ui->deals->setColumnWidth(0,86);
      ui->deals->setColumnWidth(1,86);
      ui->deals->setColumnWidth(2,86);
      ui->deals->setColumnWidth(3,86);
      ui->deals->setColumnWidth(4,155);
    ui->deals->show();
}

void server::on_tabWidget_tabBarClicked(int index)
{
    this->showusers();
    this->showdrinks();
    this->showdeals();
}

void server::on_pushButton_7_clicked()
{
     this->showdeals();
}

void server::on_pushButton_5_clicked()
{
    this->showusers();
}

void server::on_pushButton_8_clicked()//客户端进行更新后在服务器端进行刷新
{
    this->showdrinks();
    QMessageBox::information(NULL, "恭喜", "刷新成功!", QMessageBox::Yes, QMessageBox::Yes);

}

void server::on_update_clicked()//将服务器端修改的部分更新到客户端去
{
       for(int i=0;i<ui->drinks->model()->rowCount();i++)
       {
           QModelIndex index =modeld->index(i,0);
            QString Dname=modeld->data(index).toString();
            index =modeld->index(i,1);
             int price=modeld->data(index).toInt();
             index =modeld->index(i,2);
              int num=modeld->data(index).toInt();
              db.updatedrink(Dname,price,num);
       }
       //model是你tableView里的模型，->index(行索引,列索引)
        //（索引从零开始,要看哪行哪列自己写（可以写循环遍历全部））

    //this->senddata("update");
    this->showdrinks();
    QMessageBox::information(NULL, "恭喜", "更新成功!", QMessageBox::Yes, QMessageBox::Yes);
}



void server::on_startBt_clicked(){
    //监听--启动服务器
    server1.listen(QHostAddress::AnyIPv4,8001);
}
void server::new_client(){
    //在槽函数中获取与客户端通信的套接字QTcpSocket
    socket = server1.nextPendingConnection();
    //当客户端有数据到达服务器，QTcpSocket对象会发生readyRead信号
    connect(socket, &QTcpSocket::readyRead, this, &server::read_data);
}
void server::senddata(QString s){
    QString msg = s;
    socket->write(msg.toUtf8()); //发送数据给客户端
}
void server::read_data(){
        //获取信号发送者
    QTcpSocket *cSocket = (QTcpSocket*)sender();
    //获取客户端ip地址
    QString ip = cSocket->peerAddress().toString();
    QString msg = cSocket ->readAll();//读取客户端数据
    ui->plainTextEdit->appendPlainText(ip+":"+msg);
    if(msg.contains("登录成功"))
        ui->update->setDisabled(true);
    if(msg.contains("退出登录"))
        ui->update->setEnabled(true);
}
void server::on_clearBt_clicked(){
    ui->plainTextEdit->clear();

}


void server::on_disconnect_clicked()
{
    this->senddata("disconnect");
}
