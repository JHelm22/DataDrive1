#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    this->hide();  // Hide the current MainWindow
    SecondWindow *secWind = new SecondWindow(this);  // Pass reference to MainWindow
    secWind->setModal(true);
    secWind->exec();
}



/*
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "secondwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    hide();
    SecondWindow secWind;
    secWind.setModal(true);
    secWind.exec();

}


*/
