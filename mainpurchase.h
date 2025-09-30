#ifndef MAINPURCHASE_H
#define MAINPURCHASE_H

#include<QMainWindow>
#include<dblink.h>
#include<client.h>
namespace Ui {
class Mainpurchase;
}

class Mainpurchase : public QMainWindow
{
    Q_OBJECT

public:
    explicit Mainpurchase(QWidget *parent = nullptr);
    ~Mainpurchase();
    dblink db;
    users A;
    QStandardItemModel *listModel;
signals:
    void sendDate(QString a);
private slots:
    void receiveData(QString id,QString money,int s);
    void receive(int s);
    void receiveMoney(int money);
    void on_pushButton_clicked();



    void on_listView_clicked(const QModelIndex &index);



    void on_addgoods_clicked();

    void on_deal_clicked();

    void ext();
    void swi();

    void on_admins_toggled(bool checked);

    void on_recharge_clicked();

private:
    client C;
    Ui::Mainpurchase *ui;
};

#endif // MAINPURCHASE_H
