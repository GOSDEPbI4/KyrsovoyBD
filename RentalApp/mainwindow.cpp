#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSqlQuery>
#include <QInputDialog>
#include <QDate>

MainWindow::MainWindow(QString role, int userId, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), userRole(role), currentUserId(userId)
{
    ui->setupUi(this);

    // Настройка рамки для фото
    ui->lblImagePreview->setFixedSize(300, 300);
    ui->lblImagePreview->setScaledContents(true);

    // Инициализация модели
    model = new QSqlRelationalTableModel(this);
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // Применение прав доступа
    applyPermissions();

    // Подключение всех кнопок интерфейса
    connect(ui->comboTables, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onTableChanged);
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainWindow::onAddRow);
    connect(ui->btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteRow);
    connect(ui->btnSave, &QPushButton::clicked, this, &MainWindow::onSaveChanges);
    connect(ui->editSearch, &QLineEdit::textChanged, this, &MainWindow::onSearch);
    connect(ui->btnBook, &QPushButton::clicked, this, &MainWindow::onBookObject);

    // Загрузка первой таблицы
    onTableChanged(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::applyPermissions()
{
    this->setWindowTitle(QString("Аренда жилья — Роль: %1").arg(userRole));
    ui->comboTables->clear();
    ui->btnBook->setVisible(false); // Прячем по умолчанию

    if (userRole == "Администратор") {
        ui->comboTables->addItems({"Владельцы", "Арендаторы", "Объекты недвижимости", "Договоры аренды"});
    }
    else if (userRole == "Владелец") {
        ui->comboTables->addItems({"Мои объекты", "Мои договоры"});
    }
    else if (userRole == "Арендатор") {
        ui->comboTables->addItems({"Каталог недвижимости", "Мои бронирования"});
    }
}

void MainWindow::onTableChanged(int index)
{
    model->clear();
    model->removeColumns(0, model->columnCount());
    model->setFilter(""); // Сброс старых фильтров

    QString tabName = ui->comboTables->currentText();

    if (tabName == "Владельцы") {
        model->setTable("owners");
        ui->lblImagePreview->hide();
    } else if (tabName == "Арендаторы") {
        model->setTable("tenants");
        ui->lblImagePreview->hide();
    } else if (tabName == "Объекты недвижимости" || tabName == "Мои объекты" || tabName == "Каталог недвижимости") {
        model->setTable("realestate");
        model->setRelation(1, QSqlRelation("owners", "owner_id", "full_name"));
        ui->lblImagePreview->show();

        if (userRole == "Владелец") {
            model->setFilter("realestate.owner_id = " + QString::number(currentUserId));
            ui->btnAdd->setVisible(true);
            ui->btnSave->setVisible(true);
        } else if (userRole == "Арендатор") {
            ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
            ui->btnAdd->setVisible(false);
            ui->btnDelete->setVisible(false);
            ui->btnSave->setVisible(false);
            ui->btnBook->setVisible(true);
        } else {
            // Администратор
            ui->btnAdd->setVisible(true);
            ui->btnDelete->setVisible(true);
            ui->btnSave->setVisible(true);
        }
    } else if (tabName == "Договоры аренды" || tabName == "Мои договоры" || tabName == "Мои бронирования") {
        model->setTable("contracts");
        model->setRelation(1, QSqlRelation("realestate", "object_id", "address"));
        model->setRelation(2, QSqlRelation("tenants", "tenant_id", "full_name"));
        ui->btnBook->setVisible(false);
        ui->lblImagePreview->hide();

        if (userRole == "Владелец") {
            model->setFilter("object_id IN (SELECT object_id FROM RealEstate WHERE owner_id = " + QString::number(currentUserId) + ")");
            ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
            ui->btnAdd->setVisible(false);
            ui->btnDelete->setVisible(false);
        } else if (userRole == "Арендатор") {
            model->setFilter("contracts.tenant_id = " + QString::number(currentUserId));
            ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
            ui->btnAdd->setVisible(false);
            ui->btnDelete->setVisible(false);
        }
    }

    model->select();
    setupTableView();
}

void MainWindow::setupTableView()
{
    ui->tableView->setModel(model);
    ui->tableView->setItemDelegate(new QSqlRelationalDelegate(ui->tableView));
    ui->tableView->hideColumn(0); // Прячем ID
    ui->tableView->resizeColumnsToContents();

    // Подключаем показ фото при клике
    connect(ui->tableView->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &MainWindow::onRowSelected);
}

// --- ВОССТАНОВЛЕННЫЕ CRUD ФУНКЦИИ ---

void MainWindow::onRowSelected()
{
    if (model->tableName() != "realestate") return;

    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        ui->lblImagePreview->clear();
        return;
    }

    int row = selectedRows.first().row();
    int photoColIndex = model->fieldIndex("photo_path");

    if (photoColIndex == -1) return;

    QString imagePath = model->data(model->index(row, photoColIndex)).toString();
    QString fullImagePath = QCoreApplication::applicationDirPath() + "/" + imagePath;

    QPixmap pixmap(fullImagePath);
    if (!pixmap.isNull()) {
        ui->lblImagePreview->setPixmap(pixmap);
    } else {
        ui->lblImagePreview->setText("Искал фото тут:\n" + fullImagePath);
    }
}

void MainWindow::onAddRow()
{
    model->insertRow(model->rowCount());
}

void MainWindow::onDeleteRow()
{
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Выберите строку для удаления!");
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение", "Удалить выбранную запись?",
                                                              QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        model->removeRow(selected.at(0).row());
        onSaveChanges();
    }
}

void MainWindow::onSaveChanges()
{
    if (model->submitAll()) {
        QMessageBox::information(this, "Успех", "Данные успешно сохранены.");
    } else {
        QMessageBox::critical(this, "Ошибка БД", model->lastError().text());
        model->revertAll();
    }
}

void MainWindow::onRevertChanges()
{
    model->revertAll();
}

void MainWindow::onSearch(const QString &text)
{
    if (text.isEmpty()) {
        model->setFilter("");
        // Если роли ограничены, нужно заново применить их фильтр после сброса поиска
        onTableChanged(ui->comboTables->currentIndex());
        return;
    }

    QString tableName = model->tableName();
    QString filterStr = "";

    if (tableName == "owners" || tableName == "tenants") {
        filterStr = QString("full_name ILIKE '%%1%' OR phone_number ILIKE '%%1%'").arg(text);
    } else if (tableName == "realestate") {
        filterStr = QString("address ILIKE '%%1%' OR object_type ILIKE '%%1%'").arg(text);
        if (userRole == "Владелец") {
            filterStr = QString("(%1) AND owner_id = %2").arg(filterStr).arg(currentUserId);
        }
    } else if (tableName == "contracts") {
        filterStr = QString("status ILIKE '%%1%'").arg(text);
        if (userRole == "Владелец") {
            filterStr = QString("(%1) AND object_id IN (SELECT object_id FROM RealEstate WHERE owner_id = %2)").arg(filterStr).arg(currentUserId);
        } else if (userRole == "Арендатор") {
            filterStr = QString("(%1) AND tenant_id = %2").arg(filterStr).arg(currentUserId);
        }
    }

    model->setFilter(filterStr);
    model->select();
}

void MainWindow::onBookObject()
{
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Выберите объект недвижимости для бронирования!");
        return;
    }

    int row = selected.at(0).row();
    int objectId = model->data(model->index(row, 0)).toInt();
    double price = model->data(model->index(row, 6)).toDouble();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение",
                                                              "Забронировать этот объект на месяц?\nЦена: " + QString::number(price) + " руб.",
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QSqlQuery q;
        q.prepare("INSERT INTO Contracts (object_id, tenant_id, date_start, date_end, monthly_payment, status) "
                  "VALUES (?, ?, CURRENT_DATE, CURRENT_DATE + INTERVAL '1 month', ?, 'Активен')");
        q.addBindValue(objectId);
        q.addBindValue(currentUserId);
        q.addBindValue(price);

        if (q.exec()) {
            QMessageBox::information(this, "Успех", "Объект успешно забронирован!");
        } else {
            QMessageBox::critical(this, "Ошибка бронирования", q.lastError().text());
        }
    }
}
