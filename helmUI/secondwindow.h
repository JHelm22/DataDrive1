#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include <QMap>
#include <QPushButton>
#include <QProcess>
#include <QLabel>
#include "mainwindow.h"
#include <QDebug>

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
    void onApproveAndRunClicked(); // Slot for running an executable
    void onEndRunClicked();        // Slot for ending the process
    void onCheckNetworkClicked();  // Slot for checking and connecting to Wi-Fi

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;

    QPushButton *approveAndRunButton;
    QPushButton *endRunButton;
    QPushButton *checkNetworkButton; // New button for network check

    QLabel *networkStatusLabel;  // New label to display network status

    QProcess *process;
    QProcess *process2;
    QProcess *wifiProcess; // New QProcess for handling Wi-Fi scan and connection
};

#endif // SECONDWINDOW_H
