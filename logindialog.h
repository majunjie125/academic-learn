#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

namespace Ui {
class loginDialog;
}

class loginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit loginDialog(QWidget *parent = nullptr);
    ~loginDialog();

signals:
    void SIG_registerCommit(QString tel,QString password,QString name);
    void SIG_loginCommit(QString tel,QString password);

private slots:
    void on_pb_login_register_clicked();

    void on_pb_clear_register_clicked();

    void on_pb_login_clicked();

    void on_pb_clear_clicked();

private:
    Ui::loginDialog *ui;
};

#endif // LOGINDIALOG_H
