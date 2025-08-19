/********************************************************************************
** Form generated from reading UI file 'BaseDemo.ui'
**
** Created by: Qt User Interface Compiler version 5.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BASEDEMO_H
#define UI_BASEDEMO_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BaseDemoClass
{
public:
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_8;
    QComboBox *comboBox_DevList;
    QPushButton *pushButton_IPConfig;
    QLabel *label_DisplayImg;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_6;
    QGroupBox *groupBox_Init;
    QVBoxLayout *verticalLayout_3;
    QPushButton *pushButton_Search;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pushButton_Open;
    QPushButton *pushButton_Close;
    QGroupBox *groupBox_GrabbingImage;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_3;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *pushButton_StartGrabbing;
    QPushButton *pushButton_StopGrabbing;
    QHBoxLayout *horizontalLayout_9;
    QGroupBox *groupBox_SaveImg;
    QHBoxLayout *horizontalLayout_7;
    QComboBox *comboBox_ImgType;
    QPushButton *pushButton_SaveImg;
    QGroupBox *groupBox_Parameter;
    QVBoxLayout *verticalLayout_5;
    QGridLayout *gridLayout_2;
    QLabel *label_Gain;
    QLabel *label_Exposure;
    QLineEdit *lineEdit_Exposure;
    QLineEdit *lineEdit_Gain;
    QLabel *label_FrameRate;
    QLineEdit *lineEdit_FrameRate;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *pushButton_GetParameters;
    QPushButton *pushButton_SetParameters;
    QSpacerItem *verticalSpacer;

    void setupUi(QMainWindow *BaseDemoClass)
    {
        if (BaseDemoClass->objectName().isEmpty())
            BaseDemoClass->setObjectName(QStringLiteral("BaseDemoClass"));
        BaseDemoClass->resize(1217, 654);
        centralWidget = new QWidget(BaseDemoClass);
        centralWidget->setObjectName(QStringLiteral("centralWidget"));
        horizontalLayout = new QHBoxLayout(centralWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalLayout->setContentsMargins(5, 5, 5, 5);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(8, 8, 8, 8);
        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QStringLiteral("horizontalLayout_8"));
        comboBox_DevList = new QComboBox(centralWidget);
        comboBox_DevList->setObjectName(QStringLiteral("comboBox_DevList"));

        horizontalLayout_8->addWidget(comboBox_DevList);

        pushButton_IPConfig = new QPushButton(centralWidget);
        pushButton_IPConfig->setObjectName(QStringLiteral("pushButton_IPConfig"));

        horizontalLayout_8->addWidget(pushButton_IPConfig);

        horizontalLayout_8->setStretch(0, 9);
        horizontalLayout_8->setStretch(1, 1);

        verticalLayout->addLayout(horizontalLayout_8);

        label_DisplayImg = new QLabel(centralWidget);
        label_DisplayImg->setObjectName(QStringLiteral("label_DisplayImg"));
        label_DisplayImg->setScaledContents(true);

        verticalLayout->addWidget(label_DisplayImg);

        verticalLayout->setStretch(0, 1);
        verticalLayout->setStretch(1, 20);

        horizontalLayout->addLayout(verticalLayout);

        scrollArea = new QScrollArea(centralWidget);
        scrollArea->setObjectName(QStringLiteral("scrollArea"));
        scrollArea->setMinimumSize(QSize(180, 0));
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QStringLiteral("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 185, 644));
        verticalLayout_6 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setContentsMargins(11, 11, 11, 11);
        verticalLayout_6->setObjectName(QStringLiteral("verticalLayout_6"));
        verticalLayout_6->setContentsMargins(0, 0, 0, 0);
        groupBox_Init = new QGroupBox(scrollAreaWidgetContents);
        groupBox_Init->setObjectName(QStringLiteral("groupBox_Init"));
        groupBox_Init->setMinimumSize(QSize(0, 0));
        verticalLayout_3 = new QVBoxLayout(groupBox_Init);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName(QStringLiteral("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(2, 2, 2, 2);
        pushButton_Search = new QPushButton(groupBox_Init);
        pushButton_Search->setObjectName(QStringLiteral("pushButton_Search"));

        verticalLayout_3->addWidget(pushButton_Search);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        pushButton_Open = new QPushButton(groupBox_Init);
        pushButton_Open->setObjectName(QStringLiteral("pushButton_Open"));

        horizontalLayout_2->addWidget(pushButton_Open);

        pushButton_Close = new QPushButton(groupBox_Init);
        pushButton_Close->setObjectName(QStringLiteral("pushButton_Close"));

        horizontalLayout_2->addWidget(pushButton_Close);


        verticalLayout_3->addLayout(horizontalLayout_2);


        verticalLayout_6->addWidget(groupBox_Init);

        groupBox_GrabbingImage = new QGroupBox(scrollAreaWidgetContents);
        groupBox_GrabbingImage->setObjectName(QStringLiteral("groupBox_GrabbingImage"));
        verticalLayout_4 = new QVBoxLayout(groupBox_GrabbingImage);
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setContentsMargins(11, 11, 11, 11);
        verticalLayout_4->setObjectName(QStringLiteral("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(2, 2, 2, 2);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));

        verticalLayout_4->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        pushButton_StartGrabbing = new QPushButton(groupBox_GrabbingImage);
        pushButton_StartGrabbing->setObjectName(QStringLiteral("pushButton_StartGrabbing"));

        horizontalLayout_4->addWidget(pushButton_StartGrabbing);

        pushButton_StopGrabbing = new QPushButton(groupBox_GrabbingImage);
        pushButton_StopGrabbing->setObjectName(QStringLiteral("pushButton_StopGrabbing"));

        horizontalLayout_4->addWidget(pushButton_StopGrabbing);


        verticalLayout_4->addLayout(horizontalLayout_4);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QStringLiteral("horizontalLayout_9"));
        horizontalLayout_9->setContentsMargins(0, 0, 0, 0);

        verticalLayout_4->addLayout(horizontalLayout_9);


        verticalLayout_6->addWidget(groupBox_GrabbingImage);

        groupBox_SaveImg = new QGroupBox(scrollAreaWidgetContents);
        groupBox_SaveImg->setObjectName(QStringLiteral("groupBox_SaveImg"));
        horizontalLayout_7 = new QHBoxLayout(groupBox_SaveImg);
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_7->setObjectName(QStringLiteral("horizontalLayout_7"));
        horizontalLayout_7->setContentsMargins(2, 2, 2, 2);
        comboBox_ImgType = new QComboBox(groupBox_SaveImg);
        comboBox_ImgType->setObjectName(QStringLiteral("comboBox_ImgType"));

        horizontalLayout_7->addWidget(comboBox_ImgType);

        pushButton_SaveImg = new QPushButton(groupBox_SaveImg);
        pushButton_SaveImg->setObjectName(QStringLiteral("pushButton_SaveImg"));

        horizontalLayout_7->addWidget(pushButton_SaveImg);

        horizontalLayout_7->setStretch(0, 9);

        verticalLayout_6->addWidget(groupBox_SaveImg);

        groupBox_Parameter = new QGroupBox(scrollAreaWidgetContents);
        groupBox_Parameter->setObjectName(QStringLiteral("groupBox_Parameter"));
        verticalLayout_5 = new QVBoxLayout(groupBox_Parameter);
        verticalLayout_5->setSpacing(6);
        verticalLayout_5->setContentsMargins(11, 11, 11, 11);
        verticalLayout_5->setObjectName(QStringLiteral("verticalLayout_5"));
        verticalLayout_5->setContentsMargins(2, 2, 2, 2);
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setSpacing(6);
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        gridLayout_2->setContentsMargins(8, 8, 8, 8);
        label_Gain = new QLabel(groupBox_Parameter);
        label_Gain->setObjectName(QStringLiteral("label_Gain"));
        label_Gain->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_Gain, 1, 0, 1, 1);

        label_Exposure = new QLabel(groupBox_Parameter);
        label_Exposure->setObjectName(QStringLiteral("label_Exposure"));
        label_Exposure->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_Exposure, 0, 0, 1, 1);

        lineEdit_Exposure = new QLineEdit(groupBox_Parameter);
        lineEdit_Exposure->setObjectName(QStringLiteral("lineEdit_Exposure"));

        gridLayout_2->addWidget(lineEdit_Exposure, 0, 1, 1, 1);

        lineEdit_Gain = new QLineEdit(groupBox_Parameter);
        lineEdit_Gain->setObjectName(QStringLiteral("lineEdit_Gain"));

        gridLayout_2->addWidget(lineEdit_Gain, 1, 1, 1, 1);

        label_FrameRate = new QLabel(groupBox_Parameter);
        label_FrameRate->setObjectName(QStringLiteral("label_FrameRate"));
        label_FrameRate->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label_FrameRate, 2, 0, 1, 1);

        lineEdit_FrameRate = new QLineEdit(groupBox_Parameter);
        lineEdit_FrameRate->setObjectName(QStringLiteral("lineEdit_FrameRate"));
        lineEdit_FrameRate->setEnabled(true);

        gridLayout_2->addWidget(lineEdit_FrameRate, 2, 1, 1, 1);


        verticalLayout_5->addLayout(gridLayout_2);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QStringLiteral("horizontalLayout_6"));
        pushButton_GetParameters = new QPushButton(groupBox_Parameter);
        pushButton_GetParameters->setObjectName(QStringLiteral("pushButton_GetParameters"));

        horizontalLayout_6->addWidget(pushButton_GetParameters);

        pushButton_SetParameters = new QPushButton(groupBox_Parameter);
        pushButton_SetParameters->setObjectName(QStringLiteral("pushButton_SetParameters"));

        horizontalLayout_6->addWidget(pushButton_SetParameters);


        verticalLayout_5->addLayout(horizontalLayout_6);


        verticalLayout_6->addWidget(groupBox_Parameter);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_6->addItem(verticalSpacer);

        scrollArea->setWidget(scrollAreaWidgetContents);

        horizontalLayout->addWidget(scrollArea);

        horizontalLayout->setStretch(0, 8);
        BaseDemoClass->setCentralWidget(centralWidget);

        retranslateUi(BaseDemoClass);

        comboBox_ImgType->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(BaseDemoClass);
    } // setupUi

    void retranslateUi(QMainWindow *BaseDemoClass)
    {
        BaseDemoClass->setWindowTitle(QApplication::translate("BaseDemoClass", "BaseDemo", Q_NULLPTR));
        pushButton_IPConfig->setText(QApplication::translate("BaseDemoClass", "IP\350\256\276\347\275\256", Q_NULLPTR));
        label_DisplayImg->setText(QString());
        groupBox_Init->setTitle(QApplication::translate("BaseDemoClass", "\345\210\235\345\247\213\345\214\226", Q_NULLPTR));
        pushButton_Search->setText(QApplication::translate("BaseDemoClass", "\346\220\234\347\264\242\350\256\276\345\244\207", Q_NULLPTR));
        pushButton_Open->setText(QApplication::translate("BaseDemoClass", "\346\211\223\345\274\200\350\256\276\345\244\207", Q_NULLPTR));
        pushButton_Close->setText(QApplication::translate("BaseDemoClass", "\345\205\263\351\227\255\350\256\276\345\244\207", Q_NULLPTR));
        groupBox_GrabbingImage->setTitle(QApplication::translate("BaseDemoClass", "\345\233\276\345\203\217\351\207\207\351\233\206", Q_NULLPTR));
        pushButton_StartGrabbing->setText(QApplication::translate("BaseDemoClass", "\345\274\200\345\247\213\351\207\207\351\233\206", Q_NULLPTR));
        pushButton_StopGrabbing->setText(QApplication::translate("BaseDemoClass", "\345\201\234\346\255\242\351\207\207\351\233\206", Q_NULLPTR));
        groupBox_SaveImg->setTitle(QApplication::translate("BaseDemoClass", "\344\277\235\345\255\230\345\233\276\347\211\207", Q_NULLPTR));
        comboBox_ImgType->clear();
        comboBox_ImgType->insertItems(0, QStringList()
         << QApplication::translate("BaseDemoClass", "JPG", Q_NULLPTR)
         << QApplication::translate("BaseDemoClass", "PNG", Q_NULLPTR)
         << QApplication::translate("BaseDemoClass", "BMP", Q_NULLPTR)
        );
        pushButton_SaveImg->setText(QApplication::translate("BaseDemoClass", "\344\277\235\345\255\230", Q_NULLPTR));
        groupBox_Parameter->setTitle(QApplication::translate("BaseDemoClass", "\345\217\202\346\225\260", Q_NULLPTR));
        label_Gain->setText(QApplication::translate("BaseDemoClass", "\344\274\275\347\216\233", Q_NULLPTR));
        label_Exposure->setText(QApplication::translate("BaseDemoClass", "\346\233\235\345\205\211", Q_NULLPTR));
        label_FrameRate->setText(QApplication::translate("BaseDemoClass", "\345\242\236\347\233\212", Q_NULLPTR));
        pushButton_GetParameters->setText(QApplication::translate("BaseDemoClass", "\350\216\267\345\217\226\345\217\202\346\225\260", Q_NULLPTR));
        pushButton_SetParameters->setText(QApplication::translate("BaseDemoClass", "\350\256\276\347\275\256\345\217\202\346\225\260", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class BaseDemoClass: public Ui_BaseDemoClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BASEDEMO_H
