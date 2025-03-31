#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"
#include <QDateTime>
#include <QTimer>
#include <QScrollBar>




MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setFixedSize(1000, 580); // Fit small screen

    // Create content widget that will be scrolled
    QWidget *contentWidget = ui->centralwidget; // or create a new one if needed
    contentWidget->setFixedSize(1200, 800); // Simulated large content

    // Create scrollbars
    QScrollBar *vScrollBar = new QScrollBar(Qt::Vertical, this);
    QScrollBar *hScrollBar = new QScrollBar(Qt::Horizontal, this);

    // Position scrollbars
    vScrollBar->setGeometry(width() - 20, 0, 20, height() - 20);  // right edge
    hScrollBar->setGeometry(0, height() - 20, width() - 20, 20);  // bottom edge

    // Connect scrollbars to move the content
    connect(vScrollBar, &QScrollBar::valueChanged, this, [=](int value) {
        contentWidget->move(contentWidget->x(), -value);
    });

    connect(hScrollBar, &QScrollBar::valueChanged, this, [=](int value) {
        contentWidget->move(-value, contentWidget->y());
    });

    // Set scrollbar ranges
    vScrollBar->setRange(0, contentWidget->height() - this->height() + 20);
    hScrollBar->setRange(0, contentWidget->width() - this->width() + 20);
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
