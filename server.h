#ifndef SERVER_H
#define SERVER_H

#include <QMainWindow>
#include<dblink.h>
#include<QTcpServer>
#include<QTcpSocket>
namespace Ui {
class server;
}

class server : public QMainWindow
{
    Q_OBJECT

public:
    explicit server(QWidget *parent = nullptr);
    dblink db;
    ~server();
    void showusers();
    void showdrinks();
    void showdeals();
 QStandardItemModel *modeld;

protected slots:
    void new_client();//当客户端连接对应槽函数
    void read_data();//读取客户端数据的槽函数
private slots:
    void on_startBt_clicked(); //启动服务器槽函数-监听
    void senddata(QString a);//发送数据给客户端
    void on_clearBt_clicked();


private slots:
    void on_confirm_clicked();

    void on_tabWidget_tabBarClicked(int index);

    void on_pushButton_7_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_8_clicked();

    void on_update_clicked();

    void on_disconnect_clicked();

private:
    Ui::server *ui;
    QTcpServer server1; //创建QTcpServer对象
    QTcpSocket* socket; //定义一个指针保存客户端套接字
};

#endif // SERVER_H
