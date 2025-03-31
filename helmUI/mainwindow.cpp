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

    // Resize the main window
    resize(600, 400);

    // Create a scroll area and set it as the central widget
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // Set the existing central widget (from .ui) as the scroll area’s content
    QWidget *contentWidget = this->centralWidget();
    this->setCentralWidget(scrollArea);
    scrollArea->setWidget(contentWidget);

    // Resize input boxes
    ui->textEdit_driver->setFixedHeight(60);
    ui->textEdit_weather->setFixedHeight(60);
    ui->textEdit_other->setFixedHeight(60);

    // Add scrollbars to QTextEdits
    ui->textEdit_driver->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_other->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_driver->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_other->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // Set initial date and time
    updateDateTime();

    // Start a timer to update every second
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);
}


MainWindow::~MainWindow()
{
    delete ui;
}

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
    storedValues["driver"] = ui->textEdit_driver->toPlainText();
    storedValues["weather"] = ui->textEdit_weather->toPlainText();
    storedValues["other"] = ui->textEdit_other->toPlainText();


    // Convert stored values to QByteArray (binary format)
    QByteArray binaryData;
    QDataStream out(&binaryData, QIODevice::WriteOnly);
    out << storedValues; // Serialize the QMap

    // Display the first few bytes of the binary data
    qDebug() << "First bytes of binary data: " << binaryData.left(10).toHex(); // Prints first 10 bytes in hex

    //qDebug() << "Stored Values: " << storedValues;  // Debugging: Print stored values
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
