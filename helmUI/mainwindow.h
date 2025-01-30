#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDateTime>  // Include QDateTime to handle date and time

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();
    void updateDateTime();  // Function to update and display date/time

private:
    Ui::MainWindow *ui;
    QString currentDateTime;  // Variable to store the date and time
};

#endif // MAINWINDOW_H
