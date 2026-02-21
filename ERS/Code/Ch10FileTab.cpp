/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CCh10FileTab                                                     */
/*                                                                                */
/* Description : This class is used to download the data from the selected        */
/*               ch10file to the selected memory device location                  */
/*                                                                                */
/**********************************************************************************/

#include "Ch10FileTab.h"
#include "ui_Ch10FileTab.h"
#include "StatusTab.h"
#include <TaskTab.h>
#include <QAction>
#include <QFileDialog>

// initialize the pCh10FilesDlg variable
CCh10FileTab *CCh10FileTab::pCh10FilesDlg=nullptr;

/**********************************************************************************/
/* Method Name : CCh10FileTab                                                     */
/* Purpose     : This function is used to initialize varialbe of CCh10FileTab     */
/* Parameters  : 1. Parameter - parent (input)                                    */
/*                  Type - QWidget *                                              */
/*                  Passed - pass by Reference                                    */
/* Return Value: NIL                                                              */
/**********************************************************************************/
CCh10FileTab::CCh10FileTab(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CCh10FileTab)
{
    ui->setupUi(this);

    SetDefault();

    InitTree();

    m_pTWRootNode = AddRootNode(tr("CH10 File"));

    InitListFont();

    InitListChannel();

    InitSplitter();

    InitButtonToolTip();

    HideExtractionButton();

    ui->treeWidget->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(ui->pbLoadCH10File,SIGNAL(clicked()),this,SLOT(on_LoadCH10File_clicked()));
    connect(ui->pbExtractCh10file,SIGNAL(clicked()),this,SLOT(on_ExtractCh10File_clicked()));
    connect(ui->pbExtractChannel,SIGNAL(clicked()),this,SLOT(on_ExtractChannel_clicked()));
    connect(ui->pbRemoveCh10file,SIGNAL(clicked()),this,SLOT(on_RemoveCh10File_clicked()));

    connect(this,SIGNAL(SigCreateTask(QString,QString,QString,QString,QString)),CTaskTab::Instance(),SLOT(AddCh10Task(QString,QString,QString,QString,QString)));
    connect(this,SIGNAL(SigStatus(QString)),CStatusTab::Instance(),SLOT(AddStatus(QString)));
}

/**********************************************************************************/
/* Method Name : Instance                                                         */
/* Purpose     : This function is used to return the CCh10FileTab Object.         */
/*               If object is null it create new CCh10FileTab Object              */
/* Parameters  : None                                                             */
/* Return referance: CCartridgeTab *                                              */
/**********************************************************************************/
CCh10FileTab *CCh10FileTab::Instance()
{
    if(pCh10FilesDlg==nullptr)
    {
        pCh10FilesDlg = new CCh10FileTab;
    }
    return pCh10FilesDlg;
}

/**********************************************************************************/
/* Method Name : InitSplitter                                                     */
/* Purpose     : This function is used to initialize the splitter window          */
/*                                                                                */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::InitSplitter()
{
    ui->splitter_2->setStretchFactor(0,0);
    ui->splitter_2->setStretchFactor(1,3);
    ui->splitter->setStretchFactor(0,3);
    ui->splitter->setStretchFactor(1,1);
}

/**********************************************************************************/
/* Method Name : InitButtonToolTip                                                */
/* Purpose     : This function is used to update tool tip for button              */
/*                                                                                */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::InitButtonToolTip()
{
    ui->pbLoadCH10File->setToolTip("Load CH10 File");
    ui->pbExtractCh10file->setToolTip("Extract Ch10 file");
    ui->pbExtractChannel->setToolTip("Extract Channel");
    ui->pbRemoveCh10file->setToolTip("Remove CH10 File");

    ui->pbExtractCh10file->setVisible(false);

}

/**********************************************************************************/
/* Method Name : InitListFont                                                     */
/* Purpose     : This function is used to set font for List                       */
/*                                                                                */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::InitListFont()
{
    m_Font =ui->tableWidget->font();

    m_FontSize=m_Font.pointSize();

    m_Font.setPointSize(m_FontSize+2);

    ui->tableWidget->setFont(m_Font);
}

/**********************************************************************************/
/* Method Name : InitTree                                                         */
/* Purpose     : This function is used to initialize the Tree                     */
/*                                                                                */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::InitTree()
{
    QStringList TreeList;
    // hide header in tree widget
    ui->treeWidget->setHeaderHidden(true);

    // set treewidget with minimum width
    ui->treeWidget->setMinimumWidth(0);

    // set maximum column
    ui->treeWidget->setColumnCount(6);

    ui->treeWidget->hideColumn(2);
    ui->treeWidget->hideColumn(3);
    ui->treeWidget->hideColumn(4);
    ui->treeWidget->hideColumn(5);
    ui->treeWidget->hideColumn(6);

    TreeList.insert(0,"ch10file");
    TreeList.insert(1,"Intervel");
    TreeList.insert(2," ");
    TreeList.insert(3," ");
    TreeList.insert(4," ");
    TreeList.insert(5," ");

    ui->treeWidget->setHeaderLabels(TreeList);

    ui->treeWidget->setExpandsOnDoubleClick(true);
    ui->treeWidget->setColumnWidth(0,300);
    ui->treeWidget->setColumnWidth(1,200);
    // hide tree widget column 2,3,4,5,6

    // get treewidget font
    m_Font     = ui->treeWidget->font();
    m_FontSize = m_Font.pointSize();

    // set treewidget font
    m_Font.setPointSize(m_FontSize+3);

    ui->treeWidget->setFont(m_Font);
}


/**********************************************************************************/
/* Method Name : DefaultAircraftInfo                                              */
/* Purpose     : This function is used to updated the default value for           */
/*               AircratInfo details in middle window                             */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::DefaultAircraftInfo()
{
    ui->lvAircraft->setText(tr("---"));
    ui->lvAircraft->setToolTip(tr("---"));

    ui->lvCode->setText(tr("---"));
    ui->lvCode->setToolTip(tr("---"));

    ui->lvPilot->setText(tr("---"));
    ui->lvPilot->setToolTip(tr("---"));

    ui->lvFlight->setText(tr("---"));
    ui->lvFlight->setToolTip(tr("---"));

    ui->lvDate->setText(tr("---"));
    ui->lvDate->setToolTip(tr("---"));

    ui->lvStartTime->setText(tr("---"));
    ui->lvStartTime->setToolTip(tr("---"));

    ui->lvEndTime->setText(tr("---"));
    ui->lvEndTime->setToolTip(tr("---"));

    ui->lvAircraft->setVisible(false);
    ui->lvCode->setVisible(false);
    ui->lvPilot->setVisible(false);
    ui->lvFlight->setVisible(false);
    ui->lvDate->setVisible(false);
    ui->lvStartTime->setVisible(false);
    ui->lvEndTime->setVisible(false);
    ui->lAircraft->setVisible(false);
    ui->lCode->setVisible(false);
    ui->lPilot->setVisible(false);
    ui->lFlight->setVisible(false);
    ui->lDate->setVisible(false);
    ui->lStartTime->setVisible(false);
    ui->lEndTime->setVisible(false);
}

/**********************************************************************************/
/* Method Name : InitListChannel                                                  */
/* Purpose     : This function is used to display the list of channel information */
/*               with aircraft details and set size of each columnin list         */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::InitListChannel()
{
    // init channel header
    DefaultChannelHeader();

    nTableRow =0;
    // set default value for aircraft information
    DefaultAircraftInfo();

    // set column size of each attribute in channel list
    SetChannelListColSize();
}

/**********************************************************************************/
/* Method Name : DefaultChannelHeader                                             */
/* Purpose     : This function is used to initialize List in middle window with   */
/*               given header of channel information                              */
/* Parameters  : NIL                                                              */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::DefaultChannelHeader()
{
    QStringList list;

    list.insert(CONST_CH10_SOURCENAME, tr("Source"));
    list.insert(CONST_CH10_NAME,       tr("Channel Name"));
    list.insert(CONST_CH10_TYPE,       tr("Type"));
    list.insert(CONST_CH10_SIZE,       tr("Size"));

    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(CONST_CH10_DATA);

    ui->tableWidget->setHorizontalHeaderLabels(list);

}

/**********************************************************************************/
/* Method Name : ~CCh10FileTab                                                    */
/* Purpose     : This function is used release memory for ui variable.when        */
/*               dectructor is called                                             */
/* Parameters  : NIL                                                              */
/* Return Value: NONE                                                             */
/**********************************************************************************/
CCh10FileTab::~CCh10FileTab()
{
    delete ui;
}


/**********************************************************************************/
/* Method Name : SetChannelListColSize                                            */
/* Purpose     : This function is used read the current width of list and set     */
/*               size of each column in Channel list                              */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::SetChannelListColSize()
{
    m_ColWidth =ui->tableWidget->width();
    m_ColWidth/=CONST_CH10_DATA;
    ui->tableWidget->setColumnWidth(CONST_CH10_SOURCENAME,m_ColWidth);
    ui->tableWidget->setColumnWidth(CONST_CH10_NAME,      m_ColWidth);
    ui->tableWidget->setColumnWidth(CONST_CH10_TYPE,      m_ColWidth);
    ui->tableWidget->setColumnWidth(CONST_CH10_SIZE,      m_ColWidth-20);
}

/**********************************************************************************/
/* Method Name : AddRootNode                                                      */
/* Purpose     : This function is used add ch10 root node in top level Item       */
/*               of the Treewidget Item and return the new node                   */
/* Parameters  : 1. Parameter - name (input)                                      */
/*                  Type - QString                                                */
/*                  Passed - pass by Reference                                    */
/* Return Value: QTreeWidgetItem *                                                */
/**********************************************************************************/
QTreeWidgetItem * CCh10FileTab::AddRootNode(const QString & name)
{
    QTreeWidgetItem *pObjTW = new QTreeWidgetItem(ui->treeWidget,IDD_ROOT_NODE);
    pObjTW->setFlags( Qt::ItemIsDragEnabled| Qt::ItemIsDropEnabled |Qt::ItemIsEnabled );
    pObjTW->setIcon(0, QIcon(tr(":/prefix1/Icon/session2.png")));
    pObjTW->setText(0,name);
    ui->treeWidget->insertTopLevelItem(0,pObjTW);
    return  pObjTW;
}

/**********************************************************************************/
/* Method Name : AddSession                                                       */
/* Purpose     : This function is used add session node below ch10 Node           */
/*               and return the session node                                      */
/* Parameters  : 1. Parameter - parent (input)                                    */
/*                  Type - QTreeWidgetItem                                        */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - name (input)                                      */
/*                  Type - QString                                                */
/*                  Passed - pass by Reference                                    */
/* Return Value: QTreeWidgetItem *                                                */
/**********************************************************************************/
QTreeWidgetItem * CCh10FileTab::AddSession(QTreeWidgetItem *parent,const QString & name)
{
    QFileInfo fileinfo;
    fileinfo.setFile(name);

    QTreeWidgetItem *pObjTreeWidgetItem = new QTreeWidgetItem(parent,IDD_FILE_ENTRY);
    pObjTreeWidgetItem->setIcon(0,QIcon(tr(":/prefix1/Icon/file.png")));
    pObjTreeWidgetItem->setFlags( Qt::ItemIsEnabled |Qt::ItemIsDropEnabled |Qt::ItemIsDragEnabled| Qt::ItemIsSelectable|Qt::ItemIsUserCheckable|Qt::ItemIsAutoTristate);
    pObjTreeWidgetItem->setCheckState(0,Qt::Checked);
    pObjTreeWidgetItem->setText(CONST_T_SESSION_NAME,fileinfo.fileName());
    pObjTreeWidgetItem->setText(CONST_T_SESSION_STRUCT,name);
    pObjTreeWidgetItem->setToolTip(0,name);
    parent->addChild(pObjTreeWidgetItem);

    return pObjTreeWidgetItem;
}

/**********************************************************************************/
/* Method Name : AddChannel                                                       */
/* Purpose     : This function is used add channel node below session Node        */
/*               and return the channel node                                      */
/* Parameters  : 1. Parameter - parent (input)                                    */
/*                  Type - QTreeWidgetItem                                        */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - name (input)                                      */
/*                  Type - QString                                                */
/*                  Passed - pass by Reference                                    */
/*               3. Parameter - type (input)                                      */
/*                  Type - int                                                    */
/*                  Passed - pass by value                                        */
/* Return Value: QTreeWidgetItem *                                                */
/**********************************************************************************/
QTreeWidgetItem * CCh10FileTab::AddChannel(QTreeWidgetItem *parent,const QString & name, int type)
{
    QTreeWidgetItem *pObjTreeWidgetItem = new QTreeWidgetItem(parent,type);

    pObjTreeWidgetItem->setFlags(  pObjTreeWidgetItem->flags()|Qt::ItemIsEnabled |Qt::ItemIsDropEnabled |Qt::ItemIsDragEnabled| Qt::ItemIsSelectable |Qt::ItemIsUserCheckable/*|Qt::ItemIsAutoTristate*/);
    pObjTreeWidgetItem->setCheckState(0,Qt::Checked);
    SetChannelIcon(pObjTreeWidgetItem, type);
    pObjTreeWidgetItem->setText(CONST_T_CHANNEL_NAME,name);

    return pObjTreeWidgetItem;
}


/**********************************************************************************/
/* Method Name : SetChannelIcon                                                   */
/* Purpose     : This function is used to set icon for give node w.r.t to type    */
/*               of channel passed                                                */
/* Parameters  : 1. Parameter - pTwChannel (input)                                */
/*                  Type - QTreeWidgetItem *                                      */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - type (input)                                      */
/*                  Type - int64_t                                                */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::SetChannelIcon(QTreeWidgetItem *&pTwChannel, int64_t type)
{
    switch(type)
    {
    case IDD_CHANNEL_VIDEO:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/Media.png")));
        break;

    case IDD_CHANNEL_MIL1553B:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/MIL1553.png")));
        break;

    case IDD_CHANNEL_RS422:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/rs422.png")));
        break;
    case IDD_CHANNEL_ETHERNET:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/ethernet.png")));
        break;
    case IDD_CHANNEL_PCM_FMT:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/pcm.png")));
        break;
    case IDD_CHANNEL_IRIG_TIME:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/clock.png")));
        break;
    case IDD_CHANNEL_MSG_ID:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/msg.png")));
        break;
    case IDD_CHANNEL_ARINC:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/arinc.png")));
        break;
    default:
        pTwChannel->setIcon(0, QIcon(tr(":/prefix1/Icon/default.png")));
        break;
    }
}

/**********************************************************************************/
/* Method Name : on_LoadCH10File_clicked                                          */
/* Purpose     : This function is used to get the ch10file and if stanag is       */
/*               found, load ch10 with the channel information in tree            */
/*                                                                                */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::on_LoadCH10File_clicked()
{
    QString sListCh10file;

    sListCh10file= QFileDialog::getOpenFileName(this, tr("Open File"), "",tr("AllFiles(*.ch10 *.c10)"));

    emit SigStatus(tr("Loading CH10 file in progress"));

    if(sListCh10file.isEmpty())
    {
        emit SigStatus(tr("Loading CH10 file is terminated - no file selected"));
    }
    else
    {
        ST_SuStanagFileInfo *pstStanagFileInfo = nullptr;

        pstStanagFileInfo = new (std::nothrow) ST_SuStanagFileInfo;

        if(pstStanagFileInfo == nullptr)
        {
            emit SigStatus(tr("Loading CH10 file is Aborted : Can't Allocate Memory"));
            return;
        }

        if(!Search_Ch10File((char*)sListCh10file.toStdString().c_str()))
        {

            if(GetStanagCh10FileInfo((char*)sListCh10file.toStdString().c_str(),pstStanagFileInfo))
            {
                AddCh10File((char*)sListCh10file.toStdString().c_str(),pstStanagFileInfo);
            }
        }

        HideExtractionButton();

        DefaultTreeItemSelected();

        emit SigStatus(tr("Loading CH10 file is completed"));
    }
}

/**********************************************************************************/
/* Method Name : SetDefault                                                       */
/* Purpose     : This function is used to initialize member variable of           */
/*              CH10fileTab by default value                                      */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::SetDefault()
{
    m_pTWRootNode   = nullptr;
    m_pTWSession    = nullptr;
    m_pTWChannel    = nullptr;
    m_pGlobalData   = nullptr;
    m_pstTreeCh10Info = nullptr;

    m_pGlobalData   = CGlobalData::Instance();
}

/**********************************************************************************/
/* Method Name : AddCh10File                                                      */
/* Purpose     : This function is used add node with the given input              */
/*               Physicalnumber and stanagFileInfo                                */
/* Parameters  : 1. Parameter - pPhysicalNumber (input)                           */
/*                  Type - char *                                                 */
/*                  Passed - pass by reference                                    */
/*               2. Parameter - pstSuStanagFileInfo (input)                       */
/*                  Type - ST_SuStanagFileInfo *                                  */
/*                  Passed - pass by reference                                    */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::AddCh10File(char *pPhysicalNumber, ST_SuStanagFileInfo *pstSuStanagFileInfo)
{

    QString sRecords;
    QString sSession;
    QString sChannel;

    ST_TREE_CH10_INFO stTreeCh10FileInfo;
    ST_TIME_INTERVAL stTimeInterval;

    ST_TREE_CHANNEL_INFO lstTreeChinfo;

    int  nChRow=0;
    int nRow=0;
    int nMaxCh=0;
    int nChType=0;

    m_pTWSession = nullptr;
    m_pTWChannel = nullptr;

    ZeroMemory(&lstTreeChinfo,sizeof(ST_TREE_CHANNEL_INFO));

    if(pstSuStanagFileInfo->stSuFileInfo.stSumatsInformation.empty())
        return;

    if(pstSuStanagFileInfo->uFileBlkCnt!=0)
    {
        // set caption

        QFileInfo file(pPhysicalNumber);

        sSession = QString().asprintf("%s",(char*)file.fileName().toStdString().c_str());
        m_pTWSession   = AddSession(m_pTWRootNode,pPhysicalNumber);

        //stTreeCh10FileInfo.cpCH10FileName = new char[strlen(pPhysicalNumber)+1];
        strcpy_s(stTreeCh10FileInfo.cpCH10FileName,pPhysicalNumber);

        stTreeCh10FileInfo.pstSuStanagFileInfo=pstSuStanagFileInfo;
        // set session structure
        nRow = m_pTWSession->parent()->indexOfChild(m_pTWSession);

        m_pTWSession->setText(CONST_T_SESSION_TIME,tr("FULL"));
        strcpy((char*)&stTreeCh10FileInfo.cpTimeDuration,"FULL");

        memcpy(&stTimeInterval.StartDatation,&pstSuStanagFileInfo->stSuFileInfo.StartDatation,sizeof(pstSuStanagFileInfo->stSuFileInfo.StartDatation));
        memcpy(&stTimeInterval.EndDatation,&pstSuStanagFileInfo->stSuFileInfo.EndDatation,sizeof(pstSuStanagFileInfo->stSuFileInfo.EndDatation));

        nMaxCh = pstSuStanagFileInfo->stSuFileInfo.stSumatsInformation.size();

        memcpy(&stTreeCh10FileInfo.stTimeInterval,&stTimeInterval,sizeof(stTimeInterval));

        QString sTime;
        sTime = m_pGlobalData->GetDatationtoString(stTreeCh10FileInfo.stTimeInterval.StartDatation)+"-"+
                m_pGlobalData->GetDatationtoString(stTreeCh10FileInfo.stTimeInterval.EndDatation);

        for(int nChIndex=0;nChIndex<nMaxCh;nChIndex++ )
        {
            ST_SumatsInformation stChannelInfo;
            // get channel information
            stChannelInfo = pstSuStanagFileInfo->stSuFileInfo.stSumatsInformation.at(nChIndex);

            sChannel= QString().asprintf("%s",stChannelInfo.szDataSourceID);

            // get the channel type
            nChType = GetChannelType(&stChannelInfo);

            if(nChType!=IDD_CHANNEL_IRIG_TIME  )
            {
                ZeroMemory(&lstTreeChinfo,sizeof(ST_TREE_CHANNEL_INFO));
                // add channel in tree
                m_pTWChannel = AddChannel(m_pTWSession,sChannel, nChType);

                //set session structre
                nChRow = m_pTWChannel->parent()->indexOfChild(m_pTWChannel);

                // channel id
                lstTreeChinfo.uChID = stChannelInfo.iIndex;

                strcpy(lstTreeChinfo.carChannelName,(char*)sChannel.toStdString().c_str());
                lstTreeChinfo.stTmatsChInfo = stChannelInfo;

                stTreeCh10FileInfo.stTreeChannelInfo.push_back(lstTreeChinfo);

                m_pTWChannel->setText(2,QString::number(stChannelInfo.iIndex));
            }
        }
    }
    vstTreeCH10FileInfo.push_back(stTreeCh10FileInfo);
}


/**********************************************************************************/
/* Method Name : GetListColCount                                                  */
/* Purpose     : This function is used to return size of maximum column in list   */
/*               located in the middle window                                     */
/* Parameters  : None                                                             */
/* Return Value: int                                                              */
/**********************************************************************************/
int CCh10FileTab::GetListColCount()
{
    // get maximum column count in table widget
    int m_MaxCols = ui->tableWidget->columnCount();
    return m_MaxCols;
}

/**********************************************************************************/
/* Method Name : GetChannelType                                                   */
/* Purpose     : This function is used to return the channel type with the given  */
/*               channel information                                              */
/* Parameters  : 1. Parameter - stSumatsInformation (input)                       */
/*                  Type - ST_SumatsInformation *                                 */
/*                  Passed - pass by reference                                    */
/* Return Value: int                                                              */
/**********************************************************************************/
int CCh10FileTab::GetChannelType(ST_SumatsInformation *stSumatsInformation)
{
    int nChType=0;
    // check for video
    if(strcmp(stSumatsInformation->szChannelDataType,IDC_VIDEO)==0)
    {
        nChType = IDD_CHANNEL_VIDEO;
    } // check for mil1553b
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_MIL155B)==0)
    {
        nChType = IDD_CHANNEL_MIL1553B;
    } // check for RS422
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_RS422)==0)
    {
        nChType = IDD_CHANNEL_RS422;
    } // check for Ethernet
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_ETHERNET)==0)
    {
        nChType = IDD_CHANNEL_ETHERNET;
    } // check for PCM
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_PCM_FMT)==0)
    {
        nChType = IDD_CHANNEL_PCM_FMT;
    } // check for Irig Time
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_IRIG_TIME)==0)
    {
        nChType = IDD_CHANNEL_IRIG_TIME;
    } // check for Msg id
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_MESSAGE_ID)==0)
    {
        nChType = IDD_CHANNEL_MSG_ID;
    }
    else if(strcmp(stSumatsInformation->szChannelDataType,IDC_ARINC_ID)==0)
    {
        nChType = IDD_CHANNEL_ARINC;
    }
    else
    {
        nChType = IDD_CHANNEL_UNKNOWN;
    }

    return nChType;
}


/**********************************************************************************/
/* Method Name : GetStanagCh10FileInfo                                            */
/* Purpose     : This function is used to get stanag ch10file information for the */
/*               given input CH10 file name. It return true with stanagestructure */
/*               The details read from ch10file returns true on success else false*/
/* Parameters  : 1. Parameter - pcPhysicalDrive (input)                           */
/*                  Type - char_t *                                               */
/*                  Passed - pass by reference                                    */
/*             : 2. Parameter - pstStanagFileInfo (output)                        */
/*                  Type - ST_SuStanagFileInfo *                                  */
/*                  Passed - pass by reference                                    */
/* Return Value: int                                                              */
/*               The following return values is set                               */
/*               1) on Successful  return 1                                       */
/*               1) on failure  return 0                                          */
/*               1) on error   return 3                                           */
/**********************************************************************************/
int CCh10FileTab::GetStanagCh10FileInfo(char_t *pcPhysicalDrive,ST_SuStanagFileInfo *&pstStanagFileInfo)
{
    void * pHandle = nullptr;
    ST_SuStanagFileInfo *stStanagFileInfo = nullptr;

    STReturn rc;

    pHandle = new void*;

    rc= OpenDevice(&pHandle, pcPhysicalDrive);

    if(rc.bCode == K_RETURN_CODE_SUCCESSFUL)
    {
        emit SigStatus("Found  " + QString(pcPhysicalDrive));
        if(!rc.carrLog->empty())
        {
            emit SigStatus(rc.carrLog->c_str());
        }

        stStanagFileInfo= new (std::nothrow) ST_SuStanagFileInfo;

        if(stStanagFileInfo == nullptr)
        {
            emit SigStatus(tr("Loading CH10 file is Aborted : Can't Allocate Memory"));
            return false;
        }

        rc= DirCH10(pHandle, stStanagFileInfo);

        if(rc.bCode == K_RETURN_CODE_SUCCESSFUL || rc.bCode == 0)
        {
            if(!rc.carrLog->empty())
            {
                emit SigStatus(rc.carrLog->c_str());
            }

            pstStanagFileInfo = stStanagFileInfo;

            if(pHandle!= nullptr)
                CloseDevice(pHandle);
            return true;
        }
        else
        {
            if(!rc.carrLog->empty())
            {
                emit SigStatus(rc.carrLog->c_str());
            }

            if(pHandle!= nullptr)
                CloseDevice(pHandle);

            if(stStanagFileInfo!= nullptr)
            {
                delete stStanagFileInfo;
                stStanagFileInfo = nullptr;
            }
        }
    }
    else
    {
        if(!rc.carrLog->empty())
        {
            emit SigStatus(rc.carrLog->c_str());
        }
        if(pHandle!= nullptr)
            CloseDevice(pHandle);
        return 3;
    }
    return false;
}

/**********************************************************************************/
/* Method Name : Search_Ch10File                                                  */
/* Purpose     : This function is used return true if ch10 file element found in  */
/*               tree else returns false                                          */
/* Parameters  : 1. Parameter - pCH10File (input)                                 */
/*                  Type - char *                                                 */
/*                  Passed - pass by Reference                                    */
/* Return Value: bool                                                             */
/**********************************************************************************/
bool CCh10FileTab::Search_Ch10File(char *pCH10File)
{
    bool flag= false;
    int nMaxCH10File=0;
    QTreeWidgetItem *pTWCh10File= nullptr;
    QString sCh10FileName;
    nMaxCH10File = m_pTWRootNode->childCount();

    if(nMaxCH10File>0)
    {
        for(int item=0; item<nMaxCH10File; item++ )
        {
            pTWCh10File = m_pTWRootNode->child(item);
            sCh10FileName = pTWCh10File->text(CONST_T_DISK_STANAGSTRUCT);
            if(sCh10FileName.compare(pCH10File)==0)
            {
                flag = true;
                break;
            }
        }
    }
    return flag;
}

/**********************************************************************************/
/* Method Name : HideExtractionButton                                             */
/* Purpose     : This function is used to disable the extraction button in        */
/*               ch10fileTab                                                      */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::HideExtractionButton()
{
    ui->pbExtractChannel->setEnabled(false);
    ui->pbExtractCh10file->setEnabled(false);
    ui->pbRemoveCh10file->setEnabled(false);
}

/**********************************************************************************/
/* Method Name : DefaultTreeItemSelected                                          */
/* Purpose     : This function is used select first node with expanding the       */
/*               channel node                                                     */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::DefaultTreeItemSelected()
{
    QTreeWidgetItem *pTWItem= nullptr;
    QTreeWidgetItem *pTWChild= nullptr;
    QTreeWidgetItem *pTWNextItem= nullptr;
    QTreeWidgetItem *pTWCurItem= nullptr;
    int nChildCount=0;
    QModelIndex modelIndex;
    // get top level items
    pTWItem = ui->treeWidget->topLevelItem(0);

    // get cartridge count connected
    nChildCount = pTWItem->childCount();

    // check cartridge count greater then zero
    if(nChildCount>0)
    {
        // get the first cartridge
        pTWChild = pTWItem->child(0);

        QString name =pTWChild->text(0);
        // set first cartridge as selected item
        ui->treeWidget->setCurrentItem(pTWChild);

        modelIndex  = ui->treeWidget->selectionModel()->currentIndex();

        // get the current item selected in tree
        pTWCurItem  =  ui->treeWidget->currentItem();

        // expand the selected item in tree
        ui->treeWidget->expand(modelIndex);

        pTWNextItem  =  ui->treeWidget->itemBelow(pTWCurItem);

        ui->treeWidget->expandItem(pTWNextItem);

        on_treeWidget_itemClicked(pTWChild, 0);
    }
}

/**********************************************************************************/
/* Method Name : on_treeWidget_itemClicked                                        */
/* Purpose     : This function is used to display the ch10file information based  */
/*               on the node selected. The checkbox  state is checked or partially*/
/*               checked                                                          */
/*               The following information is displayed based on node selected    */
/*               state and sibling of the node                                    */
/*               a) when user click on the ch10file node, empty ch10file table is */
/*                  displayed                                                     */
/*               b) when user click on the session  or channel table is           */
/*                  displayed                                                     */
/* Parameters  : 1. Parameter - item (input)                                      */
/*                  Type - QTreeWidgetItem *                                      */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - column (input)                                    */
/*                  Type - int                                                    */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
{
    ST_SuStanagFileInfo *pstSuStanagFileInfo=nullptr;
    QString sModifiedTime;
    QString sFullTime="FULL";
    int nState=0;

    if(item==nullptr)
    {
        InitListChannel();
        HideExtractionButton();
        return;
    }
    switch(item->type())
    {
    // check for root node
    case IDD_ROOT_NODE:
        InitListChannel();
        HideExtractionButton();
        return;

    default:
        break;
    }

    // get  maximum count of cartridge connected to computer
    int nMaxCH10File = m_pTWRootNode->childCount();

    if(item->type()==IDD_FILE_ENTRY || item->type()>IDD_FILE_ENTRY )
    {
        InitListChannel();

        // get state of all the cartridge
        for(int nCnt=0 ; nCnt< nMaxCH10File ; nCnt++)
        {
            m_pTWSession = m_pTWRootNode->child(nCnt);

            if(m_pTWSession== nullptr)
                continue;

            if(m_pTWSession->flags()<0)
                continue;

            nState |=  m_pTWSession->checkState(0);

            sModifiedTime = m_pTWSession->text(CONST_T_SESSION_TIME);

            if(sFullTime.compare(sModifiedTime)!=0 && nState != Qt::Unchecked)
            {
                nState |=Qt::PartiallyChecked;
            }
            pstSuStanagFileInfo =GetTreeCH10FileInfo(m_pTWSession->text(CONST_T_DISK_STANAGSTRUCT));
            DisplayChannels(pstSuStanagFileInfo, m_pTWSession,item);
        }
    }

    ShowExtractionButton(nState);
}

/**********************************************************************************/
/* Method Name : GetTreeCH10FileInfo                                              */
/* Purpose     : This function is used return stanag file info structure for the  */
/*               given ch10file                                                   */
/* Parameters  : 1. Parameter - pCh10file (input)                                 */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/* Return Value: ST_SuStanagFileInfo *                                            */
/*               returns the stanag file info structure                           */
/**********************************************************************************/
ST_SuStanagFileInfo *CCh10FileTab::GetTreeCH10FileInfo(QString pCh10file)
{
    ST_SuStanagFileInfo *pstSuStanagFileInfo=nullptr;
    for(auto Treedisk : vstTreeCH10FileInfo)
    {
        if(strcmp(Treedisk.cpCH10FileName,(char*)pCh10file.toStdString().c_str())==0)
        {
            pstSuStanagFileInfo =Treedisk.pstSuStanagFileInfo;
            break;
        }
    }
    return pstSuStanagFileInfo;
}


/**********************************************************************************/
/* Method Name : DisplayChannels                                                  */
/* Purpose     : This function is used to display selected channel information &  */
/*               aircraft info, if the user click on session or channel node.     */
/*              If state of selected channel is checked or partial checked session*/
/*               displayed in middle window                                        */
/* Parameters  : 1. Parameter - pSuStanagFileInfo (input)                         */
/*                  Type - ST_SuStanagFileInfo *                                  */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - ppTWCH10File (input)                              */
/*                  Type - QTreeWidgetItem *                                      */
/*                  Passed - pass by Reference                                    */
/*               3. Parameter - ppTWCurItem (input)                               */
/*                  Type - QTreeWidgetItem *                                      */
/*                  Passed - pass by Reference                                    */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::DisplayChannels(ST_SuStanagFileInfo *pSuStanagFileInfo, QTreeWidgetItem *ppTWCH10File, QTreeWidgetItem *ppTWCurItem)
{
    QString sSource;
    QString sSession;
    QString sDataType;
    QString sChannelName;
    QString sStartTime;
    QString sEndTime;
    QString sChannelSize;
    QString value;

    int uChannelId=0;
    int iType;
    int nRow;
    int nMaxChannel;

    uint64_t uChSize;

    STDatation 		StartDatation;
    STDatation 		EndDatation;

    ST_SuFlightInfo  stTempFlightInfo;
    Qt::CheckState   state;
    QTreeWidgetItem  *pTempCh10File            = nullptr;
    QTreeWidgetItem  *pTwNodeSelected     = nullptr;

    // check cartridge item is unchecked
    if(ppTWCH10File->checkState(0)==Qt::Unchecked)
    {
        return;
    }

    sSource = ppTWCH10File->text(CONST_T_DISK_STANAGSTRUCT);

    sSession  = ppTWCH10File->text(0);

    state = ppTWCH10File->checkState(0);

    // get maximum channels
    nMaxChannel =pSuStanagFileInfo->stSuFileInfo.stSumatsInformation.size();


    ST_SumatsInformation pstSumatsInformation;

    for(int nItem=0 ; nItem<nMaxChannel; nItem++ )
    {
        // get selected channel info
        pstSumatsInformation = pSuStanagFileInfo->stSuFileInfo.stSumatsInformation.at(nItem);

        // get channel data type
        sDataType      = pstSumatsInformation.szChannelDataType;

        // get channel source id
        sChannelName   = pstSumatsInformation.szDataSourceID;

        uChSize = GetChannelSize(pSuStanagFileInfo,pstSumatsInformation.iIndex);

        if(uChSize!=0)
        {
            sChannelSize = m_pGlobalData->GetDataSize(uChSize);
        }
        else
        {
            sChannelSize =tr("---");
        }

        if(sDataType !=IDC_IRIG_TIME)
        {

            m_pTWChannel = ppTWCH10File->child(uChannelId);

            if(m_pTWChannel->checkState(0)==Qt::Checked )
            {
                m_pTWSourceName  = new QTableWidgetItem();
                m_pTWChannelName = new QTableWidgetItem();
                m_pTWType = new QTableWidgetItem();
                m_pTWSize = new QTableWidgetItem();

                ui->tableWidget->insertRow(nTableRow++);

                nRow = nTableRow-1;

                QColor color =(nRow%2)>0? Qt::white : Qt::lightGray;

                // Source Name
                m_pTWSourceName->setText(sSource);
                m_pTWSourceName->setToolTip(sSource);
                m_pTWSourceName->setBackgroundColor(color);
                ui->tableWidget->setItem(nRow,CONST_CH10_SOURCENAME,m_pTWSourceName);

                // Channel Name
                m_pTWChannelName->setText(sChannelName);
                m_pTWChannelName->setToolTip(sChannelName);
                m_pTWChannelName->setBackgroundColor(color);
                m_pTWChannelName->setTextAlignment(Qt::AlignHCenter);
                ui->tableWidget->setItem(nRow,CONST_CH10_NAME,m_pTWChannelName);

                // Channel Type
                m_pTWType->setText(sDataType);
                m_pTWType->setToolTip(sDataType);
                m_pTWType->setBackgroundColor(color);
                m_pTWType->setTextAlignment(Qt::AlignHCenter);
                ui->tableWidget->setItem(nRow,CONST_CH10_TYPE,m_pTWType);

                // Size
                m_pTWSize->setText(sChannelSize);
                m_pTWSize->setToolTip(sChannelSize);
                m_pTWSize->setBackgroundColor(color);
                m_pTWSize->setTextAlignment(Qt::AlignHCenter);
                ui->tableWidget->setItem(nRow,CONST_CH10_SIZE,m_pTWSize);
            }
            uChannelId = uChannelId+1;
        }
    }

    if( ppTWCurItem->type()>IDD_FILE_ENTRY)
    {
        pTempCh10File = ppTWCurItem->parent();
        pSuStanagFileInfo =GetTreeCH10FileInfo(pTempCh10File->text(CONST_T_SESSION_STRUCT));
    }
    else
    {
        pTempCh10File = ppTWCurItem;
        pSuStanagFileInfo =GetTreeCH10FileInfo(ppTWCurItem->text(CONST_T_SESSION_STRUCT));
    }

    state = pTempCh10File->checkState(0);

    if(state== Qt::Checked || state== Qt::PartiallyChecked)
    {
        stTempFlightInfo = pSuStanagFileInfo->stSuFileInfo.stFlightInfo;

        ui->lvAircraft->setText(QString().asprintf("%s",stTempFlightInfo.uAircraftID).left(AIRCRAFT_ID_SIZE));
        ui->lvAircraft->setToolTip(QString().asprintf("%s",stTempFlightInfo.uAircraftID).left(AIRCRAFT_ID_SIZE));

        ui->lvCode->setText(QString().asprintf("%c",stTempFlightInfo.uCode));
        ui->lvCode->setToolTip(QString().asprintf("%c",stTempFlightInfo.uCode));

        ui->lvPilot->setText(QString().asprintf("%s",stTempFlightInfo.uPilotID).left(PILOT_ID_SIZE));
        ui->lvPilot->setToolTip(QString().asprintf("%s",stTempFlightInfo.uPilotID).left(PILOT_ID_SIZE));

        ui->lvFlight->setText(QString().asprintf("%s",stTempFlightInfo.uFlightID).left(FLIGHT_ID_SIZE));
        ui->lvFlight->setToolTip(QString().asprintf("%s",stTempFlightInfo.uFlightID).left(FLIGHT_ID_SIZE));

        // START DATE
        StartDatation = pSuStanagFileInfo->stSuFileInfo.StartDatation;

        sStartTime = m_pGlobalData->GetDatationtoString(StartDatation);

        ui->lvStartTime->setText(sStartTime);
        ui->lvStartTime->setToolTip(sStartTime);
        // DATE
        ui->lvDate->setText(sStartTime);
        ui->lvDate->setToolTip(sStartTime);
        // END DATE
        EndDatation = pSuStanagFileInfo->stSuFileInfo.EndDatation;

        sEndTime = m_pGlobalData->GetDatationtoString(EndDatation);

        ui->lvEndTime->setText(sEndTime);
        ui->lvEndTime->setToolTip(sEndTime);
    }
    else
    {
        DefaultAircraftInfo();
    }
}

/**********************************************************************************/
/* Method Name : GetChannelSize                                                   */
/* Purpose     : This function is used return size of channel                     */
/* Parameters  : 1. Parameter - pStStanagDrive (input)                            */
/*                  Type - ST_SuStanagDrive  *                                    */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - pChId (input)                                     */
/*                  Type - uint32_t                                               */
/*                  Passed - pass by value                                        */
/* Return Value: uint64_t                                                         */
/*              It returns size of the channel                                    */
/**********************************************************************************/
uint64_t CCh10FileTab::GetChannelSize(ST_SuStanagFileInfo *pSuStanagFileInfo, uint32_t pChId)
{
    ST_SuSpatialIndexInfo lstsuSpatialIndex;
    uint64_t nSize=0;
    LARGE_INTEGER li;
    for(int i=0; i< pSuStanagFileInfo->stSuFileInfo.stSpatialIndexinfo.size(); i++)
    {
        lstsuSpatialIndex = pSuStanagFileInfo->stSuFileInfo.stSpatialIndexinfo.at(i);

        if(lstsuSpatialIndex.uChannel == pChId)
        {
            li.LowPart = lstsuSpatialIndex.uDataSourceSizeLsb;
            li.HighPart = lstsuSpatialIndex.uDataSourceSizeMsb;
            nSize = li.QuadPart;
            break;
        }
    }
    return nSize;
}

/**********************************************************************************/
/* Method Name : SetTaskStatus                                                    */
/* Purpose     : This function is used copy the task control                      */
/*                                                                                */
/* Parameters  : 1. Parameter - pstTaskCtrlRef (input)                            */
/*                  Type - ST_TaskCtrl                                            */
/*                  Passed - pass by reference                                    */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::SetTaskCtrlRef( ST_TaskCtrl  *&pstTaskCtrlRef)
{
    // copy the task table control referance in task tab
    pTaskTableCtrlsRef = pstTaskCtrlRef;
}

/**********************************************************************************/
/* Method Name : ShowExtractionButton                                             */
/* Purpose     : This function is used to display extration button in ch10fileTab */
/*               else hide the extraction button                                  */
/* Parameters  : 1. Parameter - pState (input)                                   */
/*                  Type - int                                                    */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::ShowExtractionButton(int pState)
{
    // check state is not unchecked
    if( pState!=Qt::Unchecked)
    {
        if(pState==Qt::PartiallyChecked ||  pState==3)
        {
            // enable extract archive button
            ui->pbExtractCh10file->setEnabled(true);
        }
        else
        {
            // enable extract archive button
            ui->pbExtractCh10file->setEnabled(false);
        }

        // enable extract ch10 file button
        ui->pbExtractChannel->setEnabled(true);
    }
    else
    {
        // hide all extraction button
        HideExtractionButton();
    }

    if((m_pTWRootNode->childCount()>0) && (ui->treeWidget->currentItem()->type()==IDD_FILE_ENTRY))
    {
        // enable remove archive button
        ui->pbRemoveCh10file->setEnabled(true);
    }
    else
    {
        // enable remove archive button
        ui->pbRemoveCh10file->setEnabled(false);
    }
}

/**********************************************************************************/
/* Method Name : on_RemoveCh10File_clicked                                        */
/* Purpose     : This function is used to remove the selected ch10file            */
/*               from the tree and list                                           */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::on_RemoveCh10File_clicked()
{
    QTreeWidgetItem *pTWItem =ui->treeWidget->currentItem();

    QString sCh10File;
    if( pTWItem->type()==IDD_FILE_ENTRY)
    {

        if(pTWItem!=nullptr)
        {
            sCh10File = pTWItem->text(2);
            RemoveTreeCH10FileInfo(sCh10File);

            delete pTWItem;
            pTWItem=nullptr;

            on_treeWidget_itemClicked(pTWItem, 0);
            DefaultTreeItemSelected();

            emit SigStatus(tr("Removed ")+ "  "+ sCh10File + " Ch10 File");
        }
    }
}

/**********************************************************************************/
/* Method Name : RemoveTreeCH10FileInfo                                           */
/* Purpose     : This function is used to remove the given ch10file from the list */
/*                                                                                */
/* Parameters  : None                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::RemoveTreeCH10FileInfo(QString pCh10file)
{
    ST_TREE_CH10_INFO tempTreeDiskInfo;
    vector<ST_TREE_CH10_INFO> ::iterator iTreeDiskInfo= vstTreeCH10FileInfo.begin();
    for(iTreeDiskInfo; iTreeDiskInfo<=vstTreeCH10FileInfo.end();iTreeDiskInfo++)
    {
        tempTreeDiskInfo = *iTreeDiskInfo;
        if(strcmp(tempTreeDiskInfo.cpCH10FileName,(char*)pCh10file.toStdString().c_str())==0)
        {
            delete tempTreeDiskInfo.pstSuStanagFileInfo;
            tempTreeDiskInfo.pstSuStanagFileInfo = nullptr;

            vstTreeCH10FileInfo.erase(iTreeDiskInfo);

            break;
        }

    }
}


/**********************************************************************************/
/* Method Name : GetTreeStanagInfo                                                */
/* Purpose     : This function is used search diskname in list. If disk name is   */
/*               found, it returns stanag structure else returns null             */
/* Parameters  : 1. Parameter - DiskName (input)                                  */
/*                  Type - QString                                                */
/*                  Passed - pass by Reference                                    */
/* Return Value: ST_TREE_CH10_INFO *                                               */
/*               returns the stanag structure                                     */
/**********************************************************************************/
ST_TREE_CH10_INFO * &CCh10FileTab::GetTreeCH10Info(QString DiskName)
{
    m_pstTreeCh10Info = nullptr;
    for(auto Treedisk : vstTreeCH10FileInfo)
    {
        if(strcmp(Treedisk.cpCH10FileName,(char*)DiskName.toStdString().c_str())==0)
        {
            m_pstTreeCh10Info = new ST_TREE_CH10_INFO(Treedisk);

            break;
        }
    }
    return m_pstTreeCh10Info;
}

/**********************************************************************************/
/* Method Name : on_ExtractChannel_clicked                                        */
/* Purpose     : This function is used to read ch10file tree for each ch10file,   */
/*               fill the details of the selected ch10file and its channels       */
/*               and call onChannelExtraction method for further processing.      */
/* Parameters  : NONE                                                             */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::on_ExtractChannel_clicked()
{
    ST_TREE_CH10_INFO *pstTreeCh10Info = nullptr;
    ST_SuStanagFileInfo *l_StSuStanagFileInfo= nullptr;
    ST_SuExtractChannelParameters* pStExtractChannelParam= nullptr;
    QTreeWidgetItem *pTreeDisk = nullptr;
    QTreeWidgetItem *pTreeRecord = nullptr;
    QTreeWidgetItem *pTreeSession = nullptr;
    QTreeWidgetItem *pTreeChannel = nullptr;
    QTreeWidgetItem *pTWItem= nullptr;

    ST_TREE_CHANNEL_INFO lstTreeChannelInfo;

    Qt::CheckState state;
    QFileInfo fileinfo;
    QString sDirPath;
    QString sTempDrive;
    QString sFullTime="FULL";
    int32_t nChildCount=0;
    uint64_t uMaxStanagSize=0;
    pTWItem=nullptr;

    m_sActualSize="";

    emit SigStatus(tr("Extract Channel is Selected"));

    nChildCount = m_pTWRootNode->childCount();

    for (int nDir=0; nDir<nChildCount; nDir++)
    {
        // get selected cartridge from the list
        pTreeSession = m_pTWRootNode->child(nDir);

        // check the state of cartridge
        state = pTreeSession->checkState(0);

        if(pTreeSession== nullptr)
            continue;

        if(pTreeSession->flags()<0)
            continue;

        if(state == Qt::Unchecked)
            continue;

        ST_Channel_Selection ChannelTypeOnSelection = SetChannelTypeOnSelection(pTreeSession->text(CONST_T_SESSION_STRUCT), pTreeSession);

        sDirPath = QFileDialog::getExistingDirectory(this,"SCTool","",QFileDialog::ShowDirsOnly);

        m_sDestination = sDirPath;
        // check for outfile is empty
        if(sDirPath.isEmpty())
        {
            return;
        }

        // get cartridge name
        m_sPhysicalDrive =  pTreeSession->text(CONST_T_SESSION_STRUCT);

        sTempDrive = pTreeSession->text(CONST_T_SESSION_STRUCT);

        // get stanag structure info based on drive name
        l_StSuStanagFileInfo = GetTreeCH10FileInfo(m_sPhysicalDrive);

        QString sSessionName;
        sSessionName = pTreeSession->text(0);

        pstTreeCh10Info = GetTreeCH10Info(m_sPhysicalDrive);

        // get maximum size of session file
        uMaxStanagSize = m_pGlobalData->GetCH10Size(pstTreeCh10Info);

        // get size in text format
        m_sTotalSize = m_pGlobalData->GetDataSize(uMaxStanagSize);

        m_sStatus= tr("In Progress");

        emit SigStatus(m_sPhysicalDrive + tr("  :  ")+ m_sDestination+ tr(" Output file is Selected"));

        m_sType = "-----";

        // create pStExtractFileParameters object
        pStExtractChannelParam = new (std::nothrow) ST_SuExtractChannelParameters;

        if(pStExtractChannelParam == nullptr)
        {
            emit SigStatus("ERROR::Can't Allocate Memory");
            emit SigStatus(m_sPhysicalDrive + tr("  :  ")+ m_sDestination + tr(" Extract Channel is Aborted"));
            return;
        }

        memset(pStExtractChannelParam,0,sizeof(ST_SuExtractChannelParameters));
        // create memory for source file
        pStExtractChannelParam->pSourceFileName = new (std::nothrow) char[m_sPhysicalDrive.length()+1];

        if(pStExtractChannelParam->pSourceFileName == nullptr)
        {
            emit SigStatus("ERROR::Can't Allocate Memory");
            emit SigStatus(m_sPhysicalDrive + tr("  :  ")+ m_sDestination + tr(" Extract Channel is Aborted"));
            return;
        }

        strcpy(pStExtractChannelParam->pSourceFileName,(char*)m_sPhysicalDrive.toStdString().c_str());

        pStExtractChannelParam->iNoofChSelected = 0;

        uint8_t nMaxCh=pTreeSession->childCount();

        vector<ST_TREE_CHANNEL_INFO> vstTreeChannelInfo;

        vstTreeChannelInfo.reserve(nMaxCh);

        for(int ch=0; ch< nMaxCh; ch++)
        {
            pTreeChannel = pTreeSession->child(ch);

            if(pTreeChannel->checkState(0)==Qt::Checked)
            {
                memset(&lstTreeChannelInfo,0 ,sizeof(lstTreeChannelInfo));

                lstTreeChannelInfo = pstTreeCh10Info->stTreeChannelInfo.at(ch);

                pStExtractChannelParam->ichannelList[pStExtractChannelParam->iNoofChSelected] =lstTreeChannelInfo.uChID;

                vstTreeChannelInfo.push_back(lstTreeChannelInfo);
                pStExtractChannelParam->iNoofChSelected++;
            }
        }

        memcpy(&pStExtractChannelParam->stStartDatation,
               &pstTreeCh10Info->stTimeInterval.StartDatation,sizeof(STDatation));

        memcpy(&pStExtractChannelParam->stEndDatation,
               &pstTreeCh10Info->stTimeInterval.EndDatation,sizeof (STDatation));

        pStExtractChannelParam->bAbort               = false;
        pStExtractChannelParam->bExtractionCompleted = false;
        pStExtractChannelParam->uiProgressbarval     = 0;

        // call full ch10 file method
        OnChannelExtraction(m_sPhysicalDrive, m_sDestination, m_sType,m_sTotalSize,  m_sStatus,pStExtractChannelParam,pstTreeCh10Info->pstSuStanagFileInfo,vstTreeChannelInfo);
    }
}

/**********************************************************************************/
/* Method Name : OnChannelExtraction                                              */
/* Purpose     : This function is used create task entry in task table and        */
/*               create the decode object for downloading channel data. Signal is */
/*               created to update progessbar, status, Abort button.              */
/* Parameters  : 1. Parameter - sSource (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               2. Parameter - sDestination (input)                              */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               3. Parameter - sType (input)                                     */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               4. Parameter - sTotalSize (input)                                */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               5. Parameter - sStatus (input)                                   */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               6. Parameter - pStExtractChannelParam (input)                    */
/*                  Type - ST_SuExtractChannelParameters *                        */
/*                  Passed - pass by reference                                    */
/*               7. Parameter - pstSuStanagFileInfo (input)                       */
/*                  Type - ST_SuStanagFileInfo *                                  */
/*                  Passed - pass by reference                                    */
/*               8. Parameter - pvstTreeChannelInfo (input)                       */
/*                  Type - vector<ST_TREE_CHANNEL_INFO>                           */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::OnChannelExtraction(QString sSource,
                                       QString sDestination,
                                       QString sType,
                                       QString sTotalSize,
                                       QString sStatus,
                                       ST_SuExtractChannelParameters *pStExtractChannelParam,
                                       ST_SuStanagFileInfo *pstSuStanagFileInfo,
                                       vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo)
{
    emit SigCreateTask(sSource,sDestination,sType, sTotalSize,sStatus);

    CDecode *pDecode = nullptr;

    // create decode object
    pDecode= new CDecode(pTaskTableCtrlsRef,pstSuStanagFileInfo,pStExtractChannelParam,sDestination,pvstTreeChannelInfo);

    // append decode object to list
    ObjDecodelist.append(pDecode);
}

/**********************************************************************************/
/* Method Name : SetTimeInterval                                                  */
/* Purpose     : This function is used set start and end time interval for the    */
/*               given session of directory                                       */
/* Parameters  : 1. Parameter - pSessionName (input)                              */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*             : 2. Parameter - pstTreeCH10Info (input)                           */
/*                  Type - ST_TREE_CH10_INFO                                      */
/*                  Passed - pass by reference                                    */
/* Return Value: void                                                             */
/**********************************************************************************/
void CCh10FileTab::SetTimeInterval(QString pSessionName,
                                   ST_TREE_CH10_INFO *&pstTreeCH10Info)
{
    int i=0;

    for(auto Treedisk : vstTreeCH10FileInfo)
    {
        if(strcmp(Treedisk.cpCH10FileName,(char*)pSessionName.toStdString().c_str())==0)
        {

            memcpy(&vstTreeCH10FileInfo.at(i).stTimeInterval,
                   &pstTreeCH10Info->stTimeInterval,
                   sizeof(pstTreeCH10Info->stTimeInterval));

            strcpy_s(vstTreeCH10FileInfo.at(i).cpTimeDuration,pstTreeCH10Info->cpTimeDuration);
            break;
        }
        i++;
    }
}

ST_Channel_Selection CCh10FileTab::SetChannelTypeOnSelection(QString DiskName, QTreeWidgetItem *pTreeSession)
{
    ST_Channel_Selection ST_Channel_Selection;
    //sets all flag to false
    memset(&ST_Channel_Selection,0,sizeof(ST_Channel_Selection));

    ST_TREE_CHANNEL_INFO lstTreeChannelInfo;

    int nMaxCh = pTreeSession->childCount();

    for(int ch = 0; ch < nMaxCh; ch++)  //iterates through channels
    {
        QTreeWidgetItem * pTreeChannel = pTreeSession->child(ch);
        if(pTreeChannel->checkState(0)==Qt::Checked)
        {
            lstTreeChannelInfo = GetTreeCH10Info(DiskName)->stTreeChannelInfo.at(ch);

            if(pTreeChannel->text(0) == lstTreeChannelInfo.stTmatsChInfo.szDataSourceID)
            {
                QString sChannelType = lstTreeChannelInfo.stTmatsChInfo.szChannelDataType;

                if(strcmp(sChannelType.toStdString().c_str(),IDC_MIL155B)==0 && ST_Channel_Selection.b1553B == false)
                    ST_Channel_Selection.b1553B = true;
                else if(strcmp(sChannelType.toStdString().c_str(),IDC_RS422)==0 && ST_Channel_Selection.bUART == false)
                    ST_Channel_Selection.bUART = true;
                else if(strcmp(sChannelType.toStdString().c_str(),IDC_PCM_FMT)==0 && ST_Channel_Selection.bPCM == false)
                    ST_Channel_Selection.bPCM = true;
                else if(strcmp(sChannelType.toStdString().c_str(),IDC_MESSAGE_ID)==0 && ST_Channel_Selection.bMsg == false)
                    ST_Channel_Selection.bMsg = true;
                else if(strcmp(sChannelType.toStdString().c_str(),IDC_ETHERNET)==0 && ST_Channel_Selection.bEthernet == false)
                    ST_Channel_Selection.bEthernet = true;
                else if(strcmp(sChannelType.toStdString().c_str(),IDC_ARINC_ID)==0 && ST_Channel_Selection.bArinc == false)
                    ST_Channel_Selection.bArinc = true;
            }
        }
    }
    return ST_Channel_Selection;
}
