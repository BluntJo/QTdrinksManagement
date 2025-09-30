#ifndef RECHARGE_H
#define RECHARGE_H
#include<dblink.h>
#include <QMainWindow>
#include<client.h>
namespace Ui {
class recharge;
}

class recharge : public QMainWindow
{
    Q_OBJECT

public:
    explicit recharge(QWidget *parent = nullptr);
    ~recharge();
    QString id;
private slots:
    void on_pushButton_clicked(QString id);



void on_pushButton_clicked();
signals:
    void sendData(int c);
private:
    Ui::recharge *ui;
    client C;
};

#endif // RECHARGE_H
