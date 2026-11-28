#include "snedfile.h"

#include <QFileInfo>
#include <QFile>
#include <QDebug>
SnedFile::SnedFile(QObject *parent) : QObject(parent)
{

}

void SnedFile::startsend(QString path)
{
    QFile file(path);
    if(!file.open(QIODevice::ReadOnly)) return;
    QFileInfo info(path);
    qint64 size = info.size();
    QByteArray filedata = file.readAll();
    file.close();
    //qDebug()<<"读完文件，size="<<size;
    emit transit(filedata,size,info.fileName());
    //qDebug()<<"已经emit transit信号";

}
