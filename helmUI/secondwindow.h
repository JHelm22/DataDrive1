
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
    explicit SecondWindow(MainWindow *mainWin, QWidget *parent = nullptr);
    ~SecondWindow();

private slots:
    void on_pushButton_clicked();  // Slot for returning to MainWindow
    void onApproveAndRunClicked(); // Slot for running an executable
    void onEndRunClicked();        // Slot for ending the process
    void onCheckNetworkClicked();  // Slot for checking and connecting to Wi-Fi
    void onMergeClicked();         // Slot for merging CSV files
    void onUploadClicked();        // Slot for uploading data
    void onDriveUploadClicked();

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;

    QPushButton *approveAndRunButton;
    QPushButton *endRunButton;
    QPushButton *checkNetworkButton;
    QPushButton *mergeButton;
    QPushButton *uploadButton;
    QPushButton *driveUploadButton;

    QLabel *networkStatusLabel;

    QProcess *process;
    QProcess *process2;
    QProcess *process3;
    QProcess *process4;
    QProcess *process5;
    QProcess *wifiProcess;

    QVariant storedData;
    QMap<QString, QString> storedValues;
};

#endif // SECONDWINDOW_H
