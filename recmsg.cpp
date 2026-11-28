#include "recmsg.h"
#include <QHostAddress>
#include <QTcpSocket>

RecMsg::RecMsg(QObject *parent) : QObject(parent)
{

}


void RecMsg::startconnect(unsigned short port, QString ip,QString name)
{
    //判断原来的g_t是否有在连接不然就要把他置为空
    if(g_t != nullptr){
        g_t->disconnectFromHost();
        g_t->deleteLater();
        g_t = nullptr;
    }
    QTcpSocket *m_t = new QTcpSocket;
    g_t = m_t;
    m_t->connectToHost(QHostAddress(ip),port);
    //合并connect两个槽函数
    connect(m_t,&QTcpSocket::connected,this,[=](){
        connectOk();
        QString sendnick = QString("nick:%1").arg(name);
        m_t->write(sendnick.toUtf8() + "\n");
    });
    connect(m_t,&QTcpSocket::disconnected,this,[=](){
        m_t->close();
        m_t->deleteLater();
        if(g_t == m_t) g_t = nullptr;
        emit over();
    });
    connect(m_t,&QTcpSocket::readyRead,this,[=](){

        QByteArray sendtxt = m_t->property("txt").toByteArray();
        int status = m_t->property("status").toInt();
        qint64 txtsize = m_t->property("txtsize").toLongLong();
        while(m_t->canReadLine()){
            QByteArray data = m_t->readLine().trimmed();
            QString recvMsg = QString::fromUtf8(data);
            if(recvMsg.startsWith("File:")){
                QStringList head = recvMsg.mid(5).split("|");
                if(head.size() < 2) continue;
                qint64 txt_size = head[1].toLongLong();
                m_t->setProperty("txtsize",txt_size);
                m_t->setProperty("status",1);
                m_t->setProperty("txt",QByteArray());
                status = 1;
                break;
            }
            if(status == 0){
            QStringList parts = recvMsg.split("|");
            if(parts.size() != 3){
            if(recvMsg.startsWith('@')){
                emit sendtext(recvMsg,9);
                continue;
            }
            else{
                emit sendtext(recvMsg,parts.size());
                continue;
            }

        }

            QString cid = parts[0];

            QString cname = parts[1];

            QString ctext = parts[2];

            QString text = QString("%2说:%3").arg(cname,ctext);

            emit sendtext(text,parts.size());
        }

        }

        if(status == 1){
            qint64 size = m_t->property("txtsize").toLongLong();
            QByteArray buf = m_t->property("txt").toByteArray();
            buf += m_t->readAll();
            if(buf.size() >= size){
                emit sendtext(QString::fromUtf8(buf),111);
                m_t->setProperty("status",0);
                m_t->setProperty("txt",QByteArray());
                m_t->setProperty("txtsize",0);
            }
            else{
                m_t->setProperty("txt", buf);
            }
        }
    });
    //连接失败也要delete m_t不然再次连接也会崩溃
    connect(m_t, static_cast<void (QTcpSocket::*)(QAbstractSocket::SocketError)>(&QTcpSocket::error),
    this, [=](QAbstractSocket::SocketError){
        m_t->close();
        m_t->deleteLater();
        if(g_t == m_t) g_t = nullptr;
        emit over();

    });
}

void RecMsg::Send_Msg(QString text,QString id,QString name)
{
    if(g_t == nullptr || g_t->state() != QTcpSocket::ConnectedState)
            return;
    QString pack;
    if(text.startsWith('@')){
        int spacepos = text.indexOf(" ");
        if(spacepos == -1){
            emit sendtext("提示：私聊格式错误，正确格式：@昵称 内容",9);
            return;
        }
        QString target = text.mid(1,spacepos - 1);
        QString context = text.mid(spacepos + 1);
        pack = QString("@%1 %2").arg(target,context);
        g_t->write(pack.toUtf8() + "\n");
    }
    else{
        pack = QString("%1|%2|%3").arg(id,name,text);
        g_t->write(pack.toUtf8() + "\n");

    }

}

void RecMsg::doDisconnect()
{
    if(g_t == nullptr){
        return;
    }
    if(g_t->state() == QTcpSocket::ConnectedState){
        g_t->disconnectFromHost();
    }
}

void RecMsg::sendtxt(QByteArray data, qint64 size,QString filename)
{
    if(!g_t || g_t->state() !=QTcpSocket::ConnectedState) return;
    QString fileHeader = QString("File:%1|%2\n").arg(filename,size);
    g_t->write(fileHeader.toUtf8());
    const  qint64 blocksize = 4096;
    qint64 sent = 0;
    while(sent < data.size()){
        qint64 remain = data.size() - sent;
        qint64 cur_len = qMin(blocksize,remain);
        QByteArray block = data.mid(sent,cur_len);
        g_t->write(block);
        sent += cur_len;
        int percent = sent * 100 / size;
        qDebug()<<"percent:"<<percent;
        emit pur(percent);
    }
}
