#include "secondwindow.h"
#include "ui_secondwindow.h"
<<<<<<< HEAD
#include <QDateTime>
=======
#include <QProcess>
>>>>>>> main
#include <QDebug>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
<<<<<<< HEAD
    , mainWindow(mainWin)
    , process(new QProcess(this))
    , process2(new QProcess(this))
    , process3(new QProcess(this))
    , process4(new QProcess(this))
    , process5(new QProcess(this))
    , wifiProcess(new QProcess(this))
{
    ui->setupUi(this);

    // Fill the static labels using stored values
    if (mainWindow) {
        auto values = mainWindow->getStoredValues();
        ui->label_dateTime->setText("Date & Time: " + values["dateTime"]);
        ui->label_driver->setText("Driver: " + values["driver"]);
        ui->label_weather->setText("Weather: " + values["weather"]);
        ui->label_other->setText("Other: " + values["other"]);
    }

    // Add functionality for the UI pushButton (Edit Metadata / Go Back)
    connect(ui->pushButton, &QPushButton::clicked, this, &SecondWindow::on_pushButton_clicked);

    // Create and connect action buttons (defined dynamically, not in .ui)
    approveAndRunButton = new QPushButton("Approve and Run", this);
    endRunButton = new QPushButton("End Run", this);
    checkNetworkButton = new QPushButton("Check Network", this);
    networkStatusLabel = new QLabel("Network Status: Unknown", this);
    mergeButton = new QPushButton("Merge", this);
    uploadButton = new QPushButton("Upload", this);
    driveUploadButton = new QPushButton("Drive Upload", this);

    // Optional: arrange those extra buttons in a custom layout if desired
    // You could add them to a dedicated QWidget with its own layout in the .ui file
    // For now, they remain dynamically added and connected

    connect(ui->approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);
    connect(ui->endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);
    connect(ui->checkNetworkButton, &QPushButton::clicked, this, &SecondWindow::onCheckNetworkClicked);
    connect(ui->mergeButton, &QPushButton::clicked, this, &SecondWindow::onMergeClicked);
    connect(ui->uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);
    connect(ui->driveUploadButton, &QPushButton::clicked, this, &SecondWindow::onDriveUploadClicked);

=======
    , mainWindow(mainWin)  // Store reference to MainWindow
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
    approveAndRunButton->setGeometry(this->width() - 220, this->height() - 60, 200, 40);  // Set position and size

    // Connect button click to function
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);
>>>>>>> main
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

<<<<<<< HEAD
void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        storedValues = mainWindow->getStoredValues();
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy:MM:dd HH:mm:ss");
        storedData = QVariant::fromValue(storedValues);
        qDebug() << "Metadata saved as QVariant: " << storedData;

        process->start("/usr/bin/gedit");
        if (!process->waitForFinished()) {
            qDebug() << "Error: Process did not finish successfully. Return code:" << process->exitCode();
        } else {
            qDebug() << "Process finished successfully. Return code:" << process->exitCode();
        }
    }
}

void SecondWindow::onEndRunClicked()
{
    if (process->state() == QProcess::Running) {
        process->terminate();
        if (!process->waitForFinished(3000)) {
            process->kill();
        }
        qDebug() << "Process has been stopped.";
    }
    process2->start("/usr/bin/python3", QStringList() << "/home/aws022/DataDrive/seniordesigndatadriven/helmUI/mat_to_csv_pi.py");
}

void SecondWindow::onMergeClicked()
{
    process3->start("/usr/bin/python3", QStringList() << "/home/aws022/DataDrive/seniordesigndatadriven/helmUI/merge.py");
}

void SecondWindow::onUploadClicked()
{
    QMap<QString, QString> storedValues = mainWindow->getStoredValues();
    QString dateTime = storedValues["dateTime"];

    QDateTime dateTimeObj = QDateTime::fromString(dateTime, "yyyy-MM-dd HH:mm:ss");
    QString formattedDateTime = dateTimeObj.toString("yyyy:MM:dd HH:mm:ss");

    QString driver = storedValues["driver"];
    QString weather = storedValues["weather"];

    QString jsonString = QString("{\"date\": \"%1\", \"driver\": \"%2\", \"conditions\": \"%3\"}")
                             .arg(formattedDateTime)
                             .arg(driver)
                             .arg(weather);

    qDebug() << "Uploading data:" << jsonString;

    process4->start("/usr/bin/python3", QStringList()
        << "/home/aws022/DataDrive/seniordesigndatadriven/helmUI/db_src/upload_script.py"
        << "/home/aws022/DataDrive/seniordesigndatadriven/helmUI/db_src/output_directory/test.csv"
        << jsonString);

    if (!process4->waitForFinished()) {
        qDebug() << "Upload script failed. Return code:" << process4->exitCode();
        qDebug() << "Standard Output:" << process4->readAllStandardOutput();
        qDebug() << "Standard Error:" << process4->readAllStandardError();
    } else {
        qDebug() << "Upload script executed successfully. Return code:" << process4->exitCode();
    }
}

void SecondWindow::onCheckNetworkClicked()
{
    wifiProcess->start("/usr/bin/nmcli", QStringList() << "dev" << "wifi" << "list");
    if (!wifiProcess->waitForFinished()) return;

    QString output = wifiProcess->readAllStandardOutput();
    if (output.contains("bucknell.edu", Qt::CaseInsensitive)) {
        wifiProcess->start("/usr/bin/nmcli", QStringList() << "dev" << "wifi" << "connect" << "bucknell.edu");
        networkStatusLabel->setText("Connected to bucknell.edu");
    } else {
        networkStatusLabel->setText("Network not found");
    }
}

void SecondWindow::onDriveUploadClicked()
{
    QString scriptPath = "/home/aws022/DataDrive/seniordesigndatadriven/helmUI/google_upload/upload.py";

    QStringList arguments;
    // Add any arguments your script requires here
    // Example: arguments << "arg1" << "arg2";

    process5->start("/usr/bin/python3", QStringList() << scriptPath << arguments);

    if (!process5->waitForFinished()) {
        qDebug() << "Drive upload failed. Return code:" << process5->exitCode();
        qDebug() << "Standard Output:" << process5->readAllStandardOutput();
        qDebug() << "Standard Error:" << process5->readAllStandardError();
    } else {
        qDebug() << "Drive upload script executed successfully. Return code:" << process5->exitCode();
    }
=======
// Function to run executable and save metadata
void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();
>>>>>>> main

        // Save additional metadata
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

        qDebug() << "Metadata saved: " << storedValues;

        // Start Notepad using startDetached
        if (QProcess::startDetached("C:\\Windows\\System32\\notepad.exe")) {
            qDebug() << "Executable started successfully.";
        } else {
            qDebug() << "Failed to start executable!";
        }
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

void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) mainWindow->show();
    this->close();
}

