#include "client.h"
#include<QHostAddress>
client::client()
{
   connect(&socket, &QTcpSocket::readyRead, this, &client::read_data);
   socket.connectToHost(QHostAddress::LocalHost,8001);
}

client::~client(){

}
void client::on_connectBt_clicked(){
    //调用对象方法connectToHost连接服务器
}

void client::sendData(QString a){
    QString msg = a;
    socket.write(msg.toUtf8());
}
void client::read_data(){
    QString msg = socket.readAll();
    if(msg=="disconnect")
    {this->sendData("连接断开");
      QObject::connect(this,SIGNAL(send(-1)),this,SLOT(receive(int)));//receData(QString id)
      emit send(-1);}
}
