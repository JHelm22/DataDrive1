#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include "mainwindow.h"  // Include MainWindow for reference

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
    void on_pushButton_clicked();
    void on_SecondWindow_accepted();
    void on_pushButton_pressed();

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;  // Pointer to MainWindow
};

#endif // SECONDWINDOW_H
