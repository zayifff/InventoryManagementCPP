#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "../include/Item.h"
#include "../include/Inventory.h"

#include <QMessageBox>
#include <QString>
#include <QTableWidgetItem>
#include <QStandardPaths>
#include <QDir>



// --------------- File Pathing -----------------------

QString getInventoryFilePath(){

    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    QDir dir;
    if (!dir.exists(appDataPath)) {
        dir.mkpath(appDataPath);
    }

    return appDataPath + "/inventory.json";
}



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::InventoryManager)
{
    ui->setupUi(this);

    // Setup table headers
    ui->tableItems->setColumnCount(3);
    QStringList headers = {"Name", "Quantity", "Price"};
    ui->tableItems->setHorizontalHeaderLabels(headers);
    ui->tableItems->horizontalHeader()->setStretchLastSection(true);

    // load data on startup
    QString jsonFilePath = getInventoryFilePath();
    inventory.loadFromFile(jsonFilePath.toStdString());
    refreshTable();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------------- Button Slots ----------------

void MainWindow::on_btnAdd_clicked()
{
    QString name = ui->inputName->text().trimmed();
    bool okQty, okPrice;
    int quantity = ui->inputQuantity->text().toInt(&okQty);
    double price = ui->inputPrice->text().toDouble(&okPrice);

    if (name.isEmpty() || !okQty || !okPrice) {
        QMessageBox::warning(this, "Invalid Input", "Please enter valid name, quantity, and price.");
        return;
    }

    int id = inventory.getNextAvailableId();
    Item item(id, name.toStdString(), quantity, price);
    inventory.addItem(item);

    refreshTable();
    ui->inputName->clear();
    ui->inputQuantity->clear();
    ui->inputPrice->clear();
}

void MainWindow::on_btnRemove_clicked()
{
    int row = ui->tableItems->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "No Selection", "Please select an item to remove.");
        return;
    }

    int id = row + 1;
    inventory.removeItem(id);
    refreshTable();
}

void MainWindow::on_btnSave_clicked()
{
    QString jsonFilePath = getInventoryFilePath();
    inventory.saveToFile(jsonFilePath.toStdString());
    QMessageBox::information(this, "Saved", "Inventory saved to inventory.json");
}

void MainWindow::on_btnLoad_clicked()
{
    QString jsonFilePath = getInventoryFilePath();
    inventory.loadFromFile(jsonFilePath.toStdString());
    refreshTable();
    QMessageBox::information(this, "Loaded", "Inventory loaded from inventory.json");
}

// ----------------  Refresh Table For Smooth Start ----------------

void MainWindow::refreshTable()
{
    ui->tableItems->setRowCount(0);

    const auto& items = inventory.getAllItems();

    for (const auto& pair : items) {
        const Item& item = pair.second;
        int row = ui->tableItems->rowCount();
        ui->tableItems->insertRow(row);
        ui->tableItems->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(item.getName())));
        ui->tableItems->setItem(row, 1, new QTableWidgetItem(QString::number(item.getQuantity())));
        ui->tableItems->setItem(row, 2, new QTableWidgetItem(QString::number(item.getPrice(), 'f', 2)));
    }
}


