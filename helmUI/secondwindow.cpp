/*
#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QProcess>
#include <QDebug>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)  // Store reference to MainWindow
    , process(new QProcess(this))
{
    ui->setupUi(this);

    // Ensure mainWindow is valid before accessing stored values
    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();  // Retrieve stored values

        // Display the retrieved values in the SecondWindow labels
        ui->label_dateTime->setText("Date & Time: " + storedValues["dateTime"]);
        ui->label_driver->setText("Driver: " + storedValues["driver"]);
        ui->label_weather->setText("Weather: " + storedValues["weather"]);
        ui->label_other->setText("Other: " + storedValues["other"]);

        // Apply styling to the labels for better visibility
        ui->label_dateTime->setStyleSheet("font-weight: bold; color: blue;");
        ui->label_driver->setStyleSheet("font-weight: bold; color: green;");
        ui->label_weather->setStyleSheet("font-weight: bold; color: red;");
        ui->label_other->setStyleSheet("font-weight: bold; color: purple;");

        // Enable word wrapping for multiline text
        ui->label_dateTime->setWordWrap(true);
        ui->label_driver->setWordWrap(true);
        ui->label_weather->setWordWrap(true);
        ui->label_other->setWordWrap(true);
    }

    // Create "Approve and Run" button
    approveAndRunButton = new QPushButton("Approve and Run", this);
    approveAndRunButton->setGeometry(this->width() - 220, this->height() - 100, 200, 40);  // Set position and size

    // Connect button click to function
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);

    // Create "End Run" button
    endRunButton = new QPushButton("End Run", this);
    endRunButton->setGeometry(this->width() - 220, this->height() - 60, 200, 40);  // Set position and size

    // Connect button click to function
    connect(endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);

}

SecondWindow::~SecondWindow()
{
    delete ui;
}

// Function to run executable and save metadata
void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();

        // Save additional metadata
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

        qDebug() << "Metadata saved: " << storedValues;

        QString filename = "C:\\Windows\\System32\\notepad.exe";
        process->start(filename);       //starts the process that was initialized in the header
        // Start Notepad using startDetached
        if (process->waitForStarted()) {
            qDebug() << "Executable started successfully.";
        } else {
            qDebug() << "Failed to start executable!";
        }
    }
}

void SecondWindow::onEndRunClicked()
{
    if (process->state() == QProcess::Running) {
        process->terminate();  // Gracefully terminate the process
        if (!process->waitForFinished(3000)) {
            process->kill();  // Forcefully kill if the process doesn't terminate
        }

        qDebug() << "Notepad has been stopped.";
    } else {
        qDebug() << "No process is currently running.";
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

*/

#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QProcess>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)  // Store reference to MainWindow
    , process(new QProcess(this))
{
    ui->setupUi(this);

    // Ensure mainWindow is valid before accessing stored values
    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();  // Retrieve stored values

        // Display the retrieved values in the SecondWindow labels
        ui->label_dateTime->setText("Date & Time: " + storedValues["dateTime"]);
        ui->label_driver->setText("Driver: " + storedValues["driver"]);
        ui->label_weather->setText("Weather: " + storedValues["weather"]);
        ui->label_other->setText("Other: " + storedValues["other"]);

        // Apply styling to the labels for better visibility
        ui->label_dateTime->setStyleSheet("font-weight: bold; color: blue;");
        ui->label_driver->setStyleSheet("font-weight: bold; color: green;");
        ui->label_weather->setStyleSheet("font-weight: bold; color: red;");
        ui->label_other->setStyleSheet("font-weight: bold; color: purple;");

        // Enable word wrapping for multiline text
        ui->label_dateTime->setWordWrap(true);
        ui->label_driver->setWordWrap(true);
        ui->label_weather->setWordWrap(true);
        ui->label_other->setWordWrap(true);
    }

    // Create "Approve and Run" button
    approveAndRunButton = new QPushButton("Approve and Run", this);
    approveAndRunButton->setGeometry(this->width() - 220, this->height() - 100, 200, 40);  // Set position and size

    // Connect button click to function
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);

    // Create "End Run" button
    endRunButton = new QPushButton("End Run", this);
    endRunButton->setGeometry(this->width() - 220, this->height() - 60, 200, 40);  // Set position and size

    // Connect button click to function
    connect(endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

/* Using QVariant and not QMap - NoDB connection
// Function to run executable and save metadata
void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();

        // Save additional metadata
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

        // Convert QMap<QString, QString> to QVariant
        QVariant storedData = QVariant::fromValue(storedValues);

        // You can store this QVariant in a QVariantMap or a settings file
        qDebug() << "Metadata saved as QVariant: " << storedData;

        QString filename = "C:\\Windows\\System32\\notepad.exe";
        process->start(filename);  // Starts the process that was initialized in the header

        // Start Notepad using startDetached
        if (process->waitForStarted()) {
            qDebug() << "Executable started successfully.";
        } else {
            qDebug() << "Failed to start executable!";
        }
    }
}
*/

// Function to save metadata to MariaDB and run executable
void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        // Retrieve stored values from mainWindow
        QVariant storedData = mainWindow->getStoredValuesAsVariant();  // Assume this returns a QVariant-based structure

        // Store metadata using QVariant instead of QMap
        QVariant status = QVariant::fromValue(QString("Approved"));
        QVariant timestamp = QVariant::fromValue(QDateTime::currentDateTime());

        qDebug() << "Metadata to be stored: " << storedData;
        qDebug() << "Status: " << status.toString();
        qDebug() << "Timestamp: " << timestamp.toDateTime().toString("yyyy-MM-dd HH:mm:ss");

        // Open a connection to the MariaDB database
        QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
        db.setHostName("your_host");
        db.setDatabaseName("your_database");
        db.setUserName("your_user");
        db.setPassword("your_password");

        if (!db.open()) {
            qDebug() << "Database connection failed: " << db.lastError().text();
            return;
        }

        QSqlQuery query;

        // Insert run data into run_table
        query.prepare("INSERT INTO run_table (run_id) SELECT ? WHERE NOT EXISTS (SELECT 1 FROM run_table WHERE run_id = ?)");
        query.addBindValue(timestamp);
        query.addBindValue(timestamp);

        if (!query.exec()) {
            qDebug() << "Failed to insert into run_table: " << query.lastError().text();
        }

        // Retrieve the run_num for this date
        query.prepare("SELECT run_num FROM run_table WHERE run_id = ?");
        query.addBindValue(timestamp);
        if (!query.exec() || !query.next()) {
            qDebug() << "Failed to retrieve run_num: " << query.lastError().text();
            return;
        }
        int runNum = query.value(0).toInt();

        // Insert sensor metadata into the database
        query.prepare("INSERT INTO unit_table (sensor, units) SELECT ?, ? WHERE NOT EXISTS (SELECT 1 FROM unit_table WHERE sensor = ?)");
        query.addBindValue(QVariant::fromValue(QString("weather")));
        query.addBindValue(QVariant::fromValue(QString("N/A")));
        query.addBindValue(QVariant::fromValue(QString("weather")));

        if (!query.exec()) {
            qDebug() << "Failed to insert into unit_table: " << query.lastError().text();
        }

        // Insert metadata into flexcase table
        QString tableName = "flexcase_table";  // Adjust according to your schema
        query.prepare(QString("INSERT INTO %1 (run_num, off_set, conditions, driver) VALUES (?, ?, ?, ?)").arg(tableName));
        query.addBindValue(runNum);
        query.addBindValue(QVariant::fromValue(0));
        query.addBindValue(storedData);  // Assuming storedData contains "weather" information
        query.addBindValue(QVariant::fromValue(QString("default_driver"))); // Replace with actual driver data

        if (!query.exec()) {
            qDebug() << "Failed to insert into flexcase_table: " << query.lastError().text();
        }

        db.close();

        qDebug() << "Data successfully stored in MariaDB.";

        // Start Notepad
        QString filename = "C:\\Windows\\System32\\notepad.exe";
        process->start(filename);
        if (process->waitForStarted()) {
            qDebug() << "Executable started successfully.";
        } else {
            qDebug() << "Failed to start executable!";
        }
    }
}




void SecondWindow::onEndRunClicked()
{
    if (process->state() == QProcess::Running) {
        process->terminate();  // Gracefully terminate the process
        if (!process->waitForFinished(3000)) {
            process->kill();  // Forcefully kill if the process doesn't terminate
        }

        qDebug() << "Notepad has been stopped.";
    } else {
        qDebug() << "No process is currently running.";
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
