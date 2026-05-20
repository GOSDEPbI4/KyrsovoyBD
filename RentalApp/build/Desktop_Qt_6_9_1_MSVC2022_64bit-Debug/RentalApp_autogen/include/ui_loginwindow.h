/********************************************************************************
** Form generated from reading UI file 'loginwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWINDOW_H
#define UI_LOGINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginWindow
{
public:
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QComboBox *comboRole;
    QLineEdit *editLogin;
    QLineEdit *editPassword;
    QPushButton *btnLogin;
    QPushButton *btnRegister;
    QWidget *widget1;
    QVBoxLayout *verticalLayout_2;
    QLabel *label;
    QLabel *label_3;
    QLabel *label_2;

    void setupUi(QDialog *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName("LoginWindow");
        LoginWindow->resize(406, 208);
        LoginWindow->setSizeGripEnabled(true);
        widget = new QWidget(LoginWindow);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(120, 10, 271, 191));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        comboRole = new QComboBox(widget);
        comboRole->setObjectName("comboRole");

        verticalLayout->addWidget(comboRole);

        editLogin = new QLineEdit(widget);
        editLogin->setObjectName("editLogin");

        verticalLayout->addWidget(editLogin);

        editPassword = new QLineEdit(widget);
        editPassword->setObjectName("editPassword");
        editPassword->setEchoMode(QLineEdit::EchoMode::Password);

        verticalLayout->addWidget(editPassword);

        btnLogin = new QPushButton(widget);
        btnLogin->setObjectName("btnLogin");

        verticalLayout->addWidget(btnLogin);

        btnRegister = new QPushButton(widget);
        btnRegister->setObjectName("btnRegister");

        verticalLayout->addWidget(btnRegister);

        widget1 = new QWidget(LoginWindow);
        widget1->setObjectName("widget1");
        widget1->setGeometry(QRect(30, 20, 91, 91));
        verticalLayout_2 = new QVBoxLayout(widget1);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget1);
        label->setObjectName("label");

        verticalLayout_2->addWidget(label);

        label_3 = new QLabel(widget1);
        label_3->setObjectName("label_3");
        label_3->setTextFormat(Qt::TextFormat::PlainText);

        verticalLayout_2->addWidget(label_3);

        label_2 = new QLabel(widget1);
        label_2->setObjectName("label_2");

        verticalLayout_2->addWidget(label_2);


        retranslateUi(LoginWindow);

        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QDialog *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "Dialog", nullptr));
        comboRole->setProperty("\320\220\320\264\320\274\320\270\320\275\320\270\321\201\321\202\321\200\320\260\321\202\320\276\321\200", QVariant(QString()));
        comboRole->setProperty("\320\222\320\273\320\260\320\264\320\265\320\273\320\265\321\206", QVariant(QString()));
        comboRole->setProperty("\320\220\321\200\320\265\320\275\320\264\320\260\321\202\320\276\321\200", QVariant(QString()));
        btnLogin->setText(QCoreApplication::translate("LoginWindow", "\320\222\320\276\320\271\321\202\320\270", nullptr));
        btnRegister->setText(QCoreApplication::translate("LoginWindow", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217 \320\272\320\260\320\272 \320\260\321\200\320\265\320\275\320\264\320\260\321\202\320\276\321\200\320\260", nullptr));
        label->setText(QCoreApplication::translate("LoginWindow", "\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \321\200\320\276\320\273\321\214", nullptr));
        label_3->setText(QCoreApplication::translate("LoginWindow", "\320\237\320\276\321\207\321\202\320\260(\320\273\320\276\320\263\320\270\320\275)", nullptr));
        label_2->setText(QCoreApplication::translate("LoginWindow", "\320\237\320\260\321\200\320\276\320\273\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWINDOW_H
