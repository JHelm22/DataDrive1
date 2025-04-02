#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>
#include <QMap>
#include <QVariant>
#include <QProcess>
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
    void on_pushButton_clicked();     // Return to MainWindow
    void onApproveAndRunClicked();    // Start external app
    void onEndRunClicked();           // Terminate process
    void onCheckNetworkClicked();     // Connect to Wi-Fi
    void onMergeClicked();            // Run merge script
    void onUploadClicked();           // Upload data

private:
    Ui::SecondWindow *ui;
    MainWindow *mainWindow;

    QProcess *process;
    QProcess *process2;
    QProcess *process3;
    QProcess *process4;
    QProcess *wifiProcess;

    QVariant storedData;
    QMap<QString, QString> storedValues;
};

#endif // SECONDWINDOW_H
