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

    // Set central widget for proper layout scaling
    this->setCentralWidget(ui->centralwidget);

    // Set tab order
    setTabOrder(ui->lineEdit_dateTime, ui->textEdit_driver);
    setTabOrder(ui->textEdit_driver, ui->textEdit_weather);
    setTabOrder(ui->textEdit_weather, ui->pushButton);

    // Make text edits focusable
    ui->lineEdit_dateTime->setFocusPolicy(Qt::StrongFocus);
    ui->textEdit_driver->setFocusPolicy(Qt::StrongFocus);
    ui->textEdit_weather->setFocusPolicy(Qt::StrongFocus);

    // Optional: scrollbars in case text gets long
    ui->textEdit_driver->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    // ui->textEdit_other->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    ui->textEdit_driver->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->textEdit_weather->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    // ui->textEdit_other->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    updateDateTime();

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    timer->start(1000);  // Update every second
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
    // storedValues["other"] = ui->textEdit_other->toPlainText();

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
