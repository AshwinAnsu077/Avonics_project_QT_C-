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

#include "StatusTab.h"
#include "ui_StatusTab.h"

#include "QTextStream"
#include "QMessageBox"

// initialize the pStatusTab variable
CStatusTab *CStatusTab::pStatusTab=nullptr;

/**********************************************************************************/
/* Method Name : CStatusTab                                                       */
/* Purpose     : This function is used to initialize constructor of CStatusTab    */
/* Parameters  : 1. Parameter - parent (input)                                    */
/*                  Type - QWidget *                                              */
/*                  Passed - pass by Reference                                    */
/* Return Value: NIL                                                              */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CStatusTab::CStatusTab(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CStatusTab)
{
    ui->setupUi(this);

    // clear status msg
    m_StatusMsg = "";

    //m_pLogMsg       = nullptr;
   // m_pLogMsg       = CLogMsg::Instance();

    // initialize controls
    InitCtrls();

    // initialize connect method
    connect(ui->clear_btn,SIGNAL(clicked(bool)), this, SLOT(ClearStatusClicked()));
    connect(ui->Save_btn,SIGNAL(clicked(bool)), this, SLOT(OnSaveStatusClicked()));
}

/**********************************************************************************/
/* Method Name : InitCtrls                                                        */
/* Purpose     : This function is used to initialize the GUI Variables            */
/* Parameters  : NIL                                                              */
/* Return Value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CStatusTab::InitCtrls()
{
    ui->clear_btn->setIcon(QIcon(tr(":/prefix1/Icon/clear.png")));
    ui->clear_btn->setToolTip("Clear");

    ui->Save_btn->setIcon(QIcon(tr(":/prefix1/Icon/save5.png")));
    ui->Save_btn->setToolTip("Save");

    ui->StatusMsgText->setEnabled(true);
}

/**********************************************************************************/
/* Method Name : Instance                                                         */
/* Purpose     : This function is used to return Object of CStatusTab if already  */
/*               object exists else creates new Object                            */
/* Parameters  : NIL                                                              */
/* Return referace: CStatusTab *                                                  */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CStatusTab *CStatusTab::Instance()
{
    // check statustab instance is null
    if(pStatusTab==nullptr)
    {
        // create statustab instance
        pStatusTab = new CStatusTab;
    }
    return pStatusTab;
}

/**********************************************************************************/
/* Method Name : ~CStatusTab                                                      */
/* Purpose     : This function is used to delete the ui objects when object goes  */
/*               out of scope                                                     */
/* Parameters  : NIL                                                              */
/* Return value: NIL                                                              */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CStatusTab::~CStatusTab()
{
    delete ui;
}

/**********************************************************************************/
/* Method Name : AddStatus                                                        */
/* Purpose     : This function is used to append the message with the current time*/
/*               stamp and set to status                                          */
/* Parameters  : 1. Parameter - pMsg (input)                                      */
/*                  Type - QString                                                */
/*                  Passed - pass by Value                                        */
/* Return value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CStatusTab::AddStatus(QString pMsg)
{
    if(pMsg.length()<=0)
        return;

    int nIndex=0;
    QString str;
    QStringList list = pMsg.split("\n\r");
    // get current date time
    m_DateTime = QDateTime::currentDateTime();

    // format date and time
    m_Time = m_DateTime.toString("d-MM-yyyy hh:mm:ss  ");

    // append date & time
    m_StatusMsg += m_Time;
    str += m_Time;

    for(auto msg :list)
    {
        msg.lastIndexOf('\n')!=-1? msg=msg.left(msg.lastIndexOf('\n')): msg;
        msg =msg.trimmed();
        if(msg.length()>0)
        {
            if(nIndex==0)
            {
                // append message
                m_StatusMsg += msg;
                str += msg;
            }
            else
            {
                // append message
                m_StatusMsg +=tr("\t                 ")+ msg;
                str +=tr("\t                 ")+ msg;
            }

            // append new line
            m_StatusMsg += tr("\n");
            str += tr("\n");
        }
        nIndex++;
    }
    // set status message
    ui->StatusMsgText->setText(m_StatusMsg);
    //m_pLogMsg->LogMsgError(str);
    ui->StatusMsgText->verticalScrollBar()->setValue(ui->StatusMsgText->verticalScrollBar()->maximum());
}

/**********************************************************************************/
/* Method Name : ClearStatusClicked                                               */
/* Purpose     : This function is used to clear status message                    */
/* Parameters  : NIL                                                              */
/* Return value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CStatusTab::ClearStatusClicked()
{
    // clear status message
    m_StatusMsg = "";

    ui->StatusMsgText->clear();
}

/**********************************************************************************/
/* Method Name : OnSaveStatusClicked                                              */
/* Purpose     : This function is used to get the file name to save status msg    */
/* Parameters  : NIL                                                              */
/* Return value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CStatusTab::OnSaveStatusClicked()
{
    // get the status file name
    m_FileName = QFileDialog::getSaveFileName(this,"Save"," ","All Files(*.txt)");

    // check for status file name is empty
    if(m_FileName.isEmpty())
    {
        // QMessageBox::information(this,tr("SCTool"),tr("Please Enter Status file name"), QMessageBox::Ok);
        return;
    }

    // save status msg
    SaveStatus(m_FileName);
}

/**********************************************************************************/
/* Method Name : SaveStatus                                                       */
/* Purpose     : This function is used to get the status message and save status  */
/*                msg in a given status file name                                 */
/* Parameters  : 1. Parameter - pFileName (input)                                 */
/*                  Type      -  QString                                          */
/*                  Passed    - pass by Value                                     */
/* Return value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CStatusTab::SaveStatus(QString pFileName)
{
    // get status msg
    m_Msg =ui->StatusMsgText->toPlainText();

    // set the status file name
    m_StatusFile.setFileName(pFileName);

    // open the status file
    if(m_StatusFile.open(QFile::WriteOnly))
    {
        // write data to status file
        m_StatusFile.write((char*)m_Msg.toStdString().c_str(),m_Msg.length());

        // close status file
        m_StatusFile.close();
    }
}
