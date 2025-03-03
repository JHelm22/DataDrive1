#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QProcess>
#include <QDebug>
<<<<<<< HEAD
#include <QFileDialog>
=======
#include <QRegularExpression>
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
<<<<<<< HEAD
    , mainWindow(mainWin)  // Store reference to MainWindow
=======
    , mainWindow(mainWin)
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
    , process(new QProcess(this))
    , process2(new QProcess(this))
    , process3(new QProcess(this))
    , process4(new QProcess(this))
<<<<<<< HEAD
=======
    , wifiProcess(new QProcess(this))
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
{
    ui->setupUi(this);

    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();
        ui->label_dateTime->setText("Date & Time: " + storedValues["dateTime"]);
        ui->label_driver->setText("Driver: " + storedValues["driver"]);
        ui->label_weather->setText("Weather: " + storedValues["weather"]);
        ui->label_other->setText("Other: " + storedValues["other"]);
        
        ui->label_dateTime->setStyleSheet("font-weight: bold; color: blue;");
        ui->label_driver->setStyleSheet("font-weight: bold; color: green;");
        ui->label_weather->setStyleSheet("font-weight: bold; color: red;");
        ui->label_other->setStyleSheet("font-weight: bold; color: purple;");
    }

<<<<<<< HEAD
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

    // Create "Merge" button
    mergeButton = new QPushButton("Merge", this);
    mergeButton->setGeometry(this->width() - 220, this->height() - 140, 90, 40);  // Set position and size

    // Connect button click to function
    connect(mergeButton, &QPushButton::clicked, this, &SecondWindow::onMergeClicked);

    // Create "Upload" button
    uploadButton = new QPushButton("Upload", this);
    uploadButton->setGeometry(this->width() - 110, this->height() - 140, 90, 40);  // Set position and size

    // Connect button click to function
    connect(uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);

=======
    approveAndRunButton = new QPushButton("Approve and Run", this);
    approveAndRunButton->setGeometry(this->width() - 220, this->height() - 100, 200, 40);
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);

    endRunButton = new QPushButton("End Run", this);
    endRunButton->setGeometry(this->width() - 220, this->height() - 60, 200, 40);
    connect(endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);
    
    checkNetworkButton = new QPushButton("Check Network", this);
    checkNetworkButton->setGeometry(this->width() - 220, this->height() - 140, 200, 40);
    connect(checkNetworkButton, &QPushButton::clicked, this, &SecondWindow::onCheckNetworkClicked);
    
    networkStatusLabel = new QLabel("Network Status: Unknown", this);
    networkStatusLabel->setGeometry(this->width() - 220, this->height() - 180, 200, 40);
    
    mergeButton = new QPushButton("Merge", this);
    mergeButton->setGeometry(this->width() - 220, this->height() - 220, 90, 40);
    connect(mergeButton, &QPushButton::clicked, this, &SecondWindow::onMergeClicked);
    
    uploadButton = new QPushButton("Upload", this);
    uploadButton->setGeometry(this->width() - 110, this->height() - 220, 90, 40);
    connect(uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

<<<<<<< HEAD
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
        storedValues = mainWindow->getStoredValues();

        // Save additional metadata
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

        // Convert QMap<QString, QString> to QVariant
        storedData = QVariant::fromValue(storedValues);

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

    // This is code to allow process2 to be a python script not a normal executable
    QString pythonInterpreter = "C:\\Users\\josep\\AppData\\Local\\Programs\\Python\\Python313\\python.exe";  // Adjust based on your installed Python path
    QString scriptPath = "C:\\Users\\josep\\DataDrive\\seniordesigndatadriven\\helmUI\\mat_to_csv_pi.py";

    process2->start(pythonInterpreter, QStringList() << scriptPath);

    connect(process2, &QProcess::readyReadStandardOutput, this, [this]() {
        qDebug() << "stdout: " << process2->readAllStandardOutput();
    });

    connect(process2, &QProcess::readyReadStandardError, this, [this]() {
        qDebug() << "stderr: " << process2->readAllStandardError();
    });

    if (process2->waitForStarted()) {
        qDebug() << "Executable started successfully.";
    } else {
        qDebug() << "Failed to start executable!";
    }
}

void SecondWindow::onMergeClicked()
{   // this button only runs the merge in the "output_directory" and then makes one large csv in "need_upload"
    QString pythonInterpreter = "C:\\Users\\josep\\AppData\\Local\\Programs\\Python\\Python313\\python.exe";  // Adjust based on your installed Python path
    QString scriptPath = "C:\\Users\\josep\\DataDrive\\seniordesigndatadriven\\helmUI\\merge.py";

    process3->setProgram(pythonInterpreter);
    process3->setArguments(QStringList() << scriptPath);

    process3->start();

    connect(process3, &QProcess::readyReadStandardOutput, this, [this]() {
        qDebug() << "stdout: " << process3->readAllStandardOutput();
    });

    connect(process3, &QProcess::readyReadStandardError, this, [this]() {
        qDebug() << "stderr: " << process3->readAllStandardError();
    });

    if (process3->waitForStarted()) {
        qDebug() << "Executable started successfully.";
    } else {
        qDebug() << "Failed to start executable!";
    }
    QString p3_stdout = process3->readAll();
=======
void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        qDebug() << "Metadata saved as QVariant: " << QVariant::fromValue(storedValues);
        process->start("/usr/bin/gedit"); // Adjust this for your system
    }
}

void SecondWindow::onEndRunClicked()
{
    if (process->state() == QProcess::Running)
    {
        process->terminate();
        if (!process->waitForFinished(3000)) process->kill();
    }
    process2->start("/usr/bin/python3", QStringList() << "/home/pi/seniordesigndatadriven/helmUI/mat_to_csv_pi.py");
}

void SecondWindow::onMergeClicked()
{
    process3->start("/usr/bin/python3", QStringList() << "/home/pi/seniordesigndatadriven/helmUI/merge.py");
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
}

void SecondWindow::onUploadClicked()
{
<<<<<<< HEAD
    QString filePath = QFileDialog::getOpenFileName(this, "Select CSV File", "./need_upload", "CSV Files (*.csv);;All Files (*)");
    QString metaData;

    if (!filePath.isEmpty()) {
        // Execute Python script using QProcess
        process4;
        process4->start("python", QStringList() << "./uploadScript.py" << filePath << metaData);

    connect(process4, &QProcess::readyReadStandardOutput, this, [this]() {
        qDebug() << "stdout: " << process4->readAllStandardOutput();
    });

    connect(process4, &QProcess::readyReadStandardError, this, [this]() {
        qDebug() << "stderr: " << process4->readAllStandardError();
    });

    if (process4->waitForStarted()) {
        qDebug() << "Executable started successfully.";
    } else {
        qDebug() << "Failed to start executable!";
    }

}

// Return to MainWindow
=======
    process4->start("/usr/bin/python3", QStringList() << "/home/pi/seniordesigndatadriven/uploadScript.py");
}

void SecondWindow::onCheckNetworkClicked()
{
    wifiProcess->start("/usr/bin/nmcli", QStringList() << "dev" << "wifi" << "list");
    if (!wifiProcess->waitForFinished()) return;
    QString output = wifiProcess->readAllStandardOutput();
    if (output.contains("bucknell.edu", Qt::CaseInsensitive))
    {
        wifiProcess->start("/usr/bin/nmcli", QStringList() << "dev" << "wifi" << "connect" << "bucknell.edu");
        networkStatusLabel->setText("Connected to bucknell.edu ✅");
    }
    else networkStatusLabel->setText("Network not found ❌");
}

>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) mainWindow->show();
    this->close();
}

