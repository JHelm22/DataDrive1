#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"
#include <QDateTime>
#include <QTimer>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Set size for 1024x600 screen
    this->setFixedSize(1000, 580);

    // Wrap central widget in scroll area (safe approach)
    QWidget *originalCentralWidget = ui->centralwidget;
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(originalCentralWidget);
    this->setCentralWidget(scrollArea);

    // Resize input boxes
    ui->textEdit_driver->setFixedHeight(60);
    ui->textEdit_weather->setFixedHeight(60);
    ui->textEdit_other->setFixedHeight(60);

    // Scrollbars for each QTextEdit
    ui->textEdit_driver->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_other->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    ui->textEdit_driver->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_other->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // Initialize and update date/time
    updateDateTime();

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateDateTime()
{
    QString currentDateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    ui->lineEdit_dateTime->setPlainText(currentDateTime);
}

void MainWindow::storeValues()
{
    storedValues["dateTime"] = ui->lineEdit_dateTime->toPlainText();
    storedValues["driver"] = ui->textEdit_driver->toPlainText();
    storedValues["weather"] = ui->textEdit_weather->toPlainText();
    storedValues["other"] = ui->textEdit_other->toPlainText();

    QByteArray binaryData;
    QDataStream out(&binaryData, QIODevice::WriteOnly);
    out << storedValues;

    qDebug() << "First bytes of binary data: " << binaryData.left(10).toHex();
}

QMap<QString, QString> MainWindow::getStoredValues() const
{
    return storedValues;
}

void MainWindow::on_pushButton_clicked()
{
    storeValues();
    this->hide();

    SecondWindow *secWind = new SecondWindow(this);
    secWind->setModal(true);
    secWind->exec();

    this->show();
}
