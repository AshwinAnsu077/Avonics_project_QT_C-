/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CDecode                                                          */
/*                                                                                */
/* Description : This class is used decode and call the extraction based on the   */
/*               GUI selection and calls the particular DLL based on the selection*/
/**********************************************************************************/

#include "Decode.h"
#include "TaskTab.h"
#include "StatusTab.h"
#include <cstdlib>

using namespace std;

/**********************************************************************************/
/* Method Name : SetDefaults                                                      */
/* Purpose     : This function is used to initialize the variable with default    */
/*               values                                                           */
/* Parameters  : NIL                                                              */
/* Return Value: void                                                             */
/**********************************************************************************/
void CDecode::SetDefaults()
{
    m_Timer                           = nullptr;
    m_pstsuExtractChparam             = nullptr;
    m_pstSuStanagFileInfo             = nullptr;
    pTaskTableCtrlsRef                = nullptr;
    m_delay                           = 45;
    m_iProgressBar                    = 0;
    m_strStatus                       = "";
}

/**********************************************************************************/
/* Method Name : ~CDecode                                                         */
/* Purpose     : This function is used to delete the gui object when object goes  */
/*              out of scope                                                      */
/* Parameters  : NIL                                                              */
/* Return Value: NIL                                                              */
/**********************************************************************************/
CDecode::~CDecode()
{

}

/**********************************************************************************/
/* Method Name : CDecode                                                          */
/* Purpose     : This function is used to download channel data from ch10 file    */
/*               by passing stanag file info, extract channel parameter, dir path */
/*               and treechannel info as input                                    */
/* Parameters  : 1. Parameter - pstTaskCtrls (input)                              */
/*                  Type - ST_TaskCtrl                                            */
/*                  Passed - pass by reference                                    */
/*               2. Parameter - pstsuStanagFileInfo (input)                       */
/*                  Type - ST_SuStanagFileInfo *                                  */
/*                  Passed - pass by reference                                    */
/*               3. Parameter - pstsuExtractChparam (input)                       */
/*                  Type - ST_SuExtractChannelParameters *                        */
/*                  Passed - pass by reference                                    */
/*               4. Parameter - pDestinationPath (input)                          */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               5. Parameter - pvstTreeChannelInfo (input)                       */
/*                  Type - vector<ST_TREE_CHANNEL_INFO>                           */
/*                  Passed - pass by value                                        */
/* Return Value: NIL                                                              */
/**********************************************************************************/
CDecode::CDecode(ST_TaskCtrl *&pstTaskCtrls,
                 ST_SuStanagFileInfo *pstsuStanagFileInfo,
                 ST_SuExtractChannelParameters *pstsuExtractChparam ,
                 QString pDestinationPath,
                 vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo)
{
    SetDefaults();

    pTaskTableCtrlsRef      = pstTaskCtrls;
    m_pstSuStanagFileInfo   = pstsuStanagFileInfo;
    m_pstsuExtractChparam   = pstsuExtractChparam;

    m_Timer = new QTimer(this);

    connect(m_Timer, SIGNAL(timeout()), this, SLOT(On_UpdateChannelExtractionTaskTimer()));
    connect(pTaskTableCtrlsRef->ppbAbort, SIGNAL(clicked(bool)), this, SLOT(TaskAbortChannelExtraction()));
    connect(this,SIGNAL(SigStatus(QString)),CStatusTab::Instance(),SLOT(AddStatus(QString)));

    //fileinfo.setFile(pDestinationPath);

    emit SigStatus(pTaskTableCtrlsRef->pSource->text() +tr("  :  ")+pTaskTableCtrlsRef->pDestination->text()+tr(" Channel Data in Progress"));

    m_Timer->start(m_delay);

    OnCH10ChannelExtraction(pDestinationPath,pvstTreeChannelInfo);

}


/**********************************************************************************/
/* Method Name : OnCH10ChannelExtraction                                          */
/* Purpose     : This function is used to call ch10 channel extraction initilize  */
/*               method                                                           */
/* Parameters  : 1. Parameter - pcDirPath (input)                                 */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               2. Parameter - pvstTreeChannelInfo (input)                       */
/*                  Type - vector<ST_TREE_CHANNEL_INFO>                           */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/**********************************************************************************/
void CDecode::OnCH10ChannelExtraction(QString pcDirPath,vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo)
{
    m_ChannelExtraction.InitializeCh10(m_pstSuStanagFileInfo,m_pstsuExtractChparam,pcDirPath,pvstTreeChannelInfo);
}


/**********************************************************************************/
/* Method Name : On_UpdateChannelExtractionTaskTimer                              */
/* Purpose     : This function is used to update channel downloading              */
/*               progressbar value in Task window table percentage column.        */
/*               if progressbar value is 100 set status window message as         */
/*               extract channel is Completed and Task window table percentage    */
/*               column color to blue                                             */
/* Parameters  : NIL                                                              */
/* Return Value: int                                                              */
/**********************************************************************************/
int CDecode::On_UpdateChannelExtractionTaskTimer()
{
    uint64_t uProgressBar=0;

    uProgressBar = m_pstsuExtractChparam->uiProgressbarval;

    if(m_pstsuExtractChparam->bAbort)
    {
        TaskAbortChannelExtraction();
        DeleteTaskChannelExtraction();
        return 0;
    }
    if((uProgressBar>0) && (uProgressBar<=100))
    {
        if(uProgressBar==100 && m_pstsuExtractChparam->bExtractionCompleted)
        {
            m_Timer->stop();

            emit SigStatus(m_pstsuExtractChparam->carrErrorMsg.c_str());
            pTaskTableCtrlsRef->pStatus->setText("Completed");

            uProgressBar=100;

            pTaskTableCtrlsRef->pProgressBar->setValue(uProgressBar);

            if(m_Timer!=nullptr)
            {
                delete m_Timer;
                m_Timer=nullptr;
            }

            if(m_pstsuExtractChparam!= nullptr)
            {
                delete m_pstsuExtractChparam;
                m_pstsuExtractChparam= nullptr;
            }

            pTaskTableCtrlsRef->ppbAbort->setDisabled(true);

            QString sRecBkgr="QProgressBar::chunk{background-color: rgb(0, 85, 255)};";

            pTaskTableCtrlsRef->pProgressBar->setStyleSheet(sRecBkgr);
            emit SigStatus(pTaskTableCtrlsRef->pSource->text() +tr("  :  ")+pTaskTableCtrlsRef->pDestination->text()+tr(" Channel Data is Completed"));
        }

        pTaskTableCtrlsRef->pProgressBar->setValue(uProgressBar);
    }
    return 0;
}

/**********************************************************************************/
/* Method Name : TaskAbortChannelExtraction                                       */
/* Purpose     : This function is used to stop channel extraction, by setting     */
/*               abort flag  to true                                              */
/*               set the progressbar background to read                           */
/* Parameters  : NIL                                                              */
/* Return Value: int                                                              */
/**********************************************************************************/
int CDecode::TaskAbortChannelExtraction()
{
    pTaskTableCtrlsRef->pStatus->setText("Aborting");

    m_pstsuExtractChparam->bAbort = true;

    pTaskTableCtrlsRef->ppbAbort->setDisabled(true);

    pTaskTableCtrlsRef->pProgressBar->setStyleSheet("QProgressBar {"
                                                    "font-size: 14px;}"
                                                    "QProgressBar::chunk {"
                                                    "background-color: rgb(255, 0, 0); }");

    return 0;
}

/**********************************************************************************/
/* Method Name : DeleteTaskChannelExtraction                                      */
/* Purpose     : This function is used to delete the task for channel             */
/*               extraction when abort signal is called                           */
/* Parameters  : NIL                                                              */
/* Return Value: void                                                             */
/**********************************************************************************/
void CDecode::DeleteTaskChannelExtraction()
{
    if(m_pstsuExtractChparam->bExtractionCompleted && m_pstsuExtractChparam->bWriteExtractionCompleted)
    {
        emit SigStatus(m_pstsuExtractChparam->carrErrorMsg.c_str());
        pTaskTableCtrlsRef->pStatus->setText("Aborted");

        emit SigStatus(pTaskTableCtrlsRef->pSource->text() + tr("  :  ") + pTaskTableCtrlsRef->pDestination->text() + tr(" Channel data is Aborted"));

        if(m_Timer->isActive())
        {
            m_Timer->stop();

            if(m_Timer!=nullptr)
            {
                delete m_Timer;
                m_Timer= nullptr;
            }
        }

        if(m_pstsuExtractChparam!= nullptr)
        {
            delete m_pstsuExtractChparam;
            m_pstsuExtractChparam= nullptr;
        }
    }
}


