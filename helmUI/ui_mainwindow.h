/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
<<<<<<< HEAD
** Created by: Qt User Interface Compiler version 5.11.3
=======
** Created by: Qt User Interface Compiler version 5.15.8
>>>>>>> main
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
<<<<<<< HEAD
=======
#include <QtWidgets/QGridLayout>
>>>>>>> main
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
<<<<<<< HEAD
#include <QtWidgets/QVBoxLayout>
=======
>>>>>>> main
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
<<<<<<< HEAD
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
=======
    QPushButton *pushButton;
    QWidget *layoutWidget;
    QGridLayout *gridLayout_5;
    QLabel *label_5;
    QTextEdit *textEdit_driver;
    QWidget *layoutWidget_2;
    QGridLayout *gridLayout_6;
    QLabel *label_6;
    QTextEdit *textEdit_weather;
    QWidget *layoutWidget_3;
    QGridLayout *gridLayout_7;
    QLabel *label_7;
    QTextEdit *textEdit_other;
    QWidget *layoutWidget1;
    QGridLayout *gridLayout;
    QLabel *label;
    QTextEdit *lineEdit_dateTime;
    QLabel *dateTimeLabel;
>>>>>>> main
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
<<<<<<< HEAD
            MainWindow->setObjectName(QStringLiteral("MainWindow"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QStringLiteral("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        layout_datetime = new QVBoxLayout();
        layout_datetime->setObjectName(QStringLiteral("layout_datetime"));
        label = new QLabel(centralwidget);
        label->setObjectName(QStringLiteral("label"));

        layout_datetime->addWidget(label);

        lineEdit_dateTime = new QTextEdit(centralwidget);
        lineEdit_dateTime->setObjectName(QStringLiteral("lineEdit_dateTime"));

        layout_datetime->addWidget(lineEdit_dateTime);


        verticalLayout->addLayout(layout_datetime);

        layout_driver = new QVBoxLayout();
        layout_driver->setObjectName(QStringLiteral("layout_driver"));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName(QStringLiteral("label_5"));

        layout_driver->addWidget(label_5);

        textEdit_driver = new QTextEdit(centralwidget);
        textEdit_driver->setObjectName(QStringLiteral("textEdit_driver"));

        layout_driver->addWidget(textEdit_driver);


        verticalLayout->addLayout(layout_driver);

        layout_weather = new QVBoxLayout();
        layout_weather->setObjectName(QStringLiteral("layout_weather"));
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName(QStringLiteral("label_6"));

        layout_weather->addWidget(label_6);

        textEdit_weather = new QTextEdit(centralwidget);
        textEdit_weather->setObjectName(QStringLiteral("textEdit_weather"));

        layout_weather->addWidget(textEdit_weather);


        verticalLayout->addLayout(layout_weather);

        layout_other = new QVBoxLayout();
        layout_other->setObjectName(QStringLiteral("layout_other"));
        label_7 = new QLabel(centralwidget);
        label_7->setObjectName(QStringLiteral("label_7"));

        layout_other->addWidget(label_7);

        textEdit_other = new QTextEdit(centralwidget);
        textEdit_other->setObjectName(QStringLiteral("textEdit_other"));

        layout_other->addWidget(textEdit_other);


        verticalLayout->addLayout(layout_other);

        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName(QStringLiteral("pushButton"));

        verticalLayout->addWidget(pushButton, 0, Qt::AlignRight);

        verticalLayout->setStretch(3, 1);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QStringLiteral("menubar"));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QStringLiteral("statusbar"));
=======
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(812, 599);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(690, 510, 83, 29));
        layoutWidget = new QWidget(centralwidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(60, 150, 671, 114));
        gridLayout_5 = new QGridLayout(layoutWidget);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        gridLayout_5->setContentsMargins(0, 0, 0, 0);
        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout_5->addWidget(label_5, 0, 0, 1, 1);

        textEdit_driver = new QTextEdit(layoutWidget);
        textEdit_driver->setObjectName(QString::fromUtf8("textEdit_driver"));

        gridLayout_5->addWidget(textEdit_driver, 1, 0, 1, 1);

        layoutWidget_2 = new QWidget(centralwidget);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(60, 270, 671, 114));
        gridLayout_6 = new QGridLayout(layoutWidget_2);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        gridLayout_6->setContentsMargins(0, 0, 0, 0);
        label_6 = new QLabel(layoutWidget_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout_6->addWidget(label_6, 0, 0, 1, 1);

        textEdit_weather = new QTextEdit(layoutWidget_2);
        textEdit_weather->setObjectName(QString::fromUtf8("textEdit_weather"));

        gridLayout_6->addWidget(textEdit_weather, 1, 0, 1, 1);

        layoutWidget_3 = new QWidget(centralwidget);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(60, 390, 671, 114));
        gridLayout_7 = new QGridLayout(layoutWidget_3);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        gridLayout_7->setContentsMargins(0, 0, 0, 0);
        label_7 = new QLabel(layoutWidget_3);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout_7->addWidget(label_7, 0, 0, 1, 1);

        textEdit_other = new QTextEdit(layoutWidget_3);
        textEdit_other->setObjectName(QString::fromUtf8("textEdit_other"));

        gridLayout_7->addWidget(textEdit_other, 1, 0, 1, 1);

        layoutWidget1 = new QWidget(centralwidget);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(60, 30, 671, 114));
        gridLayout = new QGridLayout(layoutWidget1);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget1);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout->addWidget(label, 0, 0, 1, 1);

        lineEdit_dateTime = new QTextEdit(layoutWidget1);
        lineEdit_dateTime->setObjectName(QString::fromUtf8("lineEdit_dateTime"));

        gridLayout->addWidget(lineEdit_dateTime, 1, 0, 1, 1);

        dateTimeLabel = new QLabel(centralwidget);
        dateTimeLabel->setObjectName(QString::fromUtf8("dateTimeLabel"));
        dateTimeLabel->setGeometry(QRect(70, 10, 611, 20));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 812, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
>>>>>>> main
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
<<<<<<< HEAD
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QApplication::translate("MainWindow", "Date & Time", nullptr));
        label_5->setText(QApplication::translate("MainWindow", "Driver", nullptr));
        label_6->setText(QApplication::translate("MainWindow", "Weather Conditions", nullptr));
        label_7->setText(QApplication::translate("MainWindow", "Other", nullptr));
        pushButton->setText(QApplication::translate("MainWindow", "Next >", nullptr));
=======
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "Next >", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Driver", nullptr));
        textEdit_driver->setHtml(QCoreApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Weather Conditions", nullptr));
        textEdit_weather->setHtml(QCoreApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Other", nullptr));
        textEdit_other->setHtml(QCoreApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Date & Time", nullptr));
        lineEdit_dateTime->setHtml(QCoreApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        dateTimeLabel->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
>>>>>>> main
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
