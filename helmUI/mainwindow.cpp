#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include <QDateTime>
#include <QVector>

/* DB integration
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

*/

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

    void storeValues();  // Store values in array and database
    QVector<QMap<QString, QString>> getStoredValues() const;  // Retrieve all stored values

private slots:
    void on_pushButton_clicked();
    void updateDateTime();

private:
    Ui::MainWindow *ui;
    QVector<QMap<QString, QString>> storedValuesArray;  // Stores multiple sets of user-entered values

    // Database handling
    QSqlDatabase db;
    void connectToDatabase();  // Establish MariaDB connection
    void insertIntoDatabase(const QMap<QString, QString> &values);  // Insert values into MariaDB
};

#endif // MAINWINDOW_H
