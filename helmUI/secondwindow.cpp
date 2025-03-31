#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QProcess>
#include <QDebug>
#include <QFileDialog>
#include <QRegularExpression>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>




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

    // Set dialog size for 1024x600 screen
    this->setFixedSize(1000, 580);

    // Move the existing layout into a scrollable container
    QWidget *originalContent = this->layout() ? this : ui->centralWidget();

    // Create a scroll area
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setGeometry(0, 0, this->width(), this->height());
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setWidgetResizable(true);

    // Create a container widget to hold all content
    QWidget *contentWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(contentWidget);

    // Apply stored values from MainWindow
    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();

        QLabel *labelDateTime = new QLabel("Date & Time: " + storedValues["dateTime"]);
        QLabel *labelDriver = new QLabel("Driver: " + storedValues["driver"]);
        QLabel *labelWeather = new QLabel("Weather: " + storedValues["weather"]);

        labelDateTime->setStyleSheet("font-weight: bold; color: blue;");
        labelDriver->setStyleSheet("font-weight: bold; color: green;");
        labelWeather->setStyleSheet("font-weight: bold; color: red;");

        mainLayout->addWidget(labelDateTime);
        mainLayout->addWidget(labelDriver);
        mainLayout->addWidget(labelWeather);
    }

    // Create and configure buttons
    approveAndRunButton = new QPushButton("Approve and Run");
    endRunButton = new QPushButton("End Run");
    checkNetworkButton = new QPushButton("Check Network");
    networkStatusLabel = new QLabel("Network Status: Unknown");
    mergeButton = new QPushButton("Merge");
    uploadButton = new QPushButton("Upload");

    QVBoxLayout *buttonLayout = new QVBoxLayout();
    buttonLayout->addWidget(checkNetworkButton);
    buttonLayout->addWidget(networkStatusLabel);
    buttonLayout->addWidget(approveAndRunButton);
    buttonLayout->addWidget(endRunButton);

    QHBoxLayout *mergeUploadLayout = new QHBoxLayout();
    mergeUploadLayout->addWidget(mergeButton);
    mergeUploadLayout->addWidget(uploadButton);
    buttonLayout->addLayout(mergeUploadLayout);

    QHBoxLayout *buttonRow = new QHBoxLayout();
    buttonRow->addStretch();
    buttonRow->addLayout(buttonLayout);

    mainLayout->addStretch();
    mainLayout->addLayout(buttonRow);

    // Add content to scroll area
    scrollArea->setWidget(contentWidget);

    // Create and apply layout for entire dialog
    QVBoxLayout *dialogLayout = new QVBoxLayout(this);
    dialogLayout->addWidget(scrollArea);
    this->setLayout(dialogLayout);

    // Connect buttons
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);
    connect(endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);
    connect(checkNetworkButton, &QPushButton::clicked, this, &SecondWindow::onCheckNetworkClicked);
    connect(mergeButton, &QPushButton::clicked, this, &SecondWindow::onMergeClicked);
    connect(uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);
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
