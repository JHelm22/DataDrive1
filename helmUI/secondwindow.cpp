#include "secondwindow.h"
#include "ui_secondwindow.h"

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)  // Store reference to MainWindow
{
    ui->setupUi(this);

    // Retrieve stored values from MainWindow
    if (mainWindow)
    {
        QMap<QString, QString> storedValues = mainWindow->getStoredValues();
        ui->textEdit_dateTime->setPlainText("Date & Time: " + storedValues["dateTime"]);
        ui->textEdit_driver->setPlainText("Driver: " + storedValues["driver"]);
        ui->textEdit_weather->setPlainText("Weather: " + storedValues["weather"]);
        ui->textEdit_other->setPlainText("Other: " + storedValues["other"]);
    }
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

// Return to MainWindow
void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) {
        mainWindow->show();  // Show MainWindow again
    }
    this->close();  // Close SecondWindow
}
