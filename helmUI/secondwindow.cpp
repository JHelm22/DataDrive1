#include "secondwindow.h"
#include "ui_secondwindow.h"

SecondWindow::SecondWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SecondWindow)
{
    ui->setupUi(this);
}

SecondWindow::~SecondWindow()
{
    delete ui;
}

void SecondWindow::on_pushButton_clicked()
{

}


void SecondWindow::on_SecondWindow_accepted()
{

}

void SecondWindow::on_pushButton_pressed()
{
    // Show the main window again
    MainWindow *mainWin = new MainWindow();
    mainWin->show();

    // Close the second window
    this->close();
}
