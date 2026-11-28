#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QColorDialog>
#include <QFileDialog>
#include <QFontDialog>
#include <QMessageBox>

MainWindow::MainWindow(QString id,QString name, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_clientId = id;
    m_nickName = name;
    ui->idLine->setText(m_clientId);
    ui->nameLine->setText(m_nickName);
    ui->idLine->setReadOnly(true);
    ui->nameLine->setReadOnly(true);
    m_status = new QLabel;
    m_status->setPixmap(QPixmap(":/2").scaled(20,20));
    ui->DisConnect->setEnabled(false);
    ui->statusbar->addWidget(new QLabel("连接状态："));
    ui->statusbar->addWidget(m_status);
    ui->ipLine->setText("127.0.0.1");
    ui->portLine->setText("8888");
    ui->SendMsg->setEnabled(false);
    ui->progressBar->setValue(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_SetConnect_clicked()
{

    if(worker != nullptr){
        return;
    }
    //注意顺序先判断是否有已创建再决定是否发送信号
    QString ip = ui->ipLine->text();
    unsigned short port = ui->portLine->text().toUShort();
    QString name = ui->nameLine->text();
    t = new QThread;
    worker = new RecMsg;


    //创建局部变量防止多次快速链接导致成员变量更改导致崩溃
    QThread *thread_tem = t;
    RecMsg *w = worker;
    w->moveToThread(thread_tem);

    connect(this,&MainWindow::start_connect,w,&RecMsg::startconnect);

    connect(this,&MainWindow::readysend,w,&RecMsg::Send_Msg);

    connect(this,&MainWindow::sendDisconnect,w,&RecMsg::doDisconnect);

    connect(w,&RecMsg::connectOk,this,[=](){
        m_status->setPixmap(QPixmap(":/1").scaled(20,20));
        ui->SetConnect->setEnabled(false);
        ui->DisConnect->setEnabled(true);
        ui->SendMsg->setEnabled(true);//只有连接成功了再开始可以发送
        QMessageBox::information(this,"连接成功","成功连接服务器！");
    });
    // over信号来自子线程，当前lambda运行在主线程
    // 让子线程执行worker->deleteLater，任务投递到worker所属子线程
    connect(w, &RecMsg::over, w, &QObject::deleteLater, Qt::QueuedConnection);

    connect(w,&RecMsg::destroyed,this,[thread_tem](){
        thread_tem->exit();//要等worker delete删除后再退出子线程不然可能崩溃报错
    });

    connect(thread_tem,&QThread::finished,this,[this,thread_tem](){
        thread_tem->deleteLater();
        if (this->t != thread_tem) return;
        ui->SendMsg->setEnabled(false);
        ui->SetConnect->setEnabled(true);
        m_status->setPixmap(QPixmap(":/2").scaled(20,20));
        ui->DisConnect->setEnabled(false);
        t = nullptr;
        worker = nullptr;
    });

    connect(w,&RecMsg::sendtext,this,[=](QString text,int parts){
        if(parts == 9){
            ui->MsgText->setTextColor(Qt::black);
            ui->MsgText->append(text);
        }
        if(parts == 111){
            ui->FileText->setText(text);
        }
        if(parts != 3 && parts !=9){
            ui->MsgText->setTextColor(Qt::red);
            ui->MsgText->append(text);
        }

        else{
            ui->MsgText->setTextColor(Qt::black);
            ui->MsgText->append(text);
        }

    });

    //写了线程一定要启动！！！
    thread_tem->start();
    emit start_connect(port,ip,name);//必须先绑定了再去发射！！！
}

void MainWindow::on_DisConnect_clicked()
{
    if(worker == nullptr) return;
    emit sendDisconnect();
}

void MainWindow::on_SendMsg_clicked()
{
    if(worker == nullptr) return;
    if(ui->nameLine->text().isEmpty() || ui->idLine->text().isEmpty()){
        QMessageBox::warning(this,"警告","当前ID或用户名为空");
        return;
    }
    if(ui->SendLine->text().isEmpty()){
        QMessageBox::warning(this,"警告","消息栏为空，无法发送消息");
        return;
    }
    QString text = ui->SendLine->text();
    QString id = ui->idLine->text();
    QString name = ui->nameLine->text();
    //ui->MsgText->append("我说：" + text);
    emit readysend(text,id,name);
}


void MainWindow::on_opentxt_clicked()
{
    QString filepath = QFileDialog::getOpenFileName(this,"打开",
                                                    "D:\\2026code\\StoreSales",
                                                    "txt文件(*.txt)");
    if(filepath.isEmpty()) return;
    QString cur_path = filepath;
    QFile openfile(cur_path);
    if(!openfile.open(QIODevice::ReadOnly | QIODevice::Text)){
        QMessageBox::critical(this,"警告","无法打开文件");
        return;
    }

    QTextStream stream_open(&openfile);
    stream_open.setCodec("UTF-8");
    QString txt = stream_open.readAll();
    ui->FileText->setPlainText(txt);
    openfile.close();
}

void MainWindow::on_cfont_clicked()
{
    if(ui->FileText->document()->isEmpty()){
        QMessageBox::critical(this,"错误","文本框没有文字可修改");
        return;
    }
    bool ok;
    QColor color = QColorDialog::getColor(Qt::black,this,"选择颜色");
    QFont font = QFontDialog::getFont(&ok,this);
    ui->FileText->selectAll();
    ui->FileText->setTextColor(color);
    ui->FileText->setCurrentFont(font);
}

void MainWindow::on_SendFile_clicked()
{
    QString filepath = QFileDialog::getOpenFileName(this,"打开",
                                                    "D:\\2026code\\StoreSales",
                                                    "txt文件(*.txt)");
    t2 = new QThread;
    worker2 = new SnedFile;
    QThread *temp_send = t2;
    SnedFile * temp_work = worker2;
    temp_work->moveToThread(temp_send);
    connect(this,&MainWindow::sendfile,temp_work,&SnedFile::startsend);
    connect(temp_work,&SnedFile::transit,temp_work,&QObject::deleteLater);
    connect(temp_work,&QObject::destroyed,temp_send,&QThread::quit);
    connect(temp_send,&QThread::finished,temp_send,&QObject::deleteLater);
    connect(temp_work,&SnedFile::transit,worker,&RecMsg::sendtxt,Qt::QueuedConnection);
    connect(worker,&RecMsg::pur,ui->progressBar,&QProgressBar::setValue,Qt::QueuedConnection);
    connect(temp_work,&QObject::destroyed,this,[=](){
        worker2 = nullptr;
        t2 = nullptr;
    });
    temp_send->start();
    connect(temp_send, &QThread::started, temp_work, [=](){
       emit sendfile(filepath);
    });
}
