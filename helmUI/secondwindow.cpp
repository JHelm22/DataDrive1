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

    // Connect button actions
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
