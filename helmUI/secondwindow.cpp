#include "secondwindow.h"
#include "ui_secondwindow.h"
#include "mainwindow.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)  // Store reference to MainWindow
{
    ui->setupUi(this);

    // Load values from MariaDB if available, otherwise use local storage
    loadFromDatabase();
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

// Load the most recent stored values from the database
void SecondWindow::loadFromDatabase()
{
    if (!mainWindow || !mainWindow->db.isOpen()) {
        qDebug() << "Database is not open! Loading from local storage...";
        loadFromLocalStorage();
        return;
    }

    QSqlQuery query("SELECT date_time, driver, weather, other FROM stored_values ORDER BY id DESC LIMIT 1");

    if (query.next()) {
        ui->label_dateTime->setText("Date & Time: " + query.value(0).toString());
        ui->label_driver->setText("Driver: " + query.value(1).toString());
        ui->label_weather->setText("Weather: " + query.value(2).toString());
        ui->label_other->setText("Other: " + query.value(3).toString());

        qDebug() << "Loaded values from database.";
    } else {
        qDebug() << "No records found in the database. Loading from local storage...";
        loadFromLocalStorage();
    }
}

// Load the most recent stored values from local storage if the database is unavailable
void SecondWindow::loadFromLocalStorage()
{
    if (!mainWindow) return;

    QVector<QMap<QString, QString>> storedValuesArray = mainWindow->getStoredValues();

    if (!storedValuesArray.isEmpty()) {
        QMap<QString, QString> lastValues = storedValuesArray.last();  // Get the most recent entry

        ui->label_dateTime->setText("Date & Time: " + lastValues["dateTime"]);
        ui->label_driver->setText("Driver: " + lastValues["driver"]);
        ui->label_weather->setText("Weather: " + lastValues["weather"]);
        ui->label_other->setText("Other: " + lastValues["other"]);

        qDebug() << "Loaded values from local storage.";
    } else {
        qDebug() << "No values found in local storage.";
    }
}

// Return to MainWindow
void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) {
        mainWindow->show();  // Show MainWindow again
    }
    this->close();  // Close SecondWindow
}
