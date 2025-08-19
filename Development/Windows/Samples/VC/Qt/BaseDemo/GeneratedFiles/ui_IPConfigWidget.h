/********************************************************************************
** Form generated from reading UI file 'IPConfigWidget.ui'
**
** Created by: Qt User Interface Compiler version 5.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IPCONFIGWIDGET_H
#define UI_IPCONFIGWIDGET_H

#include <IPInput.h>
#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_IPConfigWidget
{
public:
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    IPInput *lineEdit_ip;
    QLabel *label_2;
    IPInput *lineEdit_mask;
    QLabel *label;
    QLabel *label_3;
    IPInput *lineEdit_gateway;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_ok;
    QPushButton *pushButton_cancel;

    void setupUi(QDialog *IPConfigWidget)
    {
        if (IPConfigWidget->objectName().isEmpty())
            IPConfigWidget->setObjectName(QStringLiteral("IPConfigWidget"));
        IPConfigWidget->resize(319, 155);
        verticalLayout = new QVBoxLayout(IPConfigWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        gridLayout = new QGridLayout();
        gridLayout->setSpacing(6);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        lineEdit_ip = new IPInput(IPConfigWidget);
        lineEdit_ip->setObjectName(QStringLiteral("lineEdit_ip"));
        lineEdit_ip->setMinimumSize(QSize(0, 28));

        gridLayout->addWidget(lineEdit_ip, 0, 1, 1, 1);

        label_2 = new QLabel(IPConfigWidget);
        label_2->setObjectName(QStringLiteral("label_2"));

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        lineEdit_mask = new IPInput(IPConfigWidget);
        lineEdit_mask->setObjectName(QStringLiteral("lineEdit_mask"));
        lineEdit_mask->setMinimumSize(QSize(0, 28));

        gridLayout->addWidget(lineEdit_mask, 1, 1, 1, 1);

        label = new QLabel(IPConfigWidget);
        label->setObjectName(QStringLiteral("label"));

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_3 = new QLabel(IPConfigWidget);
        label_3->setObjectName(QStringLiteral("label_3"));

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        lineEdit_gateway = new IPInput(IPConfigWidget);
        lineEdit_gateway->setObjectName(QStringLiteral("lineEdit_gateway"));
        lineEdit_gateway->setMinimumSize(QSize(0, 28));

        gridLayout->addWidget(lineEdit_gateway, 2, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton_ok = new QPushButton(IPConfigWidget);
        pushButton_ok->setObjectName(QStringLiteral("pushButton_ok"));

        horizontalLayout->addWidget(pushButton_ok);

        pushButton_cancel = new QPushButton(IPConfigWidget);
        pushButton_cancel->setObjectName(QStringLiteral("pushButton_cancel"));

        horizontalLayout->addWidget(pushButton_cancel);


        verticalLayout->addLayout(horizontalLayout);

        verticalLayout->setStretch(0, 9);
        verticalLayout->setStretch(1, 1);

        retranslateUi(IPConfigWidget);

        QMetaObject::connectSlotsByName(IPConfigWidget);
    } // setupUi

    void retranslateUi(QDialog *IPConfigWidget)
    {
        IPConfigWidget->setWindowTitle(QApplication::translate("IPConfigWidget", "IP Config", Q_NULLPTR));
        label_2->setText(QApplication::translate("IPConfigWidget", "Mask", Q_NULLPTR));
        label->setText(QApplication::translate("IPConfigWidget", "IP", Q_NULLPTR));
        label_3->setText(QApplication::translate("IPConfigWidget", "Gateway", Q_NULLPTR));
        pushButton_ok->setText(QApplication::translate("IPConfigWidget", "OK", Q_NULLPTR));
        pushButton_cancel->setText(QApplication::translate("IPConfigWidget", "Cancel", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class IPConfigWidget: public Ui_IPConfigWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IPCONFIGWIDGET_H
