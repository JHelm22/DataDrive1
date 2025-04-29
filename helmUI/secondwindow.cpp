#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QJsonObject>
#include <QJsonDocument>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)
    , process(new QProcess(this))
    , process2(new QProcess(this))
    , process3(new QProcess(this))
    , process4(new QProcess(this))
    , process5(new QProcess(this))
    , wifiProcess(new QProcess(this))
{
    ui->setupUi(this);

    // Set tab order for buttons
    setTabOrder(ui->pushButton, ui->approveAndRunButton);
    setTabOrder(ui->approveAndRunButton, ui->endRunButton);
    setTabOrder(ui->endRunButton, ui->mergeButton);
    setTabOrder(ui->mergeButton, ui->uploadButton);
    setTabOrder(ui->uploadButton, ui->driveUploadButton);

    // Make all buttons focusable
    ui->pushButton->setFocusPolicy(Qt::StrongFocus);
    ui->approveAndRunButton->setFocusPolicy(Qt::StrongFocus);
    ui->endRunButton->setFocusPolicy(Qt::StrongFocus);
    ui->mergeButton->setFocusPolicy(Qt::StrongFocus);
    ui->uploadButton->setFocusPolicy(Qt::StrongFocus);
    ui->driveUploadButton->setFocusPolicy(Qt::StrongFocus);

    // Fill the static labels using stored values
    if (mainWindow) {
        auto values = mainWindow->getStoredValues();
        ui->label_dateTime->setText("Date & Time: " + values["dateTime"]);
        ui->label_driver->setText("Driver: " + values["driver"]);
        ui->label_weather->setText("Weather: " + values["weather"]);
    }

    // Add functionality for the UI pushButton (Edit Metadata / Go Back)
    connect(ui->pushButton, &QPushButton::clicked, this, &SecondWindow::on_pushButton_clicked);

    // Create and connect action buttons (defined dynamically, not in .ui)
    /*
    approveAndRunButton = new QPushButton("Approve and Run", this);
    endRunButton = new QPushButton("End Run", this);
    checkNetworkButton = new QPushButton("Check Network", this);
    networkStatusLabel = new QLabel("Network Status: Unknown", this);
    mergeButton = new QPushButton("Merge", this);
    uploadButton = new QPushButton("Upload", this);
    driveUploadButton = new QPushButton("Drive Upload", this);
    */

    // Optional: arrange those extra buttons in a custom layout if desired
    // You could add them to a dedicated QWidget with its own layout in the .ui file
    // For now, they remain dynamically added and connected

    connect(ui->approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);
    connect(ui->endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);
    // connect(ui->checkNetworkButton, &QPushButton::clicked, this, &SecondWindow::onCheckNetworkClicked);
    connect(ui->mergeButton, &QPushButton::clicked, this, &SecondWindow::onMergeClicked);
    connect(ui->uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);
    connect(ui->driveUploadButton, &QPushButton::clicked, this, &SecondWindow::onDriveUploadClicked);

}

SecondWindow::~SecondWindow()
{
    delete ui;
}

void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        storedValues = mainWindow->getStoredValues();
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy:MM:dd HH:mm:ss");
        storedData = QVariant::fromValue(storedValues);
        qDebug() << "Metadata saved as QVariant: " << storedData;

        if (process) {
            delete process;
        }

        process = new QProcess(this);

        // Live stdout output
        connect(process, &QProcess::readyReadStandardOutput, this, [=]() {
            QString output = process->readAllStandardOutput();
            qDebug() << "[STDOUT]" << output.trimmed();
        });

        // Live stderr output
        connect(process, &QProcess::readyReadStandardError, this, [=]() {
            QString error = process->readAllStandardError();
            qDebug() << "[STDERR]" << error.trimmed();
        });

        // Process exited
        connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [](int exitCode, QProcess::ExitStatus exitStatus) {
                    qDebug() << "Process finished. Exit code:" << exitCode
                             << "Status:" << (exitStatus == QProcess::NormalExit ? "Normal" : "Crash");
                });

        // Start process with sudo (ensure sudoers config is set)
        process->start("sudo", QStringList() << "/home/pi/MATLAB_ws/R2023a/p1_MPU.elf");

        if (!process->waitForStarted()) {
            qDebug() << "Failed to start process:" << process->errorString();
        }
    }
}

void SecondWindow::onEndRunClicked()
{
    if (process->state() == QProcess::Running) {
        process->terminate();
        if (!process->waitForFinished(3000)) {
            QProcess::execute("sudo", QStringList() << "pkill" << "-f" << "p1_MPU.elf");
            qDebug() << "Sent pkill signal to p1_MPU.elf";
        }
    }

    if (process) {
        process->terminate();
        if (!process->waitForFinished(2000)) {
            process->kill();
        }
    }

    connect(process2, &QProcess::readyReadStandardOutput, [this]() {
        qDebug() << "Standard Output:" << process2->readAllStandardOutput();
    });
    connect(process2, &QProcess::readyReadStandardError, [this]() {
        qDebug() << "Standard Error:" << process2->readAllStandardError();
    });

    process2->start("/usr/bin/python3", QStringList() << "/home/pi/Documents/seniordesigndatadriven/helmUI/mat_to_csv_pi.py");
}

void SecondWindow::onMergeClicked()
{
    process3 = new QProcess(this);

    connect(process3, &QProcess::readyReadStandardOutput, [this]() {
        qDebug() << "Standard Output:" << process3->readAllStandardOutput();
    });
    connect(process3, &QProcess::readyReadStandardError, [this]() {
        qDebug() << "Standard Error:" << process3->readAllStandardError();
    });

    process3->start("/usr/local/bin/python3.11", QStringList() << "/home/pi/Documents/seniordesigndatadriven/helmUI/merge.py");

    if (!process3->waitForFinished()) {
        qDebug() << "Merge Failed. Return code:" << process3->exitCode();
    } else {
        qDebug() << "Merge script executed successfully. Return code:" << process3->exitCode();
    }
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

    // Get the most recent merged file
    QDir uploadDir("/home/pi/Documents/seniordesigndatadriven/helmUI/need_upload");
    QStringList files = uploadDir.entryList(QStringList() << "merged_*.csv", QDir::Files, QDir::Time);
    
    if (files.isEmpty()) {
        qDebug() << "No merged files found in need_upload directory";
        return;
    }

    QString latestFile = uploadDir.absoluteFilePath(files.first());
    qDebug() << "Using file for upload:" << latestFile;

    // Set up process connections
    connect(process4, &QProcess::readyReadStandardOutput, [this]() {
        qDebug() << "Standard Output:" << process4->readAllStandardOutput();
    });
    connect(process4, &QProcess::readyReadStandardError, [this]() {
        qDebug() << "Standard Error:" << process4->readAllStandardError();
    });

    // Start the upload process
    process4->start("/usr/bin/python3", QStringList()
        << "/home/pi/Documents/seniordesigndatadriven/helmUI/db_src/upload_script.py"
        << latestFile
        << jsonString);

    if (!process4->waitForFinished()) {
        qDebug() << "Upload script failed. Return code:" << process4->exitCode();
        qDebug() << "Standard Output:" << process4->readAllStandardOutput();
        qDebug() << "Standard Error:" << process4->readAllStandardError();
    } else {
        qDebug() << "Upload script executed successfully. Return code:" << process4->exitCode();
    }
}

// void SecondWindow::onCheckNetworkClicked()
// {
//     wifiProcess->start("wpa_cli", QStringList() << "scan_results");
//     if (!wifiProcess->waitForFinished()) {
//         networkStatusLabel->setText("Failed to scan networks");
//         return;
//     }

//     QString output = wifiProcess->readAllStandardOutput();
//     if (output.contains("bucknell.edu", Qt::CaseInsensitive)) {
//         networkStatusLabel->setText("bucknell.edu network found");

//         // Now add and connect to network via wpa_cli
//         // These steps assume bucknell.edu is an open network or already configured

//         // Set network id (1 is an example; a real app should parse it properly)
//         wifiProcess->start("wpa_cli", QStringList() << "add_network");
//         if (!wifiProcess->waitForFinished()) return;
//         QString networkId = wifiProcess->readAllStandardOutput().trimmed();

//         wifiProcess->start("wpa_cli", QStringList() << "set_network" << networkId << "ssid" << "\"bucknell.edu\"");
//         wifiProcess->waitForFinished();

//         // Uncomment and set password if needed:
//         // wifiProcess->start("wpa_cli", QStringList() << "set_network" << networkId << "psk" << "\"yourpassword\"");
//         // wifiProcess->waitForFinished();

//         wifiProcess->start("wpa_cli", QStringList() << "enable_network" << networkId);
//         wifiProcess->waitForFinished();

//         wifiProcess->start("wpa_cli", QStringList() << "save_config");
//         wifiProcess->waitForFinished();

//         networkStatusLabel->setText("Attempted connection to bucknell.edu");
//     } else {
//         networkStatusLabel->setText("Network not found");
//     }
// }

void SecondWindow::onDriveUploadClicked()
{
    QString scriptPath = "/Documents/seniordesigndatadriven/helmUI/google_upload/upload.py";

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

}

void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) mainWindow->show();
    this->close();
}

