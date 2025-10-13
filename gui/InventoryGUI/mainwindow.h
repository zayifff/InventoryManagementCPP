#pragma once
#include <QMainWindow>
#include "../../include/Inventory.h"

QT_BEGIN_NAMESPACE
namespace Ui { class InventoryManager; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnAdd_clicked();
    void on_btnRemove_clicked();
    void on_btnSave_clicked();
    void on_btnLoad_clicked();

private:
    Ui::InventoryManager *ui;
    Inventory inventory;
    void refreshTable();
};
