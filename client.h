#ifndef CLIENT_H
#define CLIENT_H
#include <QMainWindow>
#include <QTcpSocket>

class client:public QObject
{
public:

    Q_OBJECT
public:
    client();
    ~client();
signals:
    void send(int c);
protected slots:
    void read_data();
public slots:
    void on_connectBt_clicked();
    void sendData(QString a);

private:
    QTcpSocket socket;
};

#endif // CLIENT_H
