#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QProcess>
#include <QDebug>
#include <QFileDialog>
#include <QRegularExpression>

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)
    , process(new QProcess(this))
    , process2(new QProcess(this))
    , process3(new QProcess(this))
    , process4(new QProcess(this))
    , wifiProcess(new QProcess(this))

{
    ui->setupUi(this);

    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();
        ui->label_dateTime->setText("Date & Time: " + storedValues["dateTime"]);
        ui->label_driver->setText("Driver: " + storedValues["driver"]);
        ui->label_weather->setText("Weather: " + storedValues["weather"]);
        //ui->label_other->setText("Other: " + storedValues["other"]);
        
        ui->label_dateTime->setStyleSheet("font-weight: bold; color: blue;");
        ui->label_driver->setStyleSheet("font-weight: bold; color: green;");
        ui->label_weather->setStyleSheet("font-weight: bold; color: red;");

    }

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
    
    uploadButton = new QPushButton("Database Upload", this);
    uploadButton->setGeometry(this->width() - 110, this->height() - 220, 90, 40);
    connect(uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);
    
    driveUploadButton = new QPushButton("Drive upload", this);
    driveUploadButton->setGeometry(this->width() - 80, this->height() - 150, 90, 40);
    connect(driveUploadButton, &QPushButton::clicked, this, &SecondWindow::onDriveUploadClicked);


}

SecondWindow::~SecondWindow()
{
    if (process) {
        process->terminate();
        process->waitForFinished(3000);
        delete process;
    }
    if (process2) {
        process2->terminate();
        process2->waitForFinished(3000);
        delete process2;
    }
    if (process3) {
        process3->terminate();
        process3->waitForFinished(3000);
        delete process3;
    }
    if (process4) {
        process4->terminate();
        process4->waitForFinished(3000);
        delete process4;
    }
    if (wifiProcess) {
        wifiProcess->terminate();
        wifiProcess->waitForFinished(3000);
        delete wifiProcess;
    }

    delete ui;
}

void SecondWindow::onDriveUploadClicked()
{
    QString scriptPath = "/home/aws022/DataDrive/seniordesigndatadriven/google_drive_upload/upload.py";

    QStringList arguments;
    // Add any arguments your script requires here
    // Example: arguments << "arg1" << "arg2";

    process4->start("/usr/bin/python3", QStringList() << scriptPath << arguments);

    if (!process4->waitForFinished()) {
        qDebug() << "Drive upload failed. Return code:" << process4->exitCode();
        qDebug() << "Standard Output:" << process4->readAllStandardOutput();
        qDebug() << "Standard Error:" << process4->readAllStandardError();
    } else {
        qDebug() << "Drive upload script executed successfully. Return code:" << process4->exitCode();
    }
}


void SecondWindow::onApproveAndRunClicked()
{
    if (mainWindow) {
        storedValues = mainWindow->getStoredValues();
        storedValues["status"] = "Approved";
        storedValues["timestamp"] = QDateTime::currentDateTime().toString("yyyy:MM:dd HH:mm:ss"); // Correct format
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

    // Convert existing datetime to required format
    QDateTime dateTimeObj = QDateTime::fromString(dateTime, "yyyy-MM-dd HH:mm:ss");
    QString formattedDateTime = dateTimeObj.toString("yyyy:MM:dd HH:mm:ss");

    QString driver = storedValues["driver"];
    QString weather = storedValues["weather"];


    // Construct JSON string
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
        networkStatusLabel->setText("Connected to bucknell.edu ✅");
    } else {
        networkStatusLabel->setText("Network not found ❌");
    }
}

void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) mainWindow->show();
    this->close();
}
