#include "loginwindow.h"
#include "ui_loginwindow.h"
#include <QFormLayout>
#include <QLineEdit>
#include <QDialogButtonBox>

LoginWindow::LoginWindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Вход в систему");
    this->setFixedSize(400, 200);

    ui->comboRole->clear();
    ui->comboRole->addItems({"Администратор", "Владелец", "Арендатор"});

    connect(ui->btnLogin, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(ui->btnRegister, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
}

LoginWindow::~LoginWindow() { delete ui; }

void LoginWindow::onLoginClicked()
{
    QString role = ui->comboRole->currentText();
    QString login = ui->editLogin->text();
    QString pass = ui->editPassword->text();

    if (role == "Администратор" && login == "admin" && pass == "admin123") {
        currentRole = role;
        currentUserId = 0;
        accept();
        return;
    }

    // Проверка БД для Владельцев и Арендаторов
    QString tableName = (role == "Владелец") ? "Owners" : "Tenants";
    QString idField = (role == "Владелец") ? "owner_id" : "tenant_id";

    QSqlQuery q;
    q.prepare(QString("SELECT %1 FROM %2 WHERE email = :email AND user_password = :pass").arg(idField, tableName));
    q.bindValue(":email", login);
    q.bindValue(":pass", pass);

    if (q.exec() && q.next()) {
        currentUserId = q.value(0).toInt(); // Запоминаем ID пользователя из базы!
        currentRole = role;
        accept();
    } else {
        QMessageBox::warning(this, "Ошибка", "Неверный логин (Email) или пароль!");
    }
}

// ПРОГРАММНОЕ СОЗДАНИЕ ОКНА РЕГИСТРАЦИИ
void LoginWindow::onRegisterClicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle("Регистрация арендатора");
    QFormLayout form(&dlg);

    QLineEdit *nameEdit = new QLineEdit(&dlg);
    QLineEdit *phoneEdit = new QLineEdit(&dlg);
    QLineEdit *emailEdit = new QLineEdit(&dlg);
    QLineEdit *passportEdit = new QLineEdit(&dlg);
    QLineEdit *passEdit = new QLineEdit(&dlg);
    passEdit->setEchoMode(QLineEdit::Password);

    form.addRow("ФИО:", nameEdit);
    form.addRow("Телефон:", phoneEdit);
    form.addRow("Email (Логин):", emailEdit);
    form.addRow("Паспорт:", passportEdit);
    form.addRow("Пароль:", passEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dlg);
    form.addRow(&buttonBox);
    connect(&buttonBox, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
        QSqlQuery q;
        q.prepare("INSERT INTO Tenants (full_name, phone_number, email, passport_data, user_password) VALUES (?, ?, ?, ?, ?)");
        q.addBindValue(nameEdit->text());
        q.addBindValue(phoneEdit->text());
        q.addBindValue(emailEdit->text());
        q.addBindValue(passportEdit->text());
        q.addBindValue(passEdit->text());

        if (q.exec()) {
            QMessageBox::information(this, "Успех", "Арендатор зарегистрирован! Теперь вы можете войти.");
        } else {
            QMessageBox::critical(this, "Ошибка БД", q.lastError().text());
        }
    }
}
