#include "mainwindow.h"
#include "log_in.h"
#include <QApplication>
#include <QDialog>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Log_In L;
    L.setWindowTitle("登录");
    int ret = L.exec();
    if(ret == QDialog::Accepted){
        QString id = L.m_log_id;
        QString name = L.m_nickname;
        MainWindow w(id,name);
        w.setWindowTitle("Client");
        w.show();
        return a.exec();
    }
    else{
        return 0;
    }

    return a.exec();
}
