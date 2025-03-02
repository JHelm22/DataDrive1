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
    , process3(new QProcess(this))
    , process4(new QProcess(this))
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
}

void SecondWindow::onUploadClicked()
{
    QString pythonInterpreter = "C:\\Users\\josep\\AppData\\Local\\Programs\\Python\\Python313\\python.exe";  // Adjust based on your installed Python path
    QString scriptPath = "C:\\Users\\josep\\DataDrive\\seniordesigndatadriven\\uploadScript.py";

    process4->setProgram(pythonInterpreter);
    process4->setArguments(QStringList() << scriptPath);

    process4->start();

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
void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) {
        mainWindow->show();  // Show MainWindow again
    }
    this->close();  // Close SecondWindow
}

