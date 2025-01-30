#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"
#include <QDateTime>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Set initial date and time
    updateDateTime();

    // Timer to update the date/time every second
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);  // Update every 1 second
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Function to update and display the current date/time
void MainWindow::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    // Ensure QTextEdit with objectName 'textEdit_dateTime' exists in mainwindow.ui
    ui->textEdit_dateTime->setPlainText(currentDateTime);
}

// Function to store user input values
void MainWindow::storeValues()
{
    storedValues["dateTime"] = ui->textEdit_dateTime->toPlainText();   // Store Date & Time
    storedValues["driver"] = ui->textEdit_driver->toPlainText();       // Store Driver Name
    storedValues["weather"] = ui->textEdit_weather->toPlainText();     // Store Weather Conditions
    storedValues["other"] = ui->textEdit_other->toPlainText();         // Store Other Info

    qDebug() << "Stored Values: " << storedValues;  // Debugging: Print stored values
}

// Function to retrieve stored values
QMap<QString, QString> MainWindow::getStoredValues() const
{
    return storedValues;
}

// Open SecondWindow when button is clicked
void MainWindow::on_pushButton_clicked()
{
    storeValues();  // Save values before opening SecondWindow

    this->hide();  // Hide the current MainWindow

    // Pass MainWindow reference to SecondWindow
    SecondWindow *secWind = new SecondWindow(this);
    secWind->setModal(true);
    secWind->exec();

    // Show MainWindow again after SecondWindow closes
    this->show();
}
