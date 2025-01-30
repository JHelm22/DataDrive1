/********************************************************************************
** Form generated from reading UI file 'secondwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SECONDWINDOW_H
#define UI_SECONDWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_SecondWindow
{
public:
    QLabel *label;
    QPushButton *pushButton;

    void setupUi(QDialog *SecondWindow)
    {
        if (SecondWindow->objectName().isEmpty())
            SecondWindow->setObjectName("SecondWindow");
        SecondWindow->resize(873, 599);
        label = new QLabel(SecondWindow);
        label->setObjectName("label");
        label->setGeometry(QRect(90, 10, 271, 71));
        pushButton = new QPushButton(SecondWindow);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(100, 100, 111, 29));

        retranslateUi(SecondWindow);

        QMetaObject::connectSlotsByName(SecondWindow);
    } // setupUi

    void retranslateUi(QDialog *SecondWindow)
    {
        SecondWindow->setWindowTitle(QCoreApplication::translate("SecondWindow", "Dialog", nullptr));
        SecondWindow->setProperty("message", QVariant(QCoreApplication::translate("SecondWindow", "Second screen", nullptr)));
        label->setText(QCoreApplication::translate("SecondWindow", "Data Recorded", nullptr));
        pushButton->setText(QCoreApplication::translate("SecondWindow", "Edit metadata", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SecondWindow: public Ui_SecondWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWINDOW_H
