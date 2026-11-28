#ifndef REGISTER_H
#define REGISTER_H

#include <QDialog>

namespace Ui {
class Register;
}

class Register : public QDialog
{
    Q_OBJECT

public:
    explicit Register(QWidget *parent = nullptr);
    ~Register();

private slots:
    void on_Yes_rgi_clicked();

private:
    Ui::Register *ui;
    QString account;
    QString password;
    QString nickname;
};

#endif // REGISTER_H
