/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CStatusTab                                                       */
/*                                                                                */
/* Description : This class is used to log the Gui event occured occured by user  */
/*                                                                                */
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
#ifndef STATUSTAB_H
#define STATUSTAB_H

#include <QWidget>
#include <QDateTime>
#include "QFileDialog"
#include <QScrollBar>
//#include "LogMsg.h"

namespace Ui {
class CStatusTab;
}

class CStatusTab : public QWidget
{
    Q_OBJECT
private:
    explicit CStatusTab(QWidget *parent = nullptr);
public:
   // CLogMsg *m_pLogMsg;
    static CStatusTab *Instance();
    static CStatusTab *pStatusTab;
    ~CStatusTab();
private:
    void InitCtrls();
    void SaveStatus(QString pFileName);

public slots:
    void AddStatus( QString pMsg);
    void ClearStatusClicked();
    void OnSaveStatusClicked();

private:
    Ui::CStatusTab *ui;
    QString m_StatusMsg;
    QDateTime m_DateTime;
    QString m_Time;
    QString m_Msg;
    QString m_FileName;
    QFile m_StatusFile;
    QScrollBar *pVerticalScrollBar;
};

#endif // STATUSTAB_H
