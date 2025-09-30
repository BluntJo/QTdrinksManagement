#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<client.h>
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    client C;
signals:

        void sendStr(QString a,QString b,int c);

private slots:
    void on_login_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
