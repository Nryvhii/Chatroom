#ifndef LOG_IN_H
#define LOG_IN_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
namespace Ui {
class Log_In;
}

class Log_In : public QDialog
{
    Q_OBJECT

public:
    explicit Log_In(QWidget *parent = nullptr);
    ~Log_In();
    QString m_log_id;
    QString m_nickname;

private slots:
    void on_Log_in_clicked();

    void on_register_2_clicked();

private:
    Ui::Log_In *ui;

signals:
    void startcheck(QString account,QString pwd);
};

#endif // LOG_IN_H
