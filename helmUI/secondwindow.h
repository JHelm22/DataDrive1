#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include <QMap>
#include <QPushButton>
#include <QProcess>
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
    void on_pushButton_clicked();  // Existing slot for returning to MainWindow
    void onApproveAndRunClicked(); // New slot for running executable
    void onEndRunClicked();

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;  // Reference to MainWindow
    QPushButton *approveAndRunButton;  // Button for approving and running
    QPushButton *endRunButton;

    QProcess *process; //QProcess pointer for starting run
    QProcess *process2;
};

#endif // SECONDWINDOW_H
