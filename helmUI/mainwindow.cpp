#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"  // Include SecondWindow header
#include <QDateTime>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Set initial date and time
    updateDateTime();

    // Use a timer to update the date and time every second
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);  // Update every 1 second
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Function to update and display the date/time
void MainWindow::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    // Ensure QLabel with objectName 'dateTimeLabel' exists in mainwindow.ui
    ui->dateTimeLabel->setText("Current Date & Time: " + currentDateTime);
}

// Open SecondWindow when button is clicked
void MainWindow::on_pushButton_clicked()
{
    this->hide();  // Hide the current MainWindow

    // Create and show SecondWindow
    SecondWindow *secWind = new SecondWindow(this);
    secWind->setModal(true);
    secWind->exec();

    // Show MainWindow again after SecondWindow closes
    this->show();
}
