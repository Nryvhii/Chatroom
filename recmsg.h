#ifndef RECMSG_H
#define RECMSG_H

#include <QObject>
#include <QTcpSocket>

class RecMsg : public QObject
{
    Q_OBJECT
public:
    explicit RecMsg(QObject *parent = nullptr);
    void startconnect(unsigned short port,QString ip,QString name);
    void Send_Msg(QString text,QString id,QString name);
    void doDisconnect();
    void sendtxt(QByteArray data,qint64 size,QString filename);
private:
    QTcpSocket *g_t = nullptr;//g_t现在要赋初值空值不然就会崩溃

signals:
    void connectOk();
    void over();
    void sendtext(QString text,int parts);

    void pur(int percent);
};



#endif // RECMSG_H
