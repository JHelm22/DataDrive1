#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include <QMap>
#include <QPushButton>
#include <QProcess>
<<<<<<< HEAD
=======
#include <QLabel>
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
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
<<<<<<< HEAD
    void on_pushButton_clicked();  // Existing slot for returning to MainWindow
    void onApproveAndRunClicked(); // New slot for running executable
    void onEndRunClicked();
    void onMergeClicked();
    void onUploadClicked();

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;  // Reference to MainWindow
    QPushButton *approveAndRunButton;  // Button for approving and running
    QPushButton *endRunButton;
    QPushButton *mergeButton;
    QPushButton *uploadButton;

    QProcess *process; //QProcess pointer for starting run
    QProcess *process2; //QProcess for the mat to csv conversion
    QProcess *process3; //QProcess for the mergine of csv files
    QProcess *process4; //QProcess for the upload to database

    QVariant storedData;
    QMap<QString, QString> storedValues;
=======
    void on_pushButton_clicked();  // Slot for returning to MainWindow
    void onApproveAndRunClicked(); // Slot for running an executable
    void onEndRunClicked();        // Slot for ending the process
    void onCheckNetworkClicked();  // Slot for checking and connecting to Wi-Fi
    void onMergeClicked();         // Slot for merging CSV files
    void onUploadClicked();        // Slot for uploading data

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;

    QPushButton *approveAndRunButton;
    QPushButton *endRunButton;
    QPushButton *checkNetworkButton; 
    QPushButton *mergeButton;
    QPushButton *uploadButton;

    QLabel *networkStatusLabel;

    QProcess *process;
    QProcess *process2;
    QProcess *process3;
    QProcess *process4;
    QProcess *wifiProcess;
>>>>>>> 3ae773a3d4803c581982c34c69f7c2461dab429e
};

#endif // SECONDWINDOW_H
