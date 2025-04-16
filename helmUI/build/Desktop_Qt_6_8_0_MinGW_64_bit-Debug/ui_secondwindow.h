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
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_SecondWindow
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QPushButton *pushButton;
    QLabel *label_dateTime;
    QLabel *label_driver;
    QLabel *label_weather;
    QLabel *label_other;
    QLabel *networkStatusLabel;
    QHBoxLayout *horizontalLayout;
    QPushButton *checkNetworkButton;
    QPushButton *approveAndRunButton;
    QPushButton *endRunButton;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *mergeButton;
    QPushButton *uploadButton;
    QPushButton *driveUploadButton;

    void setupUi(QDialog *SecondWindow)
    {
        if (SecondWindow->objectName().isEmpty())
            SecondWindow->setObjectName("SecondWindow");
        SecondWindow->resize(350, 289);
        verticalLayout = new QVBoxLayout(SecondWindow);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(SecondWindow);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        pushButton = new QPushButton(SecondWindow);
        pushButton->setObjectName("pushButton");

        verticalLayout->addWidget(pushButton);

        label_dateTime = new QLabel(SecondWindow);
        label_dateTime->setObjectName("label_dateTime");
        label_dateTime->setWordWrap(true);

        verticalLayout->addWidget(label_dateTime);

        label_driver = new QLabel(SecondWindow);
        label_driver->setObjectName("label_driver");
        label_driver->setWordWrap(true);

        verticalLayout->addWidget(label_driver);

        label_weather = new QLabel(SecondWindow);
        label_weather->setObjectName("label_weather");
        label_weather->setWordWrap(true);

        verticalLayout->addWidget(label_weather);

        label_other = new QLabel(SecondWindow);
        label_other->setObjectName("label_other");
        label_other->setWordWrap(true);

        verticalLayout->addWidget(label_other);

        networkStatusLabel = new QLabel(SecondWindow);
        networkStatusLabel->setObjectName("networkStatusLabel");

        verticalLayout->addWidget(networkStatusLabel);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        checkNetworkButton = new QPushButton(SecondWindow);
        checkNetworkButton->setObjectName("checkNetworkButton");

        horizontalLayout->addWidget(checkNetworkButton);

        approveAndRunButton = new QPushButton(SecondWindow);
        approveAndRunButton->setObjectName("approveAndRunButton");

        horizontalLayout->addWidget(approveAndRunButton);

        endRunButton = new QPushButton(SecondWindow);
        endRunButton->setObjectName("endRunButton");

        horizontalLayout->addWidget(endRunButton);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        mergeButton = new QPushButton(SecondWindow);
        mergeButton->setObjectName("mergeButton");

        horizontalLayout_2->addWidget(mergeButton);

        uploadButton = new QPushButton(SecondWindow);
        uploadButton->setObjectName("uploadButton");

        horizontalLayout_2->addWidget(uploadButton);

        driveUploadButton = new QPushButton(SecondWindow);
        driveUploadButton->setObjectName("driveUploadButton");

        horizontalLayout_2->addWidget(driveUploadButton);


        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(SecondWindow);

        QMetaObject::connectSlotsByName(SecondWindow);
    } // setupUi

    void retranslateUi(QDialog *SecondWindow)
    {
        SecondWindow->setWindowTitle(QCoreApplication::translate("SecondWindow", "Metadata Summary", nullptr));
        label->setText(QCoreApplication::translate("SecondWindow", "Data Recorded", nullptr));
        pushButton->setText(QCoreApplication::translate("SecondWindow", "Edit Metadata", nullptr));
        label_dateTime->setText(QCoreApplication::translate("SecondWindow", "Date, Time: Updated live", nullptr));
        label_driver->setText(QCoreApplication::translate("SecondWindow", "Driver", nullptr));
        label_weather->setText(QCoreApplication::translate("SecondWindow", "Weather", nullptr));
        label_other->setText(QCoreApplication::translate("SecondWindow", "Other", nullptr));
        networkStatusLabel->setText(QCoreApplication::translate("SecondWindow", "Network Status: Unknown", nullptr));
        checkNetworkButton->setText(QCoreApplication::translate("SecondWindow", "Check Network", nullptr));
        approveAndRunButton->setText(QCoreApplication::translate("SecondWindow", "Approve and Run", nullptr));
        endRunButton->setText(QCoreApplication::translate("SecondWindow", "End Run", nullptr));
        mergeButton->setText(QCoreApplication::translate("SecondWindow", "Merge", nullptr));
        uploadButton->setText(QCoreApplication::translate("SecondWindow", "Upload", nullptr));
        driveUploadButton->setText(QCoreApplication::translate("SecondWindow", "Google Upload", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SecondWindow: public Ui_SecondWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWINDOW_H
