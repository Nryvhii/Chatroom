#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "recmsg.h"
#include "snedfile.h"
#include <QMainWindow>
#include <QThread>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QString id,QString name, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_SetConnect_clicked();

    void on_DisConnect_clicked();

    void on_SendMsg_clicked();

    void on_opentxt_clicked();

    void on_cfont_clicked();

    void on_SendFile_clicked();

private:
    Ui::MainWindow *ui;
    //要想成功实现断开连接后必须实现成员变量t,worker,否则临时变量t,worker会导致用户的无法预测行为崩溃程序
    QThread *t = nullptr;
    RecMsg *worker = nullptr;
    QLabel *m_status;
    QString m_clientId;
    QString m_nickName;
    QThread *t2 = nullptr;
    SnedFile *worker2 =nullptr;

signals:
    void start_connect(unsigned short port,QString ip,QString name);
    void readysend(QString text,QString id,QString name);
    void sendDisconnect();
    void sendfile(QString path);
};
#endif // MAINWINDOW_H
