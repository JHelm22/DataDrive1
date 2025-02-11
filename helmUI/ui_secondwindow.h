/********************************************************************************
** Form generated from reading UI file 'secondwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.8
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
    QLabel *label_dateTime;
    QLabel *label_driver;
    QLabel *label_weather;
    QLabel *label_other;

    void setupUi(QDialog *SecondWindow)
    {
        if (SecondWindow->objectName().isEmpty())
            SecondWindow->setObjectName(QString::fromUtf8("SecondWindow"));
        SecondWindow->resize(873, 599);
        label = new QLabel(SecondWindow);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(90, 10, 271, 71));
        pushButton = new QPushButton(SecondWindow);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(100, 100, 111, 29));
        label_dateTime = new QLabel(SecondWindow);
        label_dateTime->setObjectName(QString::fromUtf8("label_dateTime"));
        label_dateTime->setGeometry(QRect(110, 160, 621, 61));
        label_driver = new QLabel(SecondWindow);
        label_driver->setObjectName(QString::fromUtf8("label_driver"));
        label_driver->setGeometry(QRect(110, 230, 621, 71));
        label_weather = new QLabel(SecondWindow);
        label_weather->setObjectName(QString::fromUtf8("label_weather"));
        label_weather->setGeometry(QRect(110, 330, 621, 71));
        label_other = new QLabel(SecondWindow);
        label_other->setObjectName(QString::fromUtf8("label_other"));
        label_other->setGeometry(QRect(110, 420, 601, 101));

        retranslateUi(SecondWindow);

        QMetaObject::connectSlotsByName(SecondWindow);
    } // setupUi

    void retranslateUi(QDialog *SecondWindow)
    {
        SecondWindow->setWindowTitle(QCoreApplication::translate("SecondWindow", "Dialog", nullptr));
        SecondWindow->setProperty("message", QVariant(QCoreApplication::translate("SecondWindow", "Second screen", nullptr)));
        label->setText(QCoreApplication::translate("SecondWindow", "Data Recorded", nullptr));
        pushButton->setText(QCoreApplication::translate("SecondWindow", "Edit metadata", nullptr));
        label_dateTime->setText(QCoreApplication::translate("SecondWindow", "Date, Time: Updated live", nullptr));
        label_driver->setText(QCoreApplication::translate("SecondWindow", "Driver", nullptr));
        label_weather->setText(QCoreApplication::translate("SecondWindow", "Weather", nullptr));
        label_other->setText(QCoreApplication::translate("SecondWindow", "Other", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SecondWindow: public Ui_SecondWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWINDOW_H
