#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"
#include <QDateTime>
#include <QTimer>
<<<<<<< HEAD
=======
#include <QDebug>
>>>>>>> main

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

<<<<<<< HEAD
    // Set central widget for proper layout scaling
    this->setCentralWidget(ui->centralwidget);

    // Optional: scrollbars in case text gets long
    ui->textEdit_driver->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_other->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    ui->textEdit_driver->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_other->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    updateDateTime();

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);  // Update every second
=======
    // Set initial date and time
    updateDateTime();

    // Timer to update the date/time every second
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);  // Update every 1 second
>>>>>>> main
}

MainWindow::~MainWindow()
{
    delete ui;
}

<<<<<<< HEAD
void MainWindow::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    ui->lineEdit_dateTime->setPlainText(currentDateTime);
}

void MainWindow::storeValues()
{
    storedValues["dateTime"] = ui->lineEdit_dateTime->toPlainText();
=======
// Function to update and display the current date/time
void MainWindow::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    // Update QTextEdit with current date and time
    ui->lineEdit_dateTime->setPlainText(currentDateTime);
}

// Function to store user input values
void MainWindow::storeValues()
{
    // Retrieve text from QTextEdit widgets using toPlainText()
    storedValues["dateTime"] = ui->lineEdit_dateTime->toPlainText();   // Use toPlainText() for QTextEdit
>>>>>>> main
    storedValues["driver"] = ui->textEdit_driver->toPlainText();
    storedValues["weather"] = ui->textEdit_weather->toPlainText();
    storedValues["other"] = ui->textEdit_other->toPlainText();

<<<<<<< HEAD
    QByteArray binaryData;
    QDataStream out(&binaryData, QIODevice::WriteOnly);
    out << storedValues;

    qDebug() << "First bytes of binary data: " << binaryData.left(10).toHex();
}

=======
    qDebug() << "Stored Values: " << storedValues;  // Debugging: Print stored values
}

// Function to retrieve stored values
>>>>>>> main
QMap<QString, QString> MainWindow::getStoredValues() const
{
    return storedValues;
}

<<<<<<< HEAD
void MainWindow::on_pushButton_clicked()
{
    storeValues();
    this->hide();

=======
// Open SecondWindow when button is clicked
void MainWindow::on_pushButton_clicked()
{
    storeValues();  // Save values before opening SecondWindow

    this->hide();  // Hide the current MainWindow

    // Pass MainWindow reference to SecondWindow
>>>>>>> main
    SecondWindow *secWind = new SecondWindow(this);
    secWind->setModal(true);
    secWind->exec();

<<<<<<< HEAD
=======
    // Show MainWindow again after SecondWindow closes
>>>>>>> main
    this->show();
}
