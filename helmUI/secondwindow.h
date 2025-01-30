#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QDialog>

namespace Ui {
class SecondWindow;
}

class SecondWindow : public QDialog
{
    Q_OBJECT

public:
    explicit SecondWindow(QWidget *parent = nullptr);
    ~SecondWindow();

private:
    Ui::SecondWindow *ui;

private slots: // Add this section for slots
    void on_pushButton_clicked(); // Declare the slot function
    void on_SecondWindow_accepted();
};

#endif // SECONDWINDOW_H
