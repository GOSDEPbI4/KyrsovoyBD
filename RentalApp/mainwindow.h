#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlRelationalTableModel>
#include <QSqlRelationalDelegate>
#include <QItemSelectionModel>
#include <QSqlError>
#include <QMessageBox>
#include <QSettings>
#include <QCoreApplication>
#include <QPixmap>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QString role, int userId, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onTableChanged(int index);
    void onAddRow();
    void onDeleteRow();
    void onSaveChanges();
    void onRevertChanges();
    void onSearch(const QString &text);
    void onRowSelected(); // Слот для показа картинки

private:
    Ui::MainWindow *ui;
    QSqlDatabase db;
    QSqlRelationalTableModel *model;
    QString userRole;

    void setupTableView();
    void applyPermissions();
    int currentUserId;
    void onBookObject();
};

#endif // MAINWINDOW_H
