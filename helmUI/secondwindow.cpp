#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QProcess>
#include <QDebug>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)  // Store reference to MainWindow
    , process(new QProcess(this))
    , process2(new QProcess(this))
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

// // Function to run executable and save metadata
// void SecondWindow::onApproveAndRunClicked()
// {
//     if (mainWindow) {
//         QMap<QString, QString> storedValues = mainWindow->getStoredValues();

//         // Save additional metadata
//         storedValues["status"] = "Approved";
//         storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

//         qDebug() << "Metadata saved: " << storedValues;

//         QString filename = "C:\\Windows\\System32\\notepad.exe";
//         process->start(filename);       //starts the process that was initialized in the header
//         // Start Notepad using startDetached
//         if (process->waitForStarted()) {
//             qDebug() << "Executable started successfully.";
//         } else {
//             qDebug() << "Failed to start executable!";
//         }
//     }
// }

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

    //QString filename2 = "C:\\Users\\alecs\\DataDrive\\seniordesigndatadriven\\helmUI\\mat_to_csv_pi.py";

    QString filename2 = "C:\Users\josep\DataDrive\seniordesigndatadriven\helmUI\mat_to_csv_pi.py";
    process2->start(filename2);
    if (process2->waitForStarted()) {
        qDebug() << "Executable started successfully.";
    } else {
        qDebug() << "Failed to start executable!";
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

