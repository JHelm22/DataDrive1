#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include "mainwindow.h"  // Include MainWindow

namespace Ui {
class SecondWindow;
}

class SecondWindow : public QDialog
{
    Q_OBJECT

public:
    explicit SecondWindow(MainWindow *mainWin, QWidget *parent = nullptr);
    ~SecondWindow();

private slots:
    void on_pushButton_clicked();  // Button click event
    void on_SecondWindow_accepted();  // Fix error: ensure this function is declared
    void on_pushButton_pressed();  // Fix error: ensure this function is declared

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;
};

#endif // SECONDWINDOW_H
