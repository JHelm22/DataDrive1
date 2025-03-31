#include "secondwindow.h"
#include "ui_secondwindow.h"
#include <QScrollArea>
#include <QVBoxLayout>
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
    this->setFixedSize(1000, 580);  // Fit small screens

    // Create scroll content container
    QWidget *scrollContent = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(scrollContent);

    // Use stored values from MainWindow
    if (mainWindow) {
        auto values = mainWindow->getStoredValues();
        QLabel *labelDateTime = new QLabel("Date & Time: " + values["dateTime"]);
        QLabel *labelDriver = new QLabel("Driver: " + values["driver"]);
        QLabel *labelWeather = new QLabel("Weather: " + values["weather"]);

        labelDateTime->setStyleSheet("font-weight: bold; color: blue;");
        labelDriver->setStyleSheet("font-weight: bold; color: green;");
        labelWeather->setStyleSheet("font-weight: bold; color: red;");

        mainLayout->addWidget(labelDateTime);
        mainLayout->addWidget(labelDriver);
        mainLayout->addWidget(labelWeather);
    }

    // Buttons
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

    // Wrap everything in a scroll area
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);  // Make it resizeable
    scrollArea->setWidget(scrollContent); // Set scrollable content widget

    // Add scroll area to QDialog's layout (don't setLayout directly on QDialog)
    QVBoxLayout *dialogLayout = new QVBoxLayout(this);
    dialogLayout->addWidget(scrollArea);  // Add scroll area to the dialog

    // Connect signals for button functionalities
    connect(approveAndRunButton, &QPushButton::clicked, this, &SecondWindow::onApproveAndRunClicked);
    connect(endRunButton, &QPushButton::clicked, this, &SecondWindow::onEndRunClicked);
    connect(checkNetworkButton, &QPushButton::clicked, this, &SecondWindow::onCheckNetworkClicked);
    connect(mergeButton, &QPushButton::clicked, this, &SecondWindow::onMergeClicked);
    connect(uploadButton, &QPushButton::clicked, this, &SecondWindow::onUploadClicked);
}

SecondWindow::~SecondWindow()
{
    delete ui;  // Standard Qt cleanup
}

// Function to handle the "Approve and Run" button click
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

// Function to handle the "End Run" button click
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

// Function to handle the "Merge" button click
void SecondWindow::onMergeClicked()
{
    process3->start("/usr/bin/python3", QStringList() << "/home/aws022/DataDrive/seniordesigndatadriven/helmUI/merge.py");
}

// Function to handle the "Upload" button click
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

// Function to handle the "Check Network" button click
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
