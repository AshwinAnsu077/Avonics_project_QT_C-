/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CDecode                                                          */
/*                                                                                */
/* Description : This class is used decode and call the extraction based on the   */
/*               GUI selection and calls the particular DLL based on the selection*/
/**********************************************************************************/

#pragma once
#ifndef CDEMOCLASS_H
#define CDEMOCLASS_H

#include <QObject>
#include <QWidget>
#include <QTimer>
#include <QProgressBar>
#include <Global_Types.h>
#include <IRIG.h>
#include "ChannelExtraction.h"


class CDecode :public  QWidget
{
    Q_OBJECT
public:

    CDecode(ST_TaskCtrl *&pstTaskCtrls,
            ST_SuStanagFileInfo *pstsuStanagFileInfo,
            ST_SuExtractChannelParameters *pstsuExtractChparam ,
            QString pDestinationPath,
            vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo);

    ~CDecode();

    ST_TaskCtrl *pTaskTableCtrlsRef;
    QTimer *m_Timer;
    uint64_t m_iProgressBar;
    QString m_strStatus;

    int m_delay;
    int nLength;
    //int nRow=0;

    ST_SuExtractChannelParameters *m_pstsuExtractChparam;
    ST_SuStanagFileInfo *m_pstSuStanagFileInfo;

    CChannelExtraction m_ChannelExtraction;

    void SetDefaults();
public slots:


    void OnCH10ChannelExtraction(QString pcDirPath,vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo);

    int  On_UpdateChannelExtractionTaskTimer();

    int  TaskAbortChannelExtraction();

    void  DeleteTaskChannelExtraction();

signals:
    void SigStatus(QString msg);
};

#endif // CDECODE_H
