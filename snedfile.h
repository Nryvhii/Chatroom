#ifndef SNEDFILE_H
#define SNEDFILE_H

#include <QObject>

class SnedFile : public QObject
{
    Q_OBJECT
public:
    explicit SnedFile(QObject *parent = nullptr);
    void startsend(QString path);

signals:
    void transit(QByteArray filedata,qint64 filesize,QString filename);

};

#endif // SNEDFILE_H
