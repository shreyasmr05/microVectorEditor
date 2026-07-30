/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "canvasview.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnNew;
    QPushButton *btnOpen;
    QPushButton *btnClose;
    QPushButton *btnSelect;
    QPushButton *btnAddText;
    QPushButton *btnAddRect;
    QPushButton *btnAddCircle;
    QPushButton *btnAddHexagon;
    QPushButton *btnAddLine;
    QPushButton *btnFreehand;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *btnSave;
    QPushButton *btnSaveAs;
    QPushButton *btnCut;
    QPushButton *btnCopy;
    QPushButton *btnPaste;
    QPushButton *btnDelete;
    QLabel *lblScale;
    QSlider *sliderScale;
    QLabel *label_5;
    QPushButton *btnToggleStroke;
    QLabel *label_2;
    QPushButton *btnStrokeRed;
    QPushButton *btnStrokeYellow;
    QPushButton *btnStrokeGreen;
    QPushButton *btnStrokeBlue;
    QPushButton *btnStrokeDefault;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *btnUndo;
    QPushButton *btnRedo;
    QLabel *label_3;
    QSlider *sliderStroke;
    QLabel *label_4;
    QSlider *sliderRadius;
    QLabel *label;
    QPushButton *btnFillRed;
    QPushButton *btnFillYellow;
    QPushButton *btnFillGreen;
    QPushButton *btnFillBlue;
    QLabel *label_6;
    QPushButton *btnFillDefault;
    canvasview *graphicsView;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1100, 800);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnNew = new QPushButton(centralwidget);
        btnNew->setObjectName("btnNew");
        btnNew->setMaximumSize(QSize(60, 16777215));

        horizontalLayout->addWidget(btnNew);

        btnOpen = new QPushButton(centralwidget);
        btnOpen->setObjectName("btnOpen");
        btnOpen->setMaximumSize(QSize(60, 16777215));

        horizontalLayout->addWidget(btnOpen);

        btnClose = new QPushButton(centralwidget);
        btnClose->setObjectName("btnClose");
        btnClose->setMaximumSize(QSize(60, 16777215));

        horizontalLayout->addWidget(btnClose);

        btnSelect = new QPushButton(centralwidget);
        btnSelect->setObjectName("btnSelect");
        btnSelect->setCheckable(false);

        horizontalLayout->addWidget(btnSelect);

        btnAddText = new QPushButton(centralwidget);
        btnAddText->setObjectName("btnAddText");

        horizontalLayout->addWidget(btnAddText);

        btnAddRect = new QPushButton(centralwidget);
        btnAddRect->setObjectName("btnAddRect");

        horizontalLayout->addWidget(btnAddRect);

        btnAddCircle = new QPushButton(centralwidget);
        btnAddCircle->setObjectName("btnAddCircle");

        horizontalLayout->addWidget(btnAddCircle);

        btnAddHexagon = new QPushButton(centralwidget);
        btnAddHexagon->setObjectName("btnAddHexagon");

        horizontalLayout->addWidget(btnAddHexagon);

        btnAddLine = new QPushButton(centralwidget);
        btnAddLine->setObjectName("btnAddLine");

        horizontalLayout->addWidget(btnAddLine);

        btnFreehand = new QPushButton(centralwidget);
        btnFreehand->setObjectName("btnFreehand");

        horizontalLayout->addWidget(btnFreehand);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        btnSave = new QPushButton(centralwidget);
        btnSave->setObjectName("btnSave");

        horizontalLayout_2->addWidget(btnSave);

        btnSaveAs = new QPushButton(centralwidget);
        btnSaveAs->setObjectName("btnSaveAs");

        horizontalLayout_2->addWidget(btnSaveAs);

        btnCut = new QPushButton(centralwidget);
        btnCut->setObjectName("btnCut");
        btnCut->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_2->addWidget(btnCut);

        btnCopy = new QPushButton(centralwidget);
        btnCopy->setObjectName("btnCopy");
        btnCopy->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_2->addWidget(btnCopy);

        btnPaste = new QPushButton(centralwidget);
        btnPaste->setObjectName("btnPaste");
        btnPaste->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_2->addWidget(btnPaste);

        btnDelete = new QPushButton(centralwidget);
        btnDelete->setObjectName("btnDelete");
        btnDelete->setMinimumSize(QSize(70, 0));
        btnDelete->setMaximumSize(QSize(70, 16777215));

        horizontalLayout_2->addWidget(btnDelete);

        lblScale = new QLabel(centralwidget);
        lblScale->setObjectName("lblScale");

        horizontalLayout_2->addWidget(lblScale);

        sliderScale = new QSlider(centralwidget);
        sliderScale->setObjectName("sliderScale");
        sliderScale->setMinimum(10);
        sliderScale->setMaximum(300);
        sliderScale->setValue(100);
        sliderScale->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout_2->addWidget(sliderScale);

        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");

        horizontalLayout_2->addWidget(label_5);

        btnToggleStroke = new QPushButton(centralwidget);
        btnToggleStroke->setObjectName("btnToggleStroke");
        btnToggleStroke->setMaximumSize(QSize(20, 16777215));
        btnToggleStroke->setAutoFillBackground(false);
        btnToggleStroke->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));

        horizontalLayout_2->addWidget(btnToggleStroke);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        horizontalLayout_2->addWidget(label_2);

        btnStrokeRed = new QPushButton(centralwidget);
        btnStrokeRed->setObjectName("btnStrokeRed");
        btnStrokeRed->setMaximumSize(QSize(20, 16777215));
        btnStrokeRed->setAutoFillBackground(false);
        btnStrokeRed->setStyleSheet(QString::fromUtf8("background-color: red;"));

        horizontalLayout_2->addWidget(btnStrokeRed);

        btnStrokeYellow = new QPushButton(centralwidget);
        btnStrokeYellow->setObjectName("btnStrokeYellow");
        btnStrokeYellow->setMaximumSize(QSize(20, 16777215));
        btnStrokeYellow->setAutoFillBackground(false);
        btnStrokeYellow->setStyleSheet(QString::fromUtf8("background-color: yellow;"));

        horizontalLayout_2->addWidget(btnStrokeYellow);

        btnStrokeGreen = new QPushButton(centralwidget);
        btnStrokeGreen->setObjectName("btnStrokeGreen");
        btnStrokeGreen->setMaximumSize(QSize(20, 16777215));
        btnStrokeGreen->setAutoFillBackground(false);
        btnStrokeGreen->setStyleSheet(QString::fromUtf8("background-color: green;"));

        horizontalLayout_2->addWidget(btnStrokeGreen);

        btnStrokeBlue = new QPushButton(centralwidget);
        btnStrokeBlue->setObjectName("btnStrokeBlue");
        btnStrokeBlue->setMaximumSize(QSize(20, 16777215));
        btnStrokeBlue->setAutoFillBackground(false);
        btnStrokeBlue->setStyleSheet(QString::fromUtf8("background-color: blue;"));

        horizontalLayout_2->addWidget(btnStrokeBlue);

        btnStrokeDefault = new QPushButton(centralwidget);
        btnStrokeDefault->setObjectName("btnStrokeDefault");
        btnStrokeDefault->setMaximumSize(QSize(20, 16777215));
        btnStrokeDefault->setAutoFillBackground(false);
        btnStrokeDefault->setStyleSheet(QString::fromUtf8("background-color: black"));

        horizontalLayout_2->addWidget(btnStrokeDefault);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        btnUndo = new QPushButton(centralwidget);
        btnUndo->setObjectName("btnUndo");
        btnUndo->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_6->addWidget(btnUndo);

        btnRedo = new QPushButton(centralwidget);
        btnRedo->setObjectName("btnRedo");
        btnRedo->setMaximumSize(QSize(60, 16777215));

        horizontalLayout_6->addWidget(btnRedo);

        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        horizontalLayout_6->addWidget(label_3);

        sliderStroke = new QSlider(centralwidget);
        sliderStroke->setObjectName("sliderStroke");
        sliderStroke->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout_6->addWidget(sliderStroke);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        horizontalLayout_6->addWidget(label_4);

        sliderRadius = new QSlider(centralwidget);
        sliderRadius->setObjectName("sliderRadius");
        sliderRadius->setOrientation(Qt::Orientation::Horizontal);

        horizontalLayout_6->addWidget(sliderRadius);

        label = new QLabel(centralwidget);
        label->setObjectName("label");

        horizontalLayout_6->addWidget(label);

        btnFillRed = new QPushButton(centralwidget);
        btnFillRed->setObjectName("btnFillRed");
        btnFillRed->setMaximumSize(QSize(20, 16777215));
        btnFillRed->setAutoFillBackground(false);
        btnFillRed->setStyleSheet(QString::fromUtf8("background-color: red"));

        horizontalLayout_6->addWidget(btnFillRed);

        btnFillYellow = new QPushButton(centralwidget);
        btnFillYellow->setObjectName("btnFillYellow");
        btnFillYellow->setMaximumSize(QSize(20, 16777215));
        btnFillYellow->setAutoFillBackground(false);
        btnFillYellow->setStyleSheet(QString::fromUtf8("background-color: yellow"));

        horizontalLayout_6->addWidget(btnFillYellow);

        btnFillGreen = new QPushButton(centralwidget);
        btnFillGreen->setObjectName("btnFillGreen");
        btnFillGreen->setMaximumSize(QSize(20, 16777215));
        btnFillGreen->setAutoFillBackground(false);
        btnFillGreen->setStyleSheet(QString::fromUtf8("background-color: green"));

        horizontalLayout_6->addWidget(btnFillGreen);

        btnFillBlue = new QPushButton(centralwidget);
        btnFillBlue->setObjectName("btnFillBlue");
        btnFillBlue->setMaximumSize(QSize(20, 16777215));
        btnFillBlue->setAutoFillBackground(false);
        btnFillBlue->setStyleSheet(QString::fromUtf8("background-color: blue"));

        horizontalLayout_6->addWidget(btnFillBlue);

        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");

        horizontalLayout_6->addWidget(label_6);

        btnFillDefault = new QPushButton(centralwidget);
        btnFillDefault->setObjectName("btnFillDefault");
        btnFillDefault->setMaximumSize(QSize(20, 16777215));
        btnFillDefault->setAutoFillBackground(false);
        btnFillDefault->setStyleSheet(QString::fromUtf8("background-color: white"));

        horizontalLayout_6->addWidget(btnFillDefault);


        verticalLayout->addLayout(horizontalLayout_6);

        graphicsView = new canvasview(centralwidget);
        graphicsView->setObjectName("graphicsView");

        verticalLayout->addWidget(graphicsView);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Vector Editor Pro", nullptr));
        btnNew->setText(QCoreApplication::translate("MainWindow", "New", nullptr));
        btnOpen->setText(QCoreApplication::translate("MainWindow", "Open", nullptr));
        btnClose->setText(QCoreApplication::translate("MainWindow", "Close", nullptr));
        btnSelect->setText(QCoreApplication::translate("MainWindow", "Select / Cursor", nullptr));
        btnAddText->setText(QCoreApplication::translate("MainWindow", "Text", nullptr));
        btnAddRect->setText(QCoreApplication::translate("MainWindow", "Rectangle", nullptr));
        btnAddCircle->setText(QCoreApplication::translate("MainWindow", "Circle", nullptr));
        btnAddHexagon->setText(QCoreApplication::translate("MainWindow", "Hexagon", nullptr));
        btnAddLine->setText(QCoreApplication::translate("MainWindow", "Line", nullptr));
        btnFreehand->setText(QCoreApplication::translate("MainWindow", "Freehand", nullptr));
        btnSave->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
        btnSaveAs->setText(QCoreApplication::translate("MainWindow", "Save as", nullptr));
        btnCut->setText(QCoreApplication::translate("MainWindow", "Cut", nullptr));
        btnCopy->setText(QCoreApplication::translate("MainWindow", "Copy", nullptr));
        btnPaste->setText(QCoreApplication::translate("MainWindow", "Paste", nullptr));
        btnDelete->setText(QCoreApplication::translate("MainWindow", "Delete", nullptr));
        lblScale->setText(QCoreApplication::translate("MainWindow", "Resize :", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "System Theme : ", nullptr));
        btnToggleStroke->setText(QString());
        label_2->setText(QCoreApplication::translate("MainWindow", "Stroke:", nullptr));
        btnStrokeRed->setText(QString());
        btnStrokeYellow->setText(QString());
        btnStrokeGreen->setText(QString());
        btnStrokeBlue->setText(QString());
        btnStrokeDefault->setText(QString());
        btnUndo->setText(QCoreApplication::translate("MainWindow", "Undo", nullptr));
        btnRedo->setText(QCoreApplication::translate("MainWindow", "Redo", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Stroke width: ", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Roundness : ", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Fill: ", nullptr));
        btnFillRed->setText(QString());
        btnFillYellow->setText(QString());
        btnFillGreen->setText(QString());
        btnFillBlue->setText(QString());
        label_6->setText(QCoreApplication::translate("MainWindow", "No Fill:", nullptr));
        btnFillDefault->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
