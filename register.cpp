#include "register.h"
#include "ui_register.h"
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>
Register::Register(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Register)
{
    ui->setupUi(this);
}

Register::~Register()
{
    delete ui;
}

void Register::on_Yes_rgi_clicked()
{
    account = ui->account_Line_rgi->text();
    password = ui->pwd_Line_rgi->text();
    nickname = ui->nickname_Line_rgi->text();
    if(account.isEmpty() || password.isEmpty() || nickname.isEmpty()){
        QMessageBox::warning(this,"警告","请正确输入信息");
        return;
    }
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("chatroom");
    db.setUserName("root");
    db.setPassword("4561239");
    if(!db.open()){
        qDebug() << "无法连接数据库";
        return;
    }

    QString sql = "SELECT account,nickname FROM user WHERE account = ? OR nickname = ?";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,account);
    query.bindValue(1,nickname);
    bool ok = query.exec();
    if(!ok){
        qDebug() << "查询错误" << query.lastError().text();
    }
    if(query.next()){
        QString db_acc = query.value("account").toString();
        QString db_name = query.value("nickname").toString();
        if(db_acc == account){
            QMessageBox::information(this,"错误","该账号已存在，请勿重复注册！");

        }
        if(db_name == nickname){
            QMessageBox::information(this,"错误","该昵称已存在，请更换名字！");

        }
        return;
        db.close();
        db.removeDatabase(QSqlDatabase::defaultConnection);
    }
    else{
        QMessageBox::StandardButton rst = ( QMessageBox::question(this,"注册准备","请问您是否要注册？",
                                                                  QMessageBox::Yes | QMessageBox::No,
                                                                  QMessageBox::Yes));
        if(rst == QMessageBox::Yes){
            QString insert = "INSERT INTO user(account,password,nickname) VALUES(?,?,?)";
            QSqlQuery query2;
            query2.prepare(insert);
            query2.bindValue(0,account);
            query2.bindValue(1,password);
            query2.bindValue(2,nickname);
            if(query2.exec()){
                QMessageBox::information(this,"Success","您已成功注册");
                this->close();
            }
            else{
                QMessageBox::warning(this,"Error","注册失败" + query2.lastError().text());
            }
            db.close();
            db.removeDatabase(QSqlDatabase::defaultConnection);
        }
        if(rst == QMessageBox::No){
            db.close();
            db.removeDatabase(QSqlDatabase::defaultConnection);
            return;
        }
    }
}
