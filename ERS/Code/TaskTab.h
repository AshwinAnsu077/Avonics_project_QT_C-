/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CTaskTab                                                         */
/*                                                                                */
/* Description : This class is used to display the downloading status of the task */
/*               The following details displayed in the TaskTab                   */
/*               a) Source                                                        */
/*               b) Destination                                                   */
/*               c) Type                                                          */
/*               d) Total size                                                    */
/*               e) Progressbar                                                   */
/*               f) Status                                                        */
/*               g) Stop                                                          */
/*                                                                                */
/* Created On:   06-07-2023                                                       */
/**********************************************************************************/
/*            Modification History                                                */
/**********************************************************************************/
/* SL NO  | Rev No    | Modified Date| Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/

#pragma once
#ifndef TASKTAB_H
#define TASKTAB_H

#include <QWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QTableWidgetItem>
#include <Global_Types.h>

namespace Ui {
class CTaskTab;
}

class CTaskTab : public QWidget
{
    Q_OBJECT

private:
    explicit CTaskTab(QWidget *parent = nullptr);
public:
    static CTaskTab *Instance();
    static CTaskTab *pTaskTab;

    ~CTaskTab();

    int nMaxRows;
    int nRow;
    int nFontSize;
    int nIndex;
    int NoOfTask;

    float fColWidth;

    QFont m_Font;

    ST_TaskCtrl *m_stTaskCtrl;

    QList<ST_TaskCtrl*>pListTaskCtrl;

    void InitListCtrl();
    void InsertTaskInList();
    void EnableClearTaskBtn(bool bShow);
    int  GetMaxTask();
    void ResetTaskList();
    void SetDefaults();

    bool IsCartridgeTaskInPrg(QString pSource);

    void DeleteTask(ST_TaskCtrl*pdelTaskTableCtrl);
signals:
    void SigStatus(QString msg);

public slots:
    void SetListColSize();
    void ClearTask();
    //void AddCartridgeTask(QString pSource,QString pDestination, QString pType, QString pTotalSize,QString pStatus);
    //void AddArchiveTask(QString pSource,QString pDestination, QString pType,QString pTotalSize,QString pStatus);
    void AddCh10Task(QString pSource,QString pDestination, QString pType,QString pTotalSize,QString pStatus);

public:
    Ui::CTaskTab *ui;
};

#endif // TASKTAB_H
