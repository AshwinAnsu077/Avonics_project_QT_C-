/********************************************************************************
** Form generated from reading UI file 'TaskTab.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TASKTAB_H
#define UI_TASKTAB_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CTaskTab
{
public:
    QGridLayout *gridLayout;
    QPushButton *pbClear;
    QTableWidget *taskTable;

    void setupUi(QWidget *CTaskTab)
    {
        if (CTaskTab->objectName().isEmpty())
            CTaskTab->setObjectName("CTaskTab");
        CTaskTab->resize(400, 174);
        QFont font;
        font.setFamilies({QString::fromUtf8("Arial")});
        CTaskTab->setFont(font);
        gridLayout = new QGridLayout(CTaskTab);
        gridLayout->setObjectName("gridLayout");
        pbClear = new QPushButton(CTaskTab);
        pbClear->setObjectName("pbClear");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pbClear->sizePolicy().hasHeightForWidth());
        pbClear->setSizePolicy(sizePolicy);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/prefix1/Icon/clear_1.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pbClear->setIcon(icon);
        pbClear->setFlat(true);

        gridLayout->addWidget(pbClear, 0, 0, 1, 1);

        taskTable = new QTableWidget(CTaskTab);
        taskTable->setObjectName("taskTable");
        taskTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        taskTable->setSelectionMode(QAbstractItemView::NoSelection);
        taskTable->setSelectionBehavior(QAbstractItemView::SelectRows);

        gridLayout->addWidget(taskTable, 1, 0, 1, 1);


        retranslateUi(CTaskTab);

        QMetaObject::connectSlotsByName(CTaskTab);
    } // setupUi

    void retranslateUi(QWidget *CTaskTab)
    {
        CTaskTab->setWindowTitle(QCoreApplication::translate("CTaskTab", "Form", nullptr));
#if QT_CONFIG(tooltip)
        pbClear->setToolTip(QCoreApplication::translate("CTaskTab", "Clear Task", nullptr));
#endif // QT_CONFIG(tooltip)
        pbClear->setText(QCoreApplication::translate("CTaskTab", "Clear", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CTaskTab: public Ui_CTaskTab {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TASKTAB_H
