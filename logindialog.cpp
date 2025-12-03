#include "logindialog.h"
#include "ui_logindialog.h"

loginDialog::loginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::loginDialog)
{
    ui->setupUi(this);

     //窗口模式
    setWindowTitle("登录&注册");
    //窗口默认注册
    ui->tw_page->setCurrentIndex(1);
}

loginDialog::~loginDialog()
{
    delete ui;
}

#include<QMessageBox>
#include<QRegExp>
void loginDialog::on_pb_login_register_clicked()
{
     //注册信息采集
    QString tel = ui->le_tel_register->text();
    QString password = ui->le_password_register->text();
    QString confirm = ui->le_confirm_register->text();
    QString name = ui->le_name_register->text();

    QString tmpName = name;
    //过滤
    //查看是否输入为空
    if(tel.isEmpty()||password.isEmpty()||confirm.isEmpty()||name.isEmpty()||tmpName.remove(" ").isEmpty()){
        QMessageBox::about(this,"提示","输入内容，不能为空");
        return;
    }
    //手机号是否过长 - 正则表达式
    QRegExp exp("^1[356789][0-9]\{9\}$");
    bool res = exp.exactMatch(tel);
    if(!res){
        QMessageBox::about(this,"提示","手机号非法");
        return;
    }

    //密码是否过长
    if(password.size() > 20){
        QMessageBox::about(this,"提示","密码输入过长，小于20");
        return;
    }
    //密码确认要一致
    if(confirm != password){
        QMessageBox::about(this,"提示","两次输入不一致");
        return;
    }
    //昵称 是否过长、是否敏感
    if(name.size() > 10){
        QMessageBox::about(this,"提示","名字输入过长，小于10");
        return;
    }
    //发信号
    Q_EMIT SIG_registerCommit(tel,password,name);
}


void loginDialog::on_pb_login_clicked()
{
    //登录信息采集
   QString tel = ui->le_tel_register->text();
   QString password = ui->le_password_register->text();

   //过滤
   //查看是否输入为空
   if(tel.isEmpty()||password.isEmpty()){
       QMessageBox::about(this,"提示","输入内容，不能为空");
       return;
   }
   //手机号是否过长 - 正则表达式
   QRegExp exp("^1[356789][0-9]\{9\}$");
   bool res = exp.exactMatch(tel);
   if(!res){
       QMessageBox::about(this,"提示","手机号非法");
       return;
   }

   //密码是否过长
   if(password.size() > 20){
       QMessageBox::about(this,"提示","密码输入过长，小于20");
       return;
   }

   //发信号
   Q_EMIT SIG_loginCommit(tel,password);
}


void loginDialog::on_pb_clear_register_clicked()
{
    ui->le_tel_register->setText("");
    ui->le_password_register->setText("");
    ui->le_confirm_register->setText("");
    ui->le_name_register->setText("");
}


void loginDialog::on_pb_clear_clicked()
{
    ui->le_tel->setText("");
    ui->le_password->setText("");
}

