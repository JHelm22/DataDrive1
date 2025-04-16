/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QVBoxLayout *layout_datetime;
    QLabel *label;
    QTextEdit *lineEdit_dateTime;
    QVBoxLayout *layout_driver;
    QLabel *label_5;
    QTextEdit *textEdit_driver;
    QVBoxLayout *layout_weather;
    QLabel *label_6;
    QTextEdit *textEdit_weather;
    QVBoxLayout *layout_other;
    QLabel *label_7;
    QTextEdit *textEdit_other;
    QPushButton *pushButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        layout_datetime = new QVBoxLayout();
        layout_datetime->setObjectName("layout_datetime");
        label = new QLabel(centralwidget);
        label->setObjectName("label");

        layout_datetime->addWidget(label);

        lineEdit_dateTime = new QTextEdit(centralwidget);
        lineEdit_dateTime->setObjectName("lineEdit_dateTime");

        layout_datetime->addWidget(lineEdit_dateTime);


        verticalLayout->addLayout(layout_datetime);

        layout_driver = new QVBoxLayout();
        layout_driver->setObjectName("layout_driver");
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");

        layout_driver->addWidget(label_5);

        textEdit_driver = new QTextEdit(centralwidget);
        textEdit_driver->setObjectName("textEdit_driver");

        layout_driver->addWidget(textEdit_driver);


        verticalLayout->addLayout(layout_driver);

        layout_weather = new QVBoxLayout();
        layout_weather->setObjectName("layout_weather");
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");

        layout_weather->addWidget(label_6);

        textEdit_weather = new QTextEdit(centralwidget);
        textEdit_weather->setObjectName("textEdit_weather");

        layout_weather->addWidget(textEdit_weather);


        verticalLayout->addLayout(layout_weather);

        layout_other = new QVBoxLayout();
        layout_other->setObjectName("layout_other");
        label_7 = new QLabel(centralwidget);
        label_7->setObjectName("label_7");

        layout_other->addWidget(label_7);

        textEdit_other = new QTextEdit(centralwidget);
        textEdit_other->setObjectName("textEdit_other");

        layout_other->addWidget(textEdit_other);


        verticalLayout->addLayout(layout_other);

        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName("pushButton");

        verticalLayout->addWidget(pushButton, 0, Qt::AlignRight);

        verticalLayout->setStretch(3, 1);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Date & Time", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Driver", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Weather Conditions", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Other", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "Next >", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
