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

#include "TaskTab.h"
#include "ui_TaskTab.h"

#include "qprogressbar.h"
#include "QPushButton"
#include "Decode.h"
#include "StatusTab.h"
#include "Ch10FileTab.h"


// initialize the pTaskTab variable
CTaskTab *CTaskTab::pTaskTab=nullptr;

/**********************************************************************************/
/* Method Name : CTaskTab                                                         */
/* Purpose     : This function is used to initialize constructor of CTaskTab      */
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
CTaskTab::CTaskTab(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CTaskTab)
{
    ui->setupUi(this);

    // set default values
    SetDefaults();

    // Initialize the Task List
    InitListCtrl();

    // Initialize the List Column Size
    SetListColSize();

    // Enable clear button
    EnableClearTaskBtn(pListTaskCtrl.count()>0 ? TRUE: FALSE);

    // initilize the connect methods
    connect(this,SIGNAL(SigStatus(QString)),CStatusTab::Instance(),SLOT(AddStatus(QString)));
    connect(ui->pbClear,SIGNAL(clicked(bool)), this,SLOT(ClearTask()));
}

/**********************************************************************************/
/* Method Name : Instance                                                         */
/* Purpose     : This function is used to return Object of CTaskTab if already    */
/*               object exists else create new CTaskTab Object                    */
/* Parameters  : NIL                                                              */
/* Return referace: CTaskTab *                                                    */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CTaskTab *CTaskTab::Instance()
{
    // check if TaskTab is null
    if(pTaskTab==nullptr)
    {
        // Create the TaskTab
        pTaskTab= new CTaskTab;
    }
    return pTaskTab;
}

/**********************************************************************************/
/* Method Name : SetDefaults                                                      */
/* Purpose     : This function is used to initialize default variables            */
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
void CTaskTab::SetDefaults()
{
    nMaxRows  =0;
    nRow      =0;
    nFontSize =0;
    fColWidth =0;

    m_stTaskCtrl = nullptr;
}

/**********************************************************************************/
/* Method Name : EnableClearTaskBtn                                               */
/* Purpose     : This function is used to enable/disable clear button             */
/* Parameters  : 1. Parameter - bShow (input)                                     */
/*                  Type - bool                                                   */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CTaskTab::EnableClearTaskBtn(bool bShow)
{
    // Enable the clear Button
    ui->pbClear->setEnabled(bShow);
}

/**********************************************************************************/
/* Method Name : InitListCtrl                                                     */
/* Purpose     : This function is used to initialize the Task List                */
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
void CTaskTab::InitListCtrl()
{
    QStringList lHeader;

    //set the List Header
    lHeader.insert(CONST_TASK_SOURCE,      tr("Source"));
    lHeader.insert(CONST_TASK_DESTINATION, tr("Destination"));
    lHeader.insert(CONST_TASK_TYPE,        tr("Type"));
    lHeader.insert(CONST_TASK_TOTALSIZE,   tr("Total size"));
    lHeader.insert(CONST_TASK_PERSENTAGE,  tr("Progress"));
    lHeader.insert(CONST_TASK_STATUS,      tr("Status"));
    lHeader.insert(CONST_TASK_ABORT,       tr(""));

    // set max row to zero
    ui->taskTable->setRowCount(0);

    // set max column in task list
    ui->taskTable->setColumnCount(CONST_TASK_ABORT+1);

    // set the Task List header
    ui->taskTable->setHorizontalHeaderLabels(lHeader);

    // get the taskList font
    m_Font    = ui->taskTable->font();

    // get the Font size
    nFontSize = m_Font.pointSize();

    // set the Font size
    m_Font.setPointSize(nFontSize+3);

    // set updated Font
    ui->taskTable->setFont(m_Font);
}

/**********************************************************************************/
/* Method Name : GetMaxTask                                                       */
/* Purpose     : This function is used to get the Max Task in TaskList            */
/* Parameters  : NIL                                                              */
/* Return Value: int                                                              */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
int CTaskTab::GetMaxTask()
{
    // get the max task list
    return  ui->taskTable->rowCount();
}

/**********************************************************************************/
/* Method Name : ResetTaskList                                                    */
/* Purpose     : This function is used to reset TaskList (clear all task)         */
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
void CTaskTab::ResetTaskList()
{
    // reset the task list
    for( nRow =GetMaxTask(); nRow>0 ; nRow++)
    {
        ui->taskTable->removeRow(nRow);
    }
}

/**********************************************************************************/
/* Method Name : InsertTaskInList                                                 */
/* Purpose     : This function is used to add new task in the Tasklist            */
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
void CTaskTab::InsertTaskInList()
{
    // add new row in task list
    ui->taskTable->insertRow(nMaxRows);
}

/**********************************************************************************/
/* Method Name : SetListColSize                                                   */
/* Purpose     : This function is used to set column size of attribute in the     */
/*               Tasklist                                                         */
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
void CTaskTab::SetListColSize()
{
    // get the task list width
    fColWidth =ui->taskTable->width();

    // get average size of each column
    fColWidth/=CONST_TASK_ABORT+1;

    // Set average size of each column
    ui->taskTable->setColumnWidth(CONST_TASK_SOURCE,      fColWidth+100);
    ui->taskTable->setColumnWidth(CONST_TASK_DESTINATION, fColWidth+340);
    ui->taskTable->setColumnWidth(CONST_TASK_TYPE,        fColWidth-160);
    ui->taskTable->setColumnWidth(CONST_TASK_TOTALSIZE,   fColWidth-100);
    ui->taskTable->setColumnWidth(CONST_TASK_PERSENTAGE,  fColWidth);
    ui->taskTable->setColumnWidth(CONST_TASK_STATUS,      fColWidth-80);
    ui->taskTable->setColumnWidth(CONST_TASK_ABORT,       fColWidth-100);
}

/**********************************************************************************/
/* Method Name : ~CTaskTab                                                        */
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
CTaskTab::~CTaskTab()
{
    delete ui;
}

/**********************************************************************************/
/* Method Name : AddCartridgeTask                                                 */
/* Purpose     : This function is used to create new task and append to task list */
/*               and set task attributes reference in CartridgeTab                */
/* Parameters  : 1. Parameter - pSource (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               2. Parameter - pDestination (input)                              */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               3. Parameter - pType (input)                                     */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               4. Parameter - pTotalSize (input)                                */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               5. Parameter - pStatus (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
//void CTaskTab::AddCartridgeTask(QString pSource,QString pDestination, QString pType,QString pTotalSize,QString pStatus)
//{
//    ST_TaskCtrl *pTaskTableCtrls=nullptr;

//    // get Max TaskList size
//    nMaxRows= GetMaxTask();

//    // add new Task in TaskList
//    InsertTaskInList();

//    // get Max TaskList size
//    nMaxRows= GetMaxTask();

//    // set the current Task Row Number
//    nRow =nMaxRows-1;

//    // create the New Object of Task control
//    pTaskTableCtrls                 = new ST_TaskCtrl;
//    pTaskTableCtrls->pSource        = new QTableWidgetItem(CONST_TASK_SOURCE);
//    pTaskTableCtrls->pDestination   = new QTableWidgetItem(CONST_TASK_DESTINATION);
//    pTaskTableCtrls->pType          = new QTableWidgetItem(CONST_TASK_TYPE);
//    pTaskTableCtrls->pTotalSize     = new QTableWidgetItem(CONST_TASK_TOTALSIZE);
//    pTaskTableCtrls->pProgressBar   = new QProgressBar;
//    pTaskTableCtrls->pStatus        = new QTableWidgetItem(CONST_TASK_STATUS);
//    pTaskTableCtrls->ppbAbort       = new QPushButton;
//    pTaskTableCtrls->ppbClear       = new QPushButton;

//    // append new task control to Task list
//    pListTaskCtrl.append(pTaskTableCtrls);

//    m_stTaskCtrl =(ST_TaskCtrl*)pListTaskCtrl.at(nRow);

//    // source
//    m_stTaskCtrl->pSource->setText(pSource);
//    m_stTaskCtrl->pSource->setToolTip(pSource);
//    m_stTaskCtrl->pSource->setIcon(QIcon(":/prefix1/Icon/SSD.png"));
//    ui->taskTable->setItem(nRow,CONST_TASK_SOURCE,m_stTaskCtrl->pSource);

//    // Destination
//    m_stTaskCtrl->pDestination->setText(pDestination);
//    m_stTaskCtrl->pDestination->setToolTip(pDestination);
//    ui->taskTable->setItem(nRow,CONST_TASK_DESTINATION,m_stTaskCtrl->pDestination);

//    // Type
//    m_stTaskCtrl->pType->setText(pType);
//    m_stTaskCtrl->pType->setToolTip(pType);
//    m_stTaskCtrl->pType->setTextAlignment(Qt::AlignHCenter);
//    ui->taskTable->setItem(nRow,CONST_TASK_TYPE,m_stTaskCtrl->pType);

//    // Total Size
//    m_stTaskCtrl->pTotalSize->setText(pTotalSize);
//    m_stTaskCtrl->pTotalSize->setToolTip(pTotalSize);
//    m_stTaskCtrl->pTotalSize->setTextAlignment(Qt::AlignHCenter);
//    ui->taskTable->setItem(nRow,CONST_TASK_TOTALSIZE,m_stTaskCtrl->pTotalSize);

//    // Progressbar
//    m_stTaskCtrl->pProgressBar->setRange(CONST_PROGRESSBAR_MIN,CONST_PROGRESSBAR_MAX);
//    m_stTaskCtrl->pProgressBar->setAlignment(Qt::AlignmentFlag::AlignCenter);
//    m_stTaskCtrl->pProgressBar->setValue(CONST_PROGRESSBAR_MIN);
//    ui->taskTable->setCellWidget(nRow,CONST_TASK_PERSENTAGE,m_stTaskCtrl->pProgressBar);

//    // Status
//    m_stTaskCtrl->pStatus->setText(pStatus);
//    m_stTaskCtrl->pStatus->setTextAlignment(Qt::AlignHCenter);
//    ui->taskTable->setItem(nRow,CONST_TASK_STATUS,m_stTaskCtrl->pStatus);

//    // stop
//    m_stTaskCtrl->ppbAbort->setText(tr("Abort"));
//    m_stTaskCtrl->ppbClear->setText(tr("Clear"));
//    ui->taskTable->setCellWidget(nRow,CONST_TASK_ABORT,m_stTaskCtrl->ppbAbort);

//    // copy the referance of task control in cartridgeTab
//    CCartridgeTab::Instance()->SetTaskCtrlRef(m_stTaskCtrl);

//    // show clear button
//    EnableClearTaskBtn(pListTaskCtrl.count()>0 ? TRUE: FALSE);
//    ui->taskTable->verticalScrollBar()->setValue(ui->taskTable->verticalScrollBar()->maximum());
//}

/**********************************************************************************/
/* Method Name : AddArchiveTask                                                   */
/* Purpose     : This function is used to create new task and append to task list */
/*               and set task attributes reference in ArchiveTab                  */
/* Parameters  : 1. Parameter - pSource (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               2. Parameter - pDestination (input)                              */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               3. Parameter - pType (input)                                     */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               4. Parameter - pTotalSize (input)                                */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               5. Parameter - pStatus (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
//void CTaskTab::AddArchiveTask(QString pSource,QString pDestination,QString pType, QString pTotalSize,QString pStatus)
//{
//    ST_TaskCtrl *pTaskTableCtrls=nullptr;

//    // get Max TaskList size
//    nMaxRows= GetMaxTask();

//    // add new Task in TaskList
//    InsertTaskInList();

//    // get Max TaskList size
//    nMaxRows= GetMaxTask();

//    // set the current Task Row Number
//    nRow =nMaxRows-1;

//    // create the New Object of Task control
//    pTaskTableCtrls                 = new ST_TaskCtrl;
//    pTaskTableCtrls->pSource        = new QTableWidgetItem(CONST_TASK_SOURCE);
//    pTaskTableCtrls->pDestination   = new QTableWidgetItem(CONST_TASK_DESTINATION);
//    pTaskTableCtrls->pType          = new QTableWidgetItem(CONST_TASK_TYPE);
//    pTaskTableCtrls->pTotalSize     = new QTableWidgetItem(CONST_TASK_TOTALSIZE);
//    pTaskTableCtrls->pProgressBar   = new QProgressBar;
//    pTaskTableCtrls->pStatus        = new QTableWidgetItem(CONST_TASK_STATUS);
//    pTaskTableCtrls->ppbAbort       = new QPushButton;
//    pTaskTableCtrls->ppbClear       = new QPushButton;

//    // append new task control to Task list
//    pListTaskCtrl.append(pTaskTableCtrls);

//    m_stTaskCtrl =(ST_TaskCtrl*)pListTaskCtrl.at(nRow);

//    // source
//    m_stTaskCtrl->pSource->setText(pSource);
//    m_stTaskCtrl->pSource->setToolTip(pSource);
//    m_stTaskCtrl->pSource->setIcon(QIcon(":/prefix1/Icon/Archive.png"));
//    ui->taskTable->setItem(nRow,CONST_TASK_SOURCE,m_stTaskCtrl->pSource);

//    // Destination
//    m_stTaskCtrl->pDestination->setText(pDestination);
//    m_stTaskCtrl->pDestination->setToolTip(pDestination);
//    ui->taskTable->setItem(nRow,CONST_TASK_DESTINATION,m_stTaskCtrl->pDestination);

//    // Type
//    m_stTaskCtrl->pType->setText(pType);
//    m_stTaskCtrl->pType->setToolTip(pType);
//    m_stTaskCtrl->pType->setTextAlignment(Qt::AlignHCenter);
//    ui->taskTable->setItem(nRow,CONST_TASK_TYPE,m_stTaskCtrl->pType);

//    // Total Size
//    m_stTaskCtrl->pTotalSize->setText(pTotalSize);
//    m_stTaskCtrl->pTotalSize->setToolTip(pTotalSize);
//    m_stTaskCtrl->pTotalSize->setTextAlignment(Qt::AlignHCenter);
//    ui->taskTable->setItem(nRow,CONST_TASK_TOTALSIZE,m_stTaskCtrl->pTotalSize);

//    // Progressbar
//    m_stTaskCtrl->pProgressBar->setRange(CONST_PROGRESSBAR_MIN,CONST_PROGRESSBAR_MAX);
//    m_stTaskCtrl->pProgressBar->setAlignment(Qt::AlignmentFlag::AlignCenter);
//    m_stTaskCtrl->pProgressBar->setValue(CONST_PROGRESSBAR_MIN);
//    ui->taskTable->setCellWidget(nRow,CONST_TASK_PERSENTAGE,m_stTaskCtrl->pProgressBar);

//    // Status
//    m_stTaskCtrl->pStatus->setText(pStatus);
//    m_stTaskCtrl->pStatus->setTextAlignment(Qt::AlignHCenter);
//    ui->taskTable->setItem(nRow,CONST_TASK_STATUS,m_stTaskCtrl->pStatus);

//    // stop
//    m_stTaskCtrl->ppbAbort->setText(tr("Abort"));
//    m_stTaskCtrl->ppbClear->setText(tr("Clear"));
//    ui->taskTable->setCellWidget(nRow,CONST_TASK_ABORT,m_stTaskCtrl->ppbAbort);

//    // copy the referance of task control in cartridgeTab
//    CArchiveTab::Instance()->SetTaskCtrlRef(m_stTaskCtrl);

//    // show clear button
//    EnableClearTaskBtn(pListTaskCtrl.count()>0 ? TRUE: FALSE);
//    ui->taskTable->verticalScrollBar()->setValue(ui->taskTable->verticalScrollBar()->maximum());
//}

/**********************************************************************************/
/* Method Name : AddCh10Task                                                      */
/* Purpose     : This function is used to create new task and append to task list */
/*               and set task attributes referance in Ch10FileTab                 */
/* Parameters  : 1. Parameter - pSource (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               2. Parameter - pDestination (input)                              */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               3. Parameter - pType (input)                                     */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               4. Parameter - pTotalSize (input)                                */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               5. Parameter - pStatus (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CTaskTab::AddCh10Task(QString pSource,QString pDestination,QString pType, QString pTotalSize,QString pStatus)
{
    ST_TaskCtrl *pTaskTableCtrls=nullptr;

    // get Max TaskList size
    nMaxRows= GetMaxTask();

    // add new Task in TaskList
    InsertTaskInList();

    // get Max TaskList size
    nMaxRows= GetMaxTask();

    // set the current Task Row Number
    nRow =nMaxRows-1;

    // create the New Object of Task control
    pTaskTableCtrls                 = new ST_TaskCtrl;
    pTaskTableCtrls->pSource        = new QTableWidgetItem(CONST_TASK_SOURCE);
    pTaskTableCtrls->pDestination   = new QTableWidgetItem(CONST_TASK_DESTINATION);
    pTaskTableCtrls->pType          = new QTableWidgetItem(CONST_TASK_TYPE);
    pTaskTableCtrls->pTotalSize     = new QTableWidgetItem(CONST_TASK_TOTALSIZE);
    pTaskTableCtrls->pProgressBar   = new QProgressBar;
    pTaskTableCtrls->pStatus        = new QTableWidgetItem(CONST_TASK_STATUS);
    pTaskTableCtrls->ppbAbort       = new QPushButton;
    pTaskTableCtrls->ppbClear       = new QPushButton;

    // append new task control to Task list
    pListTaskCtrl.append(pTaskTableCtrls);

    m_stTaskCtrl =(ST_TaskCtrl*)pListTaskCtrl.at(nRow);

    // source
    m_stTaskCtrl->pSource->setText(pSource);
    m_stTaskCtrl->pSource->setToolTip(pSource);
    m_stTaskCtrl->pSource->setIcon(QIcon(":/prefix1/Icon/file.png"));
    ui->taskTable->setItem(nRow,CONST_TASK_SOURCE,m_stTaskCtrl->pSource);

    // Destination
    m_stTaskCtrl->pDestination->setText(pDestination);
    m_stTaskCtrl->pDestination->setToolTip(pDestination);
    ui->taskTable->setItem(nRow,CONST_TASK_DESTINATION,m_stTaskCtrl->pDestination);

    // Type
    m_stTaskCtrl->pType->setText(pType);
    m_stTaskCtrl->pType->setToolTip(pType);
    m_stTaskCtrl->pType->setTextAlignment(Qt::AlignHCenter);
    ui->taskTable->setItem(nRow,CONST_TASK_TYPE,m_stTaskCtrl->pType);

    // Total Size
    m_stTaskCtrl->pTotalSize->setText(pTotalSize);
    m_stTaskCtrl->pTotalSize->setToolTip(pTotalSize);
    m_stTaskCtrl->pTotalSize->setTextAlignment(Qt::AlignHCenter);
    ui->taskTable->setItem(nRow,CONST_TASK_TOTALSIZE,m_stTaskCtrl->pTotalSize);

    // Progressbar
    m_stTaskCtrl->pProgressBar->setRange(CONST_PROGRESSBAR_MIN,CONST_PROGRESSBAR_MAX);
    m_stTaskCtrl->pProgressBar->setAlignment(Qt::AlignmentFlag::AlignCenter);
    m_stTaskCtrl->pProgressBar->setValue(CONST_PROGRESSBAR_MIN);
    ui->taskTable->setCellWidget(nRow,CONST_TASK_PERSENTAGE,m_stTaskCtrl->pProgressBar);

    // Status
    m_stTaskCtrl->pStatus->setText(pStatus);
    m_stTaskCtrl->pStatus->setTextAlignment(Qt::AlignHCenter);
    ui->taskTable->setItem(nRow,CONST_TASK_STATUS,m_stTaskCtrl->pStatus);

    // stop
    m_stTaskCtrl->ppbAbort->setText(tr("Abort"));
    m_stTaskCtrl->ppbClear->setText(tr("Clear"));
    ui->taskTable->setCellWidget(nRow,CONST_TASK_ABORT,m_stTaskCtrl->ppbAbort);

    // copy the referance of task control in cartridgeTab
    CCh10FileTab::Instance()->SetTaskCtrlRef(m_stTaskCtrl);

    // show clear button
    EnableClearTaskBtn(pListTaskCtrl.count()>0 ? TRUE: FALSE);
    ui->taskTable->verticalScrollBar()->setValue(ui->taskTable->verticalScrollBar()->maximum());
}

/**********************************************************************************/
/* Method Name : DeleteTask                                                       */
/* Purpose     : This function is used to delete task in tasklist if task element */
/*               match with element in the task list                              */
/* Parameters  : 1. Parameter - pdelTaskTableCtrl (input)                         */
/*                  Type - ST_TaskCtrl *                                          */
/*                  Passed - pass by reference                                    */
/* Return Value: void                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
void CTaskTab::DeleteTask(ST_TaskCtrl*pdelTaskTableCtrl)
{
    ST_TaskCtrl *l_stTaskCtrl= nullptr;

    for (nIndex=0; nIndex < pListTaskCtrl.count();nIndex++)
    {
        l_stTaskCtrl =pListTaskCtrl.at(nIndex);

        // compare task element with list of task
        if(l_stTaskCtrl==pdelTaskTableCtrl)
        {
            // delete the task from the Task List
            pListTaskCtrl.removeAt(nIndex);

            // assign null after delete task element
            if(l_stTaskCtrl!=nullptr)
            {
                delete l_stTaskCtrl;
                l_stTaskCtrl = nullptr;
            }
        }
    }

    // enabled Clear button if Task list is not empty
    EnableClearTaskBtn(pListTaskCtrl.count()>0 ? TRUE: FALSE);
}

/**********************************************************************************/
/* Method Name : ClearTask                                                        */
/* Purpose     : This function is used to delete the task in TaskList if the      */
/*               task status is completed or aborted.                             */
/*               Enable clear button if TaskList is not empty.                    */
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
void CTaskTab::ClearTask()
{
    ST_TaskCtrl *l_stTaskCtrl= nullptr;

    // check for empty list
    if(pListTaskCtrl.count()==0)
        return;

    for (nIndex=pListTaskCtrl.count()-1; nIndex >=0 ;nIndex--)
    {
        l_stTaskCtrl =pListTaskCtrl.at(nIndex);

        // check status is completed or aborted
        if(l_stTaskCtrl->pStatus->text()==tr("Completed") ||
                l_stTaskCtrl->pStatus->text()==tr("Aborted"))
        {
            // get Task List row number
            nRow = l_stTaskCtrl->pStatus->row();

            delete pListTaskCtrl.at(nIndex)->pSource;
            delete pListTaskCtrl.at(nIndex)->pDestination;
            delete pListTaskCtrl.at(nIndex)->pType;
            delete pListTaskCtrl.at(nIndex)->pTotalSize;
            delete pListTaskCtrl.at(nIndex)->pProgressBar;
            delete pListTaskCtrl.at(nIndex)->pStatus;
            delete pListTaskCtrl.at(nIndex)->ppbAbort;
            delete pListTaskCtrl.at(nIndex)->ppbClear;

            pListTaskCtrl.at(nIndex)->pSource = nullptr;
            pListTaskCtrl.at(nIndex)->pDestination = nullptr;
            pListTaskCtrl.at(nIndex)->pType = nullptr;
            pListTaskCtrl.at(nIndex)->pTotalSize = nullptr;
            pListTaskCtrl.at(nIndex)->pProgressBar = nullptr;
            pListTaskCtrl.at(nIndex)->pStatus = nullptr;
            pListTaskCtrl.at(nIndex)->ppbAbort = nullptr;
            pListTaskCtrl.at(nIndex)->ppbClear = nullptr;

            // remove row content from task list
            ui->taskTable->removeRow(nRow);

            // assign null for deleted Task object
            if(l_stTaskCtrl!=nullptr)
            {
                delete l_stTaskCtrl;
                l_stTaskCtrl = nullptr;
            }
            // delete object from the Task List
            pListTaskCtrl.removeAt(nIndex);
        }
    }
    // enabled Clear button if Task list is not empty
    EnableClearTaskBtn(pListTaskCtrl.count()>0 ? TRUE: FALSE);
}

/**********************************************************************************/
/* Method Name : IsCartridgeTaskInPrg                                             */
/* Purpose     : This function is used to check for the task in tasklist if task  */
/*               for the Drive is in Progress                                     */
/*               match with element in the task list                              */
/* Parameters  : 1. Parameter - pSource(input)                                    */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/* Return Value: bool                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
bool CTaskTab:: IsCartridgeTaskInPrg(QString pSource)
{
    ST_TaskCtrl *l_stTaskCtrl= nullptr;

    // check for empty list
    if(pListTaskCtrl.count()==0)
        return false;

    for (nIndex=pListTaskCtrl.count()-1; nIndex >=0 ;nIndex--)
    {
        l_stTaskCtrl =pListTaskCtrl.at(nIndex);
        if(l_stTaskCtrl->pSource->text() == pSource)
        {
            if(l_stTaskCtrl->pStatus->text()==tr("In Progress") )
            {
                return true;
            }
        }
    }
    return false;
}
