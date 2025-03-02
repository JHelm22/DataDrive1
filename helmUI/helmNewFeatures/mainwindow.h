#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include <QDateTime>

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

    void storeValues();  // Store entered values
    QMap<QString, QString> getStoredValues() const;  // Retrieve stored values

private slots:
    void on_pushButton_clicked();
    void updateDateTime();

private:
    Ui::MainWindow *ui;
    QMap<QString, QString> storedValues;  // Stores user-entered values
};

#endif // MAINWINDOW_H
