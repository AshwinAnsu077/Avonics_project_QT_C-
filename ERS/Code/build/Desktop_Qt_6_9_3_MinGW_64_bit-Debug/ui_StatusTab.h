/********************************************************************************
** Form generated from reading UI file 'StatusTab.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATUSTAB_H
#define UI_STATUSTAB_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CStatusTab
{
public:
    QHBoxLayout *horizontalLayout_2;
    QFormLayout *formLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *clear_btn;
    QPushButton *Save_btn;
    QTextBrowser *StatusMsgText;

    void setupUi(QWidget *CStatusTab)
    {
        if (CStatusTab->objectName().isEmpty())
            CStatusTab->setObjectName("CStatusTab");
        CStatusTab->resize(443, 238);
        QFont font;
        font.setFamilies({QString::fromUtf8("Arial")});
        CStatusTab->setFont(font);
        horizontalLayout_2 = new QHBoxLayout(CStatusTab);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        clear_btn = new QPushButton(CStatusTab);
        clear_btn->setObjectName("clear_btn");
        QIcon icon;
        icon.addFile(QString::fromUtf8("Icon/clear.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        clear_btn->setIcon(icon);
        clear_btn->setIconSize(QSize(24, 24));
        clear_btn->setFlat(true);

        horizontalLayout->addWidget(clear_btn);

        Save_btn = new QPushButton(CStatusTab);
        Save_btn->setObjectName("Save_btn");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/prefix1/Icon/save5.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        Save_btn->setIcon(icon1);
        Save_btn->setIconSize(QSize(24, 24));
        Save_btn->setFlat(true);

        horizontalLayout->addWidget(Save_btn);


        formLayout->setLayout(0, QFormLayout::ItemRole::LabelRole, horizontalLayout);

        StatusMsgText = new QTextBrowser(CStatusTab);
        StatusMsgText->setObjectName("StatusMsgText");
        StatusMsgText->setFrameShape(QFrame::Panel);
        StatusMsgText->setFrameShadow(QFrame::Sunken);
        StatusMsgText->setLineWrapColumnOrWidth(0);

        formLayout->setWidget(1, QFormLayout::ItemRole::SpanningRole, StatusMsgText);


        horizontalLayout_2->addLayout(formLayout);


        retranslateUi(CStatusTab);

        QMetaObject::connectSlotsByName(CStatusTab);
    } // setupUi

    void retranslateUi(QWidget *CStatusTab)
    {
        CStatusTab->setWindowTitle(QCoreApplication::translate("CStatusTab", "Form", nullptr));
        clear_btn->setText(QCoreApplication::translate("CStatusTab", "Clear", nullptr));
        Save_btn->setText(QCoreApplication::translate("CStatusTab", "Save", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CStatusTab: public Ui_CStatusTab {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATUSTAB_H
