#include "mainwindow.h"
#include "loginwindow.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QSettings>
#include <QCoreApplication>
#include <QMessageBox>
#include <QSqlError>

bool connectToDatabase() {
    QString configPath = QCoreApplication::applicationDirPath() + "/config.ini";
    QSettings settings(configPath, QSettings::IniFormat);

    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(settings.value("Database/Host", "localhost").toString());
    db.setPort(settings.value("Database/Port", 5432).toInt());
    db.setDatabaseName(settings.value("Database/DatabaseName", "rental_db").toString());
    db.setUserName(settings.value("Database/User", "postgres").toString());
    db.setPassword(settings.value("Database/Password", "").toString());

    return db.open();
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Сначала подключаемся к БД
    if (!connectToDatabase()) {
        QMessageBox::critical(nullptr, "Ошибка", "Нет связи с БД!");
        return -1;
    }

    LoginWindow login;
    if (login.exec() == QDialog::Accepted) {
        // Передаем роль и ID пользователя в главное окно
        MainWindow w(login.getSelectedRole(), login.getUserId());
        w.show();
        return a.exec();
    }
    return 0;
}
