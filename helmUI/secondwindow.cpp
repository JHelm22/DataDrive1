#include "secondwindow.h"
#include "ui_secondwindow.h"
#include "mainwindow.h"  // Include MainWindow header

SecondWindow::SecondWindow(MainWindow *mainWin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
    , mainWindow(mainWin)  // Store reference to MainWindow
{
    ui->setupUi(this);
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

void SecondWindow::on_pushButton_clicked()
{
    if (mainWindow) {
        mainWindow->show();  // Show MainWindow again
    }
    this->close();  // Close SecondWindow
}

void SecondWindow::on_SecondWindow_accepted()
{
    // You can add functionality here if needed
}

void SecondWindow::on_pushButton_pressed()
{
    if (mainWindow) {
        mainWindow->show();  // Show MainWindow again
    }
    this->close();  // Close SecondWindow
}
