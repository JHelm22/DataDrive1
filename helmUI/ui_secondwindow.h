/********************************************************************************
** Form generated from reading UI file 'secondwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.11.3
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
    QHBoxLayout *horizontalLayout;
    QPushButton *approveAndRunButton;
    QPushButton *endRunButton;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *mergeButton;
    QPushButton *uploadButton;
    QPushButton *driveUploadButton;

    void setupUi(QDialog *SecondWindow)
    {
        if (SecondWindow->objectName().isEmpty())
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

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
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


        retranslateUi(SecondWindow);

        QMetaObject::connectSlotsByName(SecondWindow);
    } // setupUi

    void retranslateUi(QDialog *SecondWindow)
    {
        SecondWindow->setWindowTitle(QApplication::translate("SecondWindow", "Metadata Summary", nullptr));
        label->setText(QApplication::translate("SecondWindow", "Data Recorded", nullptr));
        pushButton->setText(QApplication::translate("SecondWindow", "Edit Metadata", nullptr));
        label_dateTime->setText(QApplication::translate("SecondWindow", "Date, Time: Updated live", nullptr));
        label_driver->setText(QApplication::translate("SecondWindow", "Driver", nullptr));
        label_weather->setText(QApplication::translate("SecondWindow", "Weather", nullptr));
        approveAndRunButton->setText(QApplication::translate("SecondWindow", "Approve and Run", nullptr));
        endRunButton->setText(QApplication::translate("SecondWindow", "End Run", nullptr));
        mergeButton->setText(QApplication::translate("SecondWindow", "Merge", nullptr));
        uploadButton->setText(QApplication::translate("SecondWindow", "Upload", nullptr));
        driveUploadButton->setText(QApplication::translate("SecondWindow", "Google Upload", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SecondWindow: public Ui_SecondWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDWINDOW_H
