#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSqlQuery>
#include <QMessageBox>
#include <QSqlError>
#include <QSqlRecord>
#include <QItemSelectionModel>
#include <QStandardPaths>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      model(nullptr)
{
    ui->setupUi(this);
    ui->label->setStyleSheet("font-size: 18pt; font-weight: bold;");
    ui->label->setMinimumWidth(500);
    ui->label->setWindowTitle("Research Data Management System");

    db = QSqlDatabase::addDatabase("QSQLITE");
    QString dir = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation);

    QDir().mkpath(dir);

    db.setDatabaseName(dir + "/research.db");
    if (!db.open()) {
        QMessageBox::critical(this, "Database Error",
                              db.lastError().text());
        return;
    }

    QSqlQuery init(db);

    if (!init.exec(
            "CREATE TABLE IF NOT EXISTS research_records ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL, "
            "measurement REAL NOT NULL)"
            )) {
        QMessageBox::critical(this, "Database Error",
                              init.lastError().text());
        return;
    }

    model = new QSqlTableModel(this, db);
    model->setTable("research_records");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    if (!model->select()) {
        QMessageBox::critical(this, "Error",
                              model->lastError().text());
        return;
    }

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Researcher Name");
    model->setHeaderData(2, Qt::Horizontal, "Measurement");

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->resizeColumnsToContents();

    connect(ui->pushButton, &QPushButton::clicked,
            this, &MainWindow::addRecord);

    connect(ui->pushButton_2, &QPushButton::clicked,
            this, &MainWindow::searchRecord);

    connect(ui->pushButton_3, &QPushButton::clicked,
            this, &MainWindow::updateRecord);

    connect(ui->pushButton_4, &QPushButton::clicked,
            this, &MainWindow::deleteRecord);
     
    connect(ui->pushButton_5, &QPushButton::clicked, 
            this, &MainWindow::calculateAverage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadRecords()
{
    model->setFilter("");
    model->select();
    ui->tableView->resizeColumnsToContents();
}

void MainWindow::addRecord()
{
    QString name = ui->lineEdit->text().trimmed();
    QString measurementText = ui->lineEdit_2->text().trimmed();

    bool valid;
    double measurement = measurementText.toDouble(&valid);

    if (name.isEmpty() || measurementText.isEmpty() || !valid) {
        QMessageBox::warning(this, "Invalid Input",
                             "Enter a name and valid measurement.");
        return;
    }

    int row = model->rowCount();

    if (!model->insertRow(row)) {
        QMessageBox::warning(this, "Error", model->lastError().text());
        return;
    }

    model->setData(model->index(row, 1), name);
    model->setData(model->index(row, 2), measurement);

    if (model->submitAll()) {
        model->select();
        ui->lineEdit->clear();
        ui->lineEdit_2->clear();
        ui->tableView->resizeColumnsToContents();

        QMessageBox::information(this, "Success",
                                 "Research record added.");
    } else {
        QMessageBox::warning(this, "Error", model->lastError().text());
        model->revertAll();
    }
}

void MainWindow::searchRecord()
{
    QString name = ui->lineEdit->text().trimmed();

    if (name.isEmpty()) {
        loadRecords();
        return;
    }

    name.replace("'", "''");

    model->setFilter(
        QString("name LIKE '%%1%'").arg(name)
    );

    model->select();
}

void MainWindow::updateRecord()
{
    QModelIndex index = ui->tableView->currentIndex();

    if (!index.isValid()) {
        QMessageBox::warning(this, "Select Record",
                             "Select a record from the table first.");
        return;
    }

    QString name = ui->lineEdit->text().trimmed();
    QString measurementText = ui->lineEdit_2->text().trimmed();

    bool valid;
    double measurement = measurementText.toDouble(&valid);

    if (name.isEmpty() || measurementText.isEmpty() || !valid) {
        QMessageBox::warning(this, "Invalid Input",
                             "Enter a name and valid measurement.");
        return;
    }

    int row = index.row();

    model->setData(model->index(row, 1), name);
    model->setData(model->index(row, 2), measurement);

    if (model->submitAll()) {
        model->select();
        QMessageBox::information(this, "Success",
                                 "Record updated.");
    } else {
        QMessageBox::warning(this, "Error", model->lastError().text());
        model->revertAll();
    }
}

void MainWindow::deleteRecord()
{
    QModelIndex index = ui->tableView->currentIndex();

    if (!index.isValid()) {
        QMessageBox::warning(this, "Select Record",
                             "Select a record from the table first.");
        return;
    }

    int row = index.row();

    auto reply = QMessageBox::question(
        this, "Confirm Delete",
        "Are you sure you want to delete this record?",
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        if (model->removeRow(row) && model->submitAll()) {
            model->select();
            QMessageBox::information(this, "Success",
                                     "Record deleted.");
        } else {
            QMessageBox::warning(this, "Error", model->lastError().text());
            model->revertAll();
        }
    }
}
void MainWindow::calculateAverage()
{
    QSqlQuery query(db);

    if (query.exec("SELECT AVG(measurement) FROM research_records")) {
        query.next();

        if (query.value(0).isNull()) {
            QMessageBox::information(this, "Average",
                                     "No records available.");
        } else {
            double average = query.value(0).toDouble();

            QMessageBox::information(
                this,
                "Average Measurement",
                "Average: " + QString::number(average, 'f', 2)
            );
        }
    } else {
        QMessageBox::warning(this, "Database Error",
                             query.lastError().text());
    }
}