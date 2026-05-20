#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginWindow; }
QT_END_NAMESPACE

class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

    QString getSelectedRole() const { return currentRole; }
    int getUserId() const { return currentUserId; }

private slots:
    void onLoginClicked();
    void onRegisterClicked(); // Слот для регистрации

private:
    Ui::LoginWindow *ui;
    QString currentRole;
    int currentUserId = -1; // Сохраняем ID того, кто вошел
};

#endif
