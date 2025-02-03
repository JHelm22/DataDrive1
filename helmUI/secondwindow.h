#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include "mainwindow.h"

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

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;  // Reference to MainWindow

    void loadFromDatabase();  // Load values from MariaDB
    void loadFromLocalStorage();  // Load values from local storage
};

#endif // SECONDWINDOW_H
