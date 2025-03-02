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
    , wifiProcess(new QProcess(this)) // Initialize QProcess for network checking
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
    approveAndRunButton->setGeometry(this->width() - 220, this->height() - 100, 200, 40);

    // Connect button click to function
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);

    // Create "End Run" button
    endRunButton = new QPushButton("End Run", this);
    endRunButton->setGeometry(this->width() - 220, this->height() - 60, 200, 40);

    // Connect button click to function
    connect(endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);

    // 🟢 Create "Check Network" button
    checkNetworkButton = new QPushButton("Check Network", this);
    checkNetworkButton->setGeometry(this->width() - 220, this->height() - 140, 200, 40);

    // Connect "Check Network" button click to the network checking function
    connect(checkNetworkButton, &QPushButton::clicked, this, &SecondWindow::onCheckNetworkClicked);

    // 🟢 Create a label to display network status
    networkStatusLabel = new QLabel("Network Status: Unknown", this);
    networkStatusLabel->setGeometry(this->width() - 220, this->height() - 180, 200, 40);
    networkStatusLabel->setStyleSheet("color: blue; font-weight: bold;");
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

    QString filename2 = "C:\\Users\\alecs\\DataDrive\\seniordesigndatadriven\\helmUI\\mat_to_csv_pi.py";

    //QString filename2 = "C:\Users\josep\DataDrive\seniordesigndatadriven\helmUI\mat_to_csv_pi.py";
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





#include <QRegularExpression>  // Needed for regex support

void SecondWindow::onCheckNetworkClicked()
{
    wifiProcess->setProcessChannelMode(QProcess::MergedChannels);

#ifdef Q_OS_WIN
    // Scan for available Wi-Fi networks
    wifiProcess->start("C:\\Windows\\System32\\netsh.exe", QStringList() << "wlan" << "show" << "networks");
#elif defined(Q_OS_LINUX)
    // Scan for Wi-Fi networks on Linux
    wifiProcess->start("/usr/bin/nmcli", QStringList() << "dev" << "wifi" << "list");
#else
    qDebug() << "Unsupported OS.";
    networkStatusLabel->setText("Unsupported OS");
    return;
#endif

    if (!wifiProcess->waitForFinished()) {
        qDebug() << "Failed to scan for Wi-Fi networks.";
        networkStatusLabel->setText("Wi-Fi scan failed ❌");
        return;
    }

    QString output = wifiProcess->readAllStandardOutput();
    qDebug() << "Wi-Fi Scan Output:\n" << output;

    // Check if 'bucknell.edu' is in the scanned networks
    if (output.contains("bucknell.edu", Qt::CaseInsensitive)) {
        qDebug() << "Network 'bucknell.edu' found! Attempting to connect...";
        networkStatusLabel->setText("Connecting to bucknell.edu...");

#ifdef Q_OS_WIN
        // Connect to the network
        wifiProcess->start("C:\\Windows\\System32\\netsh.exe", QStringList() << "wlan" << "connect" << "name=\"bucknell.edu\"");
#elif defined(Q_OS_LINUX)
        wifiProcess->start("/usr/bin/nmcli", QStringList() << "dev" << "wifi" << "connect" << "bucknell.edu");
#endif

        if (wifiProcess->waitForFinished()) {
            qDebug() << "Connected to 'bucknell.edu' successfully ✅";
            networkStatusLabel->setText("Connected to bucknell.edu ✅");
        } else {
            qDebug() << "Failed to connect to 'bucknell.edu' ❌";
            networkStatusLabel->setText("Failed to connect ❌");
        }
    } else {
        qDebug() << "Network 'bucknell.edu' not found.";
        networkStatusLabel->setText("Network not found ❌");
    }
}


