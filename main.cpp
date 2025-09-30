#include "mainwindow.h"
#include <QApplication>
#include<dblink.h>
#include<mainpurchase.h>
#include<server.h>
users dblink::m;
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    client c;
    MainWindow w;   server s;
    w.show();  s.show();


    //Mainpurchase b;
    //b.show();

    return a.exec();
}
