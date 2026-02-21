#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    qApp->processEvents();

    //clear tab
    ui->tabWidget->clear();

    // clear statustab
    ui->statustab->clear();

    //Initialize the Tab Objects
    InitTabObject();

    //Add Operation Tab
    InitOperationTabCtrl();

    //Add Status Tab
    InitStatusTabCtrl();

    // set mainwindow with full screen
    showFullScreen();

    // initialize the connect methods

    this->setWindowTitle("ERS");
    connect(this,SIGNAL(SigStatus(QString)),pStatusTab,SLOT(AddStatus(QString)));

}

MainWindow::~MainWindow()
{
    delete ui;
}

/**********************************************************************************/
/* Method Name : InitTabObject                                                    */
/* Purpose     : This function is used to initialize the below objects            */
/*               CartridgeTab, ArchiveTab, Ch10FileTab, StatusTab, TaskTab        */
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
void MainWindow::InitTabObject()
{
    // initialize Ch10FileTab
    pCh10FileTab  = CCh10FileTab::Instance();

    // initialize StatusTab
    pStatusTab    = CStatusTab::Instance();

    // initialize TaskTab
    pTaskTab      = CTaskTab::Instance();

    // get Max Column size in Ch10FileTab
    m_MaxCol = pCh10FileTab->GetListColCount();

    if(m_MaxCol==CONST_S_DATA)
    {

    }
    else
    {
        // set channel List col size
        pCh10FileTab->SetChannelListColSize();
    }

}

/**********************************************************************************/
/* Method Name : InitOperationTabCtrl                                             */
/* Purpose     : This function is used to add operation tab such as               */
/*               CartridgeTab, ArchiveTab, Ch10FileTab and set icon, tooltip      */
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
void MainWindow::InitOperationTabCtrl()
{
    // create operation Tab
    ui->tabWidget->insertTab(0,pCh10FileTab,tr("Ch10 Files"));

    // setIcon for each Tab
    ui->tabWidget->setTabIcon(0,QIcon(":/prefix1/Icon/session2.png"));

    // setTool tip for each Tab
    ui->tabWidget->setTabToolTip(0,"Ch10 File page");

}

/**********************************************************************************/
/* Method Name : InitStatusTabCtrl                                                */
/* Purpose     : This function is used to add status tab such as                  */
/*               StatusTab, TaskTab and set icon, tooltip                         */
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
void MainWindow::InitStatusTabCtrl()
{
    // create status tab
    ui->statustab->insertTab(0,pStatusTab,tr("Status"));
    ui->statustab->insertTab(1,pTaskTab,tr("Task"));

    // seticon for each tab
    ui->statustab->setTabIcon(0,QIcon(":/prefix1/Icon/status.png"));
    ui->statustab->setTabIcon(1,QIcon(":/prefix1/Icon/task.png"));

    // settooltip for each tab
    ui->statustab->setTabToolTip(0,"Status page");
    ui->statustab->setTabToolTip(1,"Task page");

    // set splitter size
    ui->splitter->setStretchFactor(0,3);
    ui->splitter->setStretchFactor(1,1);
}



/**********************************************************************************/
/* Method Name : on_statustab_currentChanged                                      */
/* Purpose     : This function is used to set the selected tab in the             */
/*              StatusTab and set list column size                                */
/* Parameters  : 1. Parameter - index (input)                                     */
/*                  Type - int                                                    */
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
void MainWindow::on_statustab_currentChanged(int index)
{
    // get name of the current tab selected
    m_sStatusTab =ui->statustab->tabText(index);

    switch(index)
    {
    case 0:
    {
        // check tab name is status
        if(m_sStatusTab==tr("Status"))
        {
            //  pStatusTab
        }
    }
        break;
    case 1:
    {
        // check tab name is Task
        if(m_sStatusTab==tr("Task"))
        {
            // initialize connect method
            connect(this,SIGNAL(SigListTaskColSize()),pTaskTab,SLOT(SetListColSize()));

            // set list column size
            emit SigListTaskColSize();
        }
    }
        break;
    }
}

