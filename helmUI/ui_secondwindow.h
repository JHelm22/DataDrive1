/********************************************************************************
** Form generated from reading UI file 'secondwindow.ui'
**
<<<<<<< HEAD
** Created by: Qt User Interface Compiler version 5.11.3
=======
** Created by: Qt User Interface Compiler version 5.15.8
>>>>>>> main
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SECONDWINDOW_H
#define UI_SECONDWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
<<<<<<< HEAD
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
=======
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
>>>>>>> main

QT_BEGIN_NAMESPACE

class Ui_SecondWindow
{
public:
<<<<<<< HEAD
    QVBoxLayout *verticalLayout;
=======
>>>>>>> main
    QLabel *label;
    QPushButton *pushButton;
    QLabel *label_dateTime;
    QLabel *label_driver;
    QLabel *label_weather;
    QLabel *label_other;
<<<<<<< HEAD
    QLabel *networkStatusLabel;
    QHBoxLayout *horizontalLayout;
    QPushButton *checkNetworkButton;
    QPushButton *approveAndRunButton;
    QPushButton *endRunButton;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *mergeButton;
    QPushButton *uploadButton;
    QPushButton *driveUploadButton;
=======
>>>>>>> main

    void setupUi(QDialog *SecondWindow)
    {
        if (SecondWindow->objectName().isEmpty())
<<<<<<< HEAD
            SecondWindow->setObjectName(QStringLiteral("SecondWindow"));
        SecondWindow->resize(350, 289);
        verticalLayout = new QVBoxLayout(SecondWindow);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        label = new QLabel(SecondWindow);
        label->setObjectName(QStringLiteral("label"));

        verticalLayout->addWidget(label);

        pushButton = new QPushButton(SecondWindow);
        pushButton->setObjectName(QStringLiteral("pushButton"));

        verticalLayout->addWidget(pushButton);

        label_dateTime = new QLabel(SecondWindow);
        label_dateTime->setObjectName(QStringLiteral("label_dateTime"));
        label_dateTime->setWordWrap(true);

        verticalLayout->addWidget(label_dateTime);

        label_driver = new QLabel(SecondWindow);
        label_driver->setObjectName(QStringLiteral("label_driver"));
        label_driver->setWordWrap(true);

        verticalLayout->addWidget(label_driver);

        label_weather = new QLabel(SecondWindow);
        label_weather->setObjectName(QStringLiteral("label_weather"));
        label_weather->setWordWrap(true);

        verticalLayout->addWidget(label_weather);

        label_other = new QLabel(SecondWindow);
        label_other->setObjectName(QStringLiteral("label_other"));
        label_other->setWordWrap(true);

        verticalLayout->addWidget(label_other);

        networkStatusLabel = new QLabel(SecondWindow);
        networkStatusLabel->setObjectName(QStringLiteral("networkStatusLabel"));

        verticalLayout->addWidget(networkStatusLabel);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        checkNetworkButton = new QPushButton(SecondWindow);
        checkNetworkButton->setObjectName(QStringLiteral("checkNetworkButton"));

        horizontalLayout->addWidget(checkNetworkButton);

        approveAndRunButton = new QPushButton(SecondWindow);
        approveAndRunButton->setObjectName(QStringLiteral("approveAndRunButton"));

        horizontalLayout->addWidget(approveAndRunButton);

        endRunButton = new QPushButton(SecondWindow);
        endRunButton->setObjectName(QStringLiteral("endRunButton"));

        horizontalLayout->addWidget(endRunButton);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        mergeButton = new QPushButton(SecondWindow);
        mergeButton->setObjectName(QStringLiteral("mergeButton"));

        horizontalLayout_2->addWidget(mergeButton);

        uploadButton = new QPushButton(SecondWindow);
        uploadButton->setObjectName(QStringLiteral("uploadButton"));

        horizontalLayout_2->addWidget(uploadButton);

        driveUploadButton = new QPushButton(SecondWindow);
        driveUploadButton->setObjectName(QStringLiteral("driveUploadButton"));

        horizontalLayout_2->addWidget(driveUploadButton);


        verticalLayout->addLayout(horizontalLayout_2);

=======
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
>>>>>>> main

        retranslateUi(SecondWindow);

        QMetaObject::connectSlotsByName(SecondWindow);
    } // setupUi

    void retranslateUi(QDialog *SecondWindow)
    {
<<<<<<< HEAD
        SecondWindow->setWindowTitle(QApplication::translate("SecondWindow", "Metadata Summary", nullptr));
        label->setText(QApplication::translate("SecondWindow", "Data Recorded", nullptr));
        pushButton->setText(QApplication::translate("SecondWindow", "Edit Metadata", nullptr));
        label_dateTime->setText(QApplication::translate("SecondWindow", "Date, Time: Updated live", nullptr));
        label_driver->setText(QApplication::translate("SecondWindow", "Driver", nullptr));
        label_weather->setText(QApplication::translate("SecondWindow", "Weather", nullptr));
        label_other->setText(QApplication::translate("SecondWindow", "Other", nullptr));
        networkStatusLabel->setText(QApplication::translate("SecondWindow", "Network Status: Unknown", nullptr));
        checkNetworkButton->setText(QApplication::translate("SecondWindow", "Check Network", nullptr));
        approveAndRunButton->setText(QApplication::translate("SecondWindow", "Approve and Run", nullptr));
        endRunButton->setText(QApplication::translate("SecondWindow", "End Run", nullptr));
        mergeButton->setText(QApplication::translate("SecondWindow", "Merge", nullptr));
        uploadButton->setText(QApplication::translate("SecondWindow", "Upload", nullptr));
        driveUploadButton->setText(QApplication::translate("SecondWindow", "Google Upload", nullptr));
=======
        SecondWindow->setWindowTitle(QCoreApplication::translate("SecondWindow", "Dialog", nullptr));
        SecondWindow->setProperty("message", QVariant(QCoreApplication::translate("SecondWindow", "Second screen", nullptr)));
        label->setText(QCoreApplication::translate("SecondWindow", "Data Recorded", nullptr));
        pushButton->setText(QCoreApplication::translate("SecondWindow", "Edit metadata", nullptr));
        label_dateTime->setText(QCoreApplication::translate("SecondWindow", "Date, Time: Updated live", nullptr));
        label_driver->setText(QCoreApplication::translate("SecondWindow", "Driver", nullptr));
        label_weather->setText(QCoreApplication::translate("SecondWindow", "Weather", nullptr));
        label_other->setText(QCoreApplication::translate("SecondWindow", "Other", nullptr));
>>>>>>> main
    } // retranslateUi

};

namespace Ui {
    class SecondWindow: public Ui_SecondWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWINDOW_H
