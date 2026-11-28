#include "log_in.h"
#include "ui_log_in.h"
#include <QDebug>
#include "register.h"

Log_In::Log_In(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Log_In)
{
    ui->setupUi(this);
}

Log_In::~Log_In()
{
    delete ui;
}


void Log_In::on_Log_in_clicked()
{
    QString account = ui->account_line->text();
    QString pwd = ui->pwd_Line->text();
    if(account.isEmpty() || pwd.isEmpty()){
        QMessageBox::warning(this,"错误","账号密码不能为空！");
        return;
    }
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("chatroom");
    db.setUserName("root");
    db.setPassword("4561239");
    if(!db.open()) {
        qDebug() << "数据库无法连接！";
        return;
    }

    QString sql = "SELECT client_id,nickname FROM user WHERE account = ? AND password = ?";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,account);
    query.bindValue(1,pwd);
    bool ok = query.exec();
    if(!ok){
        qDebug() << "查询出错！" << query.lastError().text();
        db.close();
        db.removeDatabase(QSqlDatabase::defaultConnection);
        return;
    }

    if(query.next()){
        m_log_id = query.value("client_id").toString();
        m_nickname = query.value("nickname").toString();
        db.close();
        this->accept();
    }
    else{
        QMessageBox::warning(this,"错误","账号或密码名不正确！");
        db.close();
        db.removeDatabase(QSqlDatabase::defaultConnection);
    }
}

void Log_In::on_register_2_clicked()
{
    Register r;
    r.setWindowTitle("注册");
    int ret = r.exec();
}
