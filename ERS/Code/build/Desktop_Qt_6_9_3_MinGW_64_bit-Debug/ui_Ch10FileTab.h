/********************************************************************************
** Form generated from reading UI file 'Ch10FileTab.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CH10FILETAB_H
#define UI_CH10FILETAB_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CCh10FileTab
{
public:
    QHBoxLayout *horizontalLayout;
    QSplitter *splitter_2;
    QTreeWidget *treeWidget;
    QSplitter *splitter;
    QTableWidget *tableWidget;
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QLabel *lCode;
    QLabel *lvCode;
    QLabel *lPilot;
    QLabel *lFlight;
    QLabel *lvFlight;
    QLabel *lDate;
    QLabel *lStartTime;
    QLabel *lAircraft;
    QLabel *lvAircraft;
    QLabel *lvPilot;
    QLabel *lvDate;
    QLabel *lEndTime;
    QLabel *lvEndTime;
    QLabel *lvStartTime;
    QWidget *layoutWidget1;
    QFormLayout *formLayout_2;
    QPushButton *pbLoadCH10File;
    QPushButton *pbExtractChannel;
    QPushButton *pbRemoveCh10file;
    QPushButton *pbExtractCh10file;

    void setupUi(QWidget *CCh10FileTab)
    {
        if (CCh10FileTab->objectName().isEmpty())
            CCh10FileTab->setObjectName("CCh10FileTab");
        CCh10FileTab->resize(651, 271);
        QFont font;
        font.setFamilies({QString::fromUtf8("Arial")});
        CCh10FileTab->setFont(font);
        horizontalLayout = new QHBoxLayout(CCh10FileTab);
        horizontalLayout->setObjectName("horizontalLayout");
        splitter_2 = new QSplitter(CCh10FileTab);
        splitter_2->setObjectName("splitter_2");
        splitter_2->setOrientation(Qt::Horizontal);
        treeWidget = new QTreeWidget(splitter_2);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setText(0, QString::fromUtf8("1"));
        treeWidget->setHeaderItem(__qtreewidgetitem);
        treeWidget->setObjectName("treeWidget");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(treeWidget->sizePolicy().hasHeightForWidth());
        treeWidget->setSizePolicy(sizePolicy);
        splitter_2->addWidget(treeWidget);
        splitter = new QSplitter(splitter_2);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Vertical);
        tableWidget = new QTableWidget(splitter);
        tableWidget->setObjectName("tableWidget");
        sizePolicy.setHeightForWidth(tableWidget->sizePolicy().hasHeightForWidth());
        tableWidget->setSizePolicy(sizePolicy);
        tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableWidget->setTabKeyNavigation(false);
        tableWidget->setProperty("showDropIndicator", QVariant(false));
        tableWidget->setDragDropOverwriteMode(false);
        tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        splitter->addWidget(tableWidget);
        tableWidget->verticalHeader()->setVisible(false);
        tableWidget->verticalHeader()->setHighlightSections(false);
        layoutWidget = new QWidget(splitter);
        layoutWidget->setObjectName("layoutWidget");
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        lCode = new QLabel(layoutWidget);
        lCode->setObjectName("lCode");

        gridLayout->addWidget(lCode, 0, 3, 1, 1);

        lvCode = new QLabel(layoutWidget);
        lvCode->setObjectName("lvCode");

        gridLayout->addWidget(lvCode, 0, 4, 1, 1);

        lPilot = new QLabel(layoutWidget);
        lPilot->setObjectName("lPilot");

        gridLayout->addWidget(lPilot, 0, 5, 1, 1);

        lFlight = new QLabel(layoutWidget);
        lFlight->setObjectName("lFlight");

        gridLayout->addWidget(lFlight, 0, 8, 1, 1);

        lvFlight = new QLabel(layoutWidget);
        lvFlight->setObjectName("lvFlight");

        gridLayout->addWidget(lvFlight, 0, 9, 1, 1);

        lDate = new QLabel(layoutWidget);
        lDate->setObjectName("lDate");

        gridLayout->addWidget(lDate, 1, 0, 1, 1);

        lStartTime = new QLabel(layoutWidget);
        lStartTime->setObjectName("lStartTime");

        gridLayout->addWidget(lStartTime, 2, 0, 1, 2);

        lAircraft = new QLabel(layoutWidget);
        lAircraft->setObjectName("lAircraft");

        gridLayout->addWidget(lAircraft, 0, 0, 1, 1);

        lvAircraft = new QLabel(layoutWidget);
        lvAircraft->setObjectName("lvAircraft");

        gridLayout->addWidget(lvAircraft, 0, 1, 1, 2);

        lvPilot = new QLabel(layoutWidget);
        lvPilot->setObjectName("lvPilot");

        gridLayout->addWidget(lvPilot, 0, 6, 1, 2);

        lvDate = new QLabel(layoutWidget);
        lvDate->setObjectName("lvDate");

        gridLayout->addWidget(lvDate, 1, 1, 1, 4);

        lEndTime = new QLabel(layoutWidget);
        lEndTime->setObjectName("lEndTime");

        gridLayout->addWidget(lEndTime, 2, 5, 1, 1);

        lvEndTime = new QLabel(layoutWidget);
        lvEndTime->setObjectName("lvEndTime");

        gridLayout->addWidget(lvEndTime, 2, 6, 1, 4);

        lvStartTime = new QLabel(layoutWidget);
        lvStartTime->setObjectName("lvStartTime");

        gridLayout->addWidget(lvStartTime, 2, 2, 1, 3);

        splitter->addWidget(layoutWidget);
        splitter_2->addWidget(splitter);
        layoutWidget1 = new QWidget(splitter_2);
        layoutWidget1->setObjectName("layoutWidget1");
        formLayout_2 = new QFormLayout(layoutWidget1);
        formLayout_2->setObjectName("formLayout_2");
        formLayout_2->setLabelAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        formLayout_2->setFormAlignment(Qt::AlignHCenter|Qt::AlignTop);
        formLayout_2->setHorizontalSpacing(6);
        formLayout_2->setVerticalSpacing(0);
        formLayout_2->setContentsMargins(0, 0, 0, 0);
        pbLoadCH10File = new QPushButton(layoutWidget1);
        pbLoadCH10File->setObjectName("pbLoadCH10File");
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/prefix1/Icon/openfile.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pbLoadCH10File->setIcon(icon);
        pbLoadCH10File->setIconSize(QSize(49, 49));
        pbLoadCH10File->setFlat(true);

        formLayout_2->setWidget(0, QFormLayout::ItemRole::LabelRole, pbLoadCH10File);

        pbExtractChannel = new QPushButton(layoutWidget1);
        pbExtractChannel->setObjectName("pbExtractChannel");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/prefix1/Icon/file.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pbExtractChannel->setIcon(icon1);
        pbExtractChannel->setIconSize(QSize(49, 49));
        pbExtractChannel->setFlat(true);

        formLayout_2->setWidget(2, QFormLayout::ItemRole::LabelRole, pbExtractChannel);

        pbRemoveCh10file = new QPushButton(layoutWidget1);
        pbRemoveCh10file->setObjectName("pbRemoveCh10file");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(pbRemoveCh10file->sizePolicy().hasHeightForWidth());
        pbRemoveCh10file->setSizePolicy(sizePolicy1);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/prefix1/Icon/delete.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pbRemoveCh10file->setIcon(icon2);
        pbRemoveCh10file->setIconSize(QSize(49, 49));
        pbRemoveCh10file->setFlat(true);

        formLayout_2->setWidget(3, QFormLayout::ItemRole::LabelRole, pbRemoveCh10file);

        pbExtractCh10file = new QPushButton(layoutWidget1);
        pbExtractCh10file->setObjectName("pbExtractCh10file");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/prefix1/Icon/session2.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pbExtractCh10file->setIcon(icon3);
        pbExtractCh10file->setIconSize(QSize(49, 49));
        pbExtractCh10file->setFlat(true);

        formLayout_2->setWidget(1, QFormLayout::ItemRole::LabelRole, pbExtractCh10file);

        splitter_2->addWidget(layoutWidget1);

        horizontalLayout->addWidget(splitter_2);


        retranslateUi(CCh10FileTab);

        QMetaObject::connectSlotsByName(CCh10FileTab);
    } // setupUi

    void retranslateUi(QWidget *CCh10FileTab)
    {
        CCh10FileTab->setWindowTitle(QCoreApplication::translate("CCh10FileTab", "Form", nullptr));
        lCode->setText(QCoreApplication::translate("CCh10FileTab", "Code:", nullptr));
        lvCode->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        lPilot->setText(QCoreApplication::translate("CCh10FileTab", "Pilot:", nullptr));
        lFlight->setText(QCoreApplication::translate("CCh10FileTab", "Flight:", nullptr));
        lvFlight->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        lDate->setText(QCoreApplication::translate("CCh10FileTab", "Date:", nullptr));
        lStartTime->setText(QCoreApplication::translate("CCh10FileTab", "Start TIme:", nullptr));
        lAircraft->setText(QCoreApplication::translate("CCh10FileTab", "Aircraft:", nullptr));
        lvAircraft->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        lvPilot->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        lvDate->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        lEndTime->setText(QCoreApplication::translate("CCh10FileTab", "End Time:", nullptr));
        lvEndTime->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        lvStartTime->setText(QCoreApplication::translate("CCh10FileTab", "---", nullptr));
        pbLoadCH10File->setText(QCoreApplication::translate("CCh10FileTab", "Load CH10", nullptr));
        pbExtractChannel->setText(QCoreApplication::translate("CCh10FileTab", "Extract Channel", nullptr));
        pbRemoveCh10file->setText(QCoreApplication::translate("CCh10FileTab", "Remove CH10", nullptr));
        pbExtractCh10file->setText(QCoreApplication::translate("CCh10FileTab", "Extract CH10", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CCh10FileTab: public Ui_CCh10FileTab {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CH10FILETAB_H
