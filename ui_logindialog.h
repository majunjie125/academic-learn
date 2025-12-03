/********************************************************************************
** Form generated from reading UI file 'logindialog.ui'
**
** Created by: Qt User Interface Compiler version 5.12.11
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_loginDialog
{
public:
    QTabWidget *tw_page;
    QWidget *tab_login;
    QTabWidget *tw_page_100;
    QWidget *tab_login_100;
    QPushButton *pb_login;
    QPushButton *pb_clear;
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QLabel *lb_tel;
    QLineEdit *le_tel;
    QLabel *lb_password;
    QLineEdit *le_password;
    QWidget *tab_register_100;
    QWidget *tab_register;
    QPushButton *pb_clear_register;
    QWidget *layoutWidget_2;
    QGridLayout *gridLayout_3;
    QLabel *lb_tel_register;
    QLineEdit *le_password_register;
    QLabel *lb_name_register;
    QLabel *lb_password_register;
    QLabel *lb_confirm_register;
    QLineEdit *le_tel_register;
    QLineEdit *le_confirm_register;
    QLineEdit *le_name_register;
    QPushButton *pb_login_register;
    QLabel *pb_icon;

    void setupUi(QDialog *loginDialog)
    {
        if (loginDialog->objectName().isEmpty())
            loginDialog->setObjectName(QString::fromUtf8("loginDialog"));
        loginDialog->resize(632, 321);
        loginDialog->setMinimumSize(QSize(632, 321));
        loginDialog->setMaximumSize(QSize(632, 321));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(10);
        loginDialog->setFont(font);
        tw_page = new QTabWidget(loginDialog);
        tw_page->setObjectName(QString::fromUtf8("tw_page"));
        tw_page->setGeometry(QRect(310, 30, 301, 261));
        tw_page->setFont(font);
        tw_page->setStyleSheet(QString::fromUtf8("QTabWidget {\n"
"    border: 1px solid #000000; /* 1\345\203\217\347\264\240\345\256\275\347\232\204\351\273\221\350\211\262\345\256\236\347\272\277\350\276\271\346\241\206 */\n"
"}\n"
"QTabWidget::pane {\n"
"    border: 1px solid #000000; /* \346\240\207\347\255\276\351\241\265\345\206\205\345\256\271\345\214\272\345\237\237\347\232\204\350\276\271\346\241\206\357\274\214\344\270\216\346\225\264\344\275\223\350\276\271\346\241\206\344\277\235\346\214\201\344\270\200\350\207\264 */\n"
"    top: -1px; /* \350\260\203\346\225\264\344\270\216\346\240\207\347\255\276\346\240\217\347\232\204\345\236\202\347\233\264\351\227\264\351\232\231\357\274\214\344\275\277\350\276\271\346\241\206\350\241\224\346\216\245\346\233\264\350\207\252\347\204\266 */\n"
"}"));
        tab_login = new QWidget();
        tab_login->setObjectName(QString::fromUtf8("tab_login"));
        tw_page_100 = new QTabWidget(tab_login);
        tw_page_100->setObjectName(QString::fromUtf8("tw_page_100"));
        tw_page_100->setGeometry(QRect(0, -30, 301, 291));
        tw_page_100->setFont(font);
        tw_page_100->setStyleSheet(QString::fromUtf8("QTabWidget {\n"
"    border: 1px solid #000000; /* 1\345\203\217\347\264\240\345\256\275\347\232\204\351\273\221\350\211\262\345\256\236\347\272\277\350\276\271\346\241\206 */\n"
"}\n"
"QTabWidget::pane {\n"
"    border: 1px solid #000000; /* \346\240\207\347\255\276\351\241\265\345\206\205\345\256\271\345\214\272\345\237\237\347\232\204\350\276\271\346\241\206\357\274\214\344\270\216\346\225\264\344\275\223\350\276\271\346\241\206\344\277\235\346\214\201\344\270\200\350\207\264 */\n"
"    top: -1px; /* \350\260\203\346\225\264\344\270\216\346\240\207\347\255\276\346\240\217\347\232\204\345\236\202\347\233\264\351\227\264\351\232\231\357\274\214\344\275\277\350\276\271\346\241\206\350\241\224\346\216\245\346\233\264\350\207\252\347\204\266 */\n"
"}"));
        tab_login_100 = new QWidget();
        tab_login_100->setObjectName(QString::fromUtf8("tab_login_100"));
        pb_login = new QPushButton(tab_login_100);
        pb_login->setObjectName(QString::fromUtf8("pb_login"));
        pb_login->setGeometry(QRect(200, 210, 75, 23));
        pb_clear = new QPushButton(tab_login_100);
        pb_clear->setObjectName(QString::fromUtf8("pb_clear"));
        pb_clear->setGeometry(QRect(110, 210, 75, 23));
        layoutWidget = new QWidget(tab_login_100);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 30, 271, 91));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        lb_tel = new QLabel(layoutWidget);
        lb_tel->setObjectName(QString::fromUtf8("lb_tel"));

        gridLayout->addWidget(lb_tel, 0, 0, 1, 1);

        le_tel = new QLineEdit(layoutWidget);
        le_tel->setObjectName(QString::fromUtf8("le_tel"));

        gridLayout->addWidget(le_tel, 0, 1, 1, 1);

        lb_password = new QLabel(layoutWidget);
        lb_password->setObjectName(QString::fromUtf8("lb_password"));

        gridLayout->addWidget(lb_password, 1, 0, 1, 1);

        le_password = new QLineEdit(layoutWidget);
        le_password->setObjectName(QString::fromUtf8("le_password"));
        le_password->setEchoMode(QLineEdit::Password);

        gridLayout->addWidget(le_password, 1, 1, 1, 1);

        tw_page_100->addTab(tab_login_100, QString());
        tab_register_100 = new QWidget();
        tab_register_100->setObjectName(QString::fromUtf8("tab_register_100"));
        tw_page_100->addTab(tab_register_100, QString());
        tw_page->addTab(tab_login, QString());
        tab_register = new QWidget();
        tab_register->setObjectName(QString::fromUtf8("tab_register"));
        pb_clear_register = new QPushButton(tab_register);
        pb_clear_register->setObjectName(QString::fromUtf8("pb_clear_register"));
        pb_clear_register->setGeometry(QRect(120, 200, 75, 23));
        layoutWidget_2 = new QWidget(tab_register);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(10, 30, 271, 141));
        gridLayout_3 = new QGridLayout(layoutWidget_2);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        lb_tel_register = new QLabel(layoutWidget_2);
        lb_tel_register->setObjectName(QString::fromUtf8("lb_tel_register"));

        gridLayout_3->addWidget(lb_tel_register, 0, 0, 1, 1);

        le_password_register = new QLineEdit(layoutWidget_2);
        le_password_register->setObjectName(QString::fromUtf8("le_password_register"));
        le_password_register->setEchoMode(QLineEdit::Password);

        gridLayout_3->addWidget(le_password_register, 1, 1, 1, 1);

        lb_name_register = new QLabel(layoutWidget_2);
        lb_name_register->setObjectName(QString::fromUtf8("lb_name_register"));

        gridLayout_3->addWidget(lb_name_register, 3, 0, 1, 1);

        lb_password_register = new QLabel(layoutWidget_2);
        lb_password_register->setObjectName(QString::fromUtf8("lb_password_register"));

        gridLayout_3->addWidget(lb_password_register, 1, 0, 1, 1);

        lb_confirm_register = new QLabel(layoutWidget_2);
        lb_confirm_register->setObjectName(QString::fromUtf8("lb_confirm_register"));

        gridLayout_3->addWidget(lb_confirm_register, 2, 0, 1, 1);

        le_tel_register = new QLineEdit(layoutWidget_2);
        le_tel_register->setObjectName(QString::fromUtf8("le_tel_register"));

        gridLayout_3->addWidget(le_tel_register, 0, 1, 1, 1);

        le_confirm_register = new QLineEdit(layoutWidget_2);
        le_confirm_register->setObjectName(QString::fromUtf8("le_confirm_register"));
        le_confirm_register->setEchoMode(QLineEdit::Password);

        gridLayout_3->addWidget(le_confirm_register, 2, 1, 1, 1);

        le_name_register = new QLineEdit(layoutWidget_2);
        le_name_register->setObjectName(QString::fromUtf8("le_name_register"));

        gridLayout_3->addWidget(le_name_register, 3, 1, 1, 1);

        pb_login_register = new QPushButton(tab_register);
        pb_login_register->setObjectName(QString::fromUtf8("pb_login_register"));
        pb_login_register->setGeometry(QRect(210, 200, 75, 23));
        tw_page->addTab(tab_register, QString());
        pb_icon = new QLabel(loginDialog);
        pb_icon->setObjectName(QString::fromUtf8("pb_icon"));
        pb_icon->setGeometry(QRect(20, 30, 281, 281));
        pb_icon->setPixmap(QPixmap(QString::fromUtf8(":/images/logo.ico")));
        pb_icon->setScaledContents(true);
        QWidget::setTabOrder(le_tel_register, le_password_register);
        QWidget::setTabOrder(le_password_register, le_confirm_register);
        QWidget::setTabOrder(le_confirm_register, le_name_register);
        QWidget::setTabOrder(le_name_register, pb_clear_register);
        QWidget::setTabOrder(pb_clear_register, pb_login_register);
        QWidget::setTabOrder(pb_login_register, le_tel);
        QWidget::setTabOrder(le_tel, le_password);
        QWidget::setTabOrder(le_password, pb_clear);
        QWidget::setTabOrder(pb_clear, pb_login);
        QWidget::setTabOrder(pb_login, tw_page);
        QWidget::setTabOrder(tw_page, tw_page_100);

        retranslateUi(loginDialog);

        tw_page->setCurrentIndex(1);
        tw_page_100->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(loginDialog);
    } // setupUi

    void retranslateUi(QDialog *loginDialog)
    {
        loginDialog->setWindowTitle(QApplication::translate("loginDialog", "Dialog", nullptr));
        pb_login->setText(QApplication::translate("loginDialog", "\347\231\273\345\275\225", nullptr));
        pb_clear->setText(QApplication::translate("loginDialog", "\346\270\205\347\251\272", nullptr));
        lb_tel->setText(QApplication::translate("loginDialog", "\346\211\213\346\234\272\345\217\267", nullptr));
        le_tel->setText(QApplication::translate("loginDialog", "13312341234", nullptr));
        lb_password->setText(QApplication::translate("loginDialog", "\345\257\206\347\240\201", nullptr));
        le_password->setText(QApplication::translate("loginDialog", "123456", nullptr));
        tw_page_100->setTabText(tw_page_100->indexOf(tab_login_100), QApplication::translate("loginDialog", "\347\231\273\345\275\225", nullptr));
        tw_page_100->setTabText(tw_page_100->indexOf(tab_register_100), QApplication::translate("loginDialog", "\346\263\250\345\206\214", nullptr));
        tw_page->setTabText(tw_page->indexOf(tab_login), QApplication::translate("loginDialog", "\347\231\273\345\275\225", nullptr));
        pb_clear_register->setText(QApplication::translate("loginDialog", "\346\270\205\347\251\272", nullptr));
        lb_tel_register->setText(QApplication::translate("loginDialog", "\346\211\213\346\234\272\345\217\267", nullptr));
        le_password_register->setText(QApplication::translate("loginDialog", "123456", nullptr));
        lb_name_register->setText(QApplication::translate("loginDialog", "\346\230\265\347\247\260", nullptr));
        lb_password_register->setText(QApplication::translate("loginDialog", "\345\257\206\347\240\201", nullptr));
        lb_confirm_register->setText(QApplication::translate("loginDialog", "\347\241\256\350\256\244", nullptr));
        le_tel_register->setText(QApplication::translate("loginDialog", "13312341234", nullptr));
        le_confirm_register->setText(QApplication::translate("loginDialog", "123456", nullptr));
        le_name_register->setText(QApplication::translate("loginDialog", "\351\251\254\344\277\212\346\235\260", nullptr));
        pb_login_register->setText(QApplication::translate("loginDialog", "\346\263\250\345\206\214", nullptr));
        tw_page->setTabText(tw_page->indexOf(tab_register), QApplication::translate("loginDialog", "\346\263\250\345\206\214", nullptr));
        pb_icon->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class loginDialog: public Ui_loginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H
