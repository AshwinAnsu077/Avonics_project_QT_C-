/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CChannelExtraction                                               */
/*                                                                                */
/* Description : This class is used for the channelwise extraction of data        */
/*               (Complete/Partial) from Cartridge, Archive, Ch10 Tab             */
/**********************************************************************************/

#include "ChannelExtraction.h"
#include "QFileInfo"
//#include "i106_time.h"
//#include "CartridgeTab.h"

/**********************************************************************************/
/* Method Name : CChannelExtraction                                               */
/* Purpose     : This function is used to initialize channel extraction variables */
/* Parameters  : NIL                                                              */
/* Return Value: NIL                                                              */
/**********************************************************************************/
CChannelExtraction::CChannelExtraction()
{
    g_ulProcCount = 0;
    m_pGlobalData = CGlobalData::Instance();
    m_pStatusTab  = CStatusTab::Instance();

    // initialize the connect method
    connect(this,SIGNAL(SigStatus(QString)),m_pStatusTab,SLOT(AddStatus(QString)));
}

/**********************************************************************************/
/* Method Name : InitializeCh10                                                   */
/* Purpose     : This function is used to initialize the channel data by creating */
/*               output file for selected channels, file handle,ioport for each   */
/*               channel                                                          */
/*               Initialize Thread parameters                                     */
/*               set the thread affinity                                          */
/*               output file is created and ioport is  set for each file.         */
/*               Readch10 by passing the input channel parameter and stanag file  */
/*               Invoke write thread of writing the channel output data           */
/* Parameters  : 1. Parameter - pSustanagFileInfo (input)                         */
/*                  Type - ST_SuStanagFileInfo*                                   */
/*                  Passed - pass by reference                                    */
/*               2. Parameter - pstsuExtractChparam (input)                       */
/*                  Type - ST_SuExtractChannelParameters *                        */
/*                  Passed - pass by reference                                    */
/*               3. Parameter - pcDirPath (input)                                 */
/*                  Type - QString                                                */
/*                  Passed - pass by value                                        */
/*               4. Parameter - pvstTreeChannelInfo (input)                       */
/*                  Type - vector<ST_TREE_CHANNEL_INFO>                           */
/*                  Passed - pass by value                                        */
/* Return Value: void                                                             */
/**********************************************************************************/
void CChannelExtraction::InitializeCh10(ST_SuStanagFileInfo *pSustanagFileInfo,
                                        ST_SuExtractChannelParameters *pstsuExtractChparam,
                                        QString pcDirPath,
                                        vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo)
{
    char carMsg[MAX_PATH];
    uint16_t uDir;
    uint16_t uSession;
    int16_t nLength;

    QFileInfo fileinfo;
    QString sChDataType;
    QString ChDataType;
    QString sFlightfolder;
    QString sSessionfolder;
    QString sDate;
    QString sAircraft;
    QString sFlight;
    STReturn rc;
    DWORD lThreadId;
    QString lDestinationPath;
    QString sChName;
    HANDLE WriteHandle = nullptr;

    lDestinationPath = pcDirPath;

    m_pstsuExtractChparam = pstsuExtractChparam;
    m_stThreadStatus = nullptr;

    nMaxCh = m_pstsuExtractChparam->iNoofChSelected;


    m_pChannelName = new (std::nothrow)char*[nMaxCh];

    if (m_pChannelName == nullptr)
    {
        sprintf(carMsg,"ERROR::Can't Allocate Memory");
        emit SigStatus(carMsg);
        ReleaseMemory(this);
        m_pstsuExtractChparam->bAbort =true;
        m_pstsuExtractChparam->bWriteExtractionCompleted = true;
        return;
    }

    uDir = m_pstsuExtractChparam->iDirBlockNo;
    uSession = m_pstsuExtractChparam->iRecordNo;

    fileinfo.setFile((char*)m_pstsuExtractChparam->pSourceFileName);

    sAircraft = QString().asprintf("%s",pSustanagFileInfo->stSuFileInfo.stFlightInfo.uAircraftID).left(AIRCRAFT_ID_SIZE);
    sFlight = QString().asprintf("%s",pSustanagFileInfo->stSuFileInfo.stFlightInfo.uFlightID).left(FLIGHT_ID_SIZE);
    sFlightfolder = QString().asprintf("%s\\%s_%s",lDestinationPath.toStdString().c_str(),
                                       (char*)sAircraft.toStdString().c_str(),
                                       (char*)sFlight.toStdString().c_str());

    CreateDirectoryA(sFlightfolder.toStdString().c_str(), nullptr);

    sDate = QString().asprintf("%03d.%02d-%02d-%02d.%03d",pSustanagFileInfo->stSuFileInfo.StartDatation.DayOfYear,
                               pSustanagFileInfo->stSuFileInfo.StartDatation.Hour,
                               pSustanagFileInfo->stSuFileInfo.StartDatation.Minute,
                               pSustanagFileInfo->stSuFileInfo.StartDatation.Second,
                               pSustanagFileInfo->stSuFileInfo.StartDatation.MilliSecond);
    sDate.replace(" ","_");

    sDate.replace("/","-");
    sDate.replace(":","-");
    sSessionfolder = QString().asprintf("%s\\%s_%s",(char*)sFlightfolder.toStdString().c_str(),
                                        (char*)fileinfo.completeBaseName().toStdString().c_str(),
                                        sDate.toStdString().c_str());

    CreateDirectoryA(sSessionfolder.toStdString().c_str(), nullptr);

    // get channel name for the selected channels
    for(int nCh=0 ; nCh<(nMaxCh); nCh++)
    {
        sChDataType = pvstTreeChannelInfo.at(nCh).stTmatsChInfo.szChannelDataType;
        // check for video
        if(strcmp(sChDataType.toStdString().c_str(),IDC_VIDEO)==0)
        {
            ChDataType = "ts";
        }
        else
        {
            ChDataType = "bin";
        }

        sChName = QString().sprintf("%s\\%s_%d.%s",  sSessionfolder.toStdString().c_str(),
                                    //         (char*)fileinfo.baseName().toStdString().c_str(),
                                    pvstTreeChannelInfo.at(nCh).carChannelName,
                                    m_pstsuExtractChparam->ichannelList[nCh],
                                    ChDataType.toStdString().c_str());

        nLength = sChName.length();

        m_pChannelName[nCh] = new (std::nothrow)char[nLength+1];

        if (m_pChannelName[nCh] == nullptr)
        {
            sprintf(carMsg,"ERROR::Can't Allocate Memory");
            emit SigStatus(carMsg);
            ReleaseMemory(this);
            m_pstsuExtractChparam->bAbort =true;
            m_pstsuExtractChparam->bWriteExtractionCompleted = true;
            return;
        }

        strcpy(m_pChannelName[nCh],sChName.toStdString().c_str());
        m_pChannelName[nCh][nLength]='\0';
    }

    for(int nCh=(nMaxCh) ; nCh<nMaxCh; nCh++)
    {
        nLength = sChName.length();

        m_pChannelName[nCh] = new (std::nothrow)char[nLength+1];

        if (m_pChannelName[nCh] == nullptr)
        {
            sprintf(carMsg,"ERROR::Can't Allocate Memory");
            emit SigStatus(carMsg);
            ReleaseMemory(this);
            m_pstsuExtractChparam->bAbort =true;
            m_pstsuExtractChparam->bWriteExtractionCompleted = true;
            return;
        }

        strcpy(m_pChannelName[nCh],sChName.toStdString().c_str());
        m_pChannelName[nCh][nLength]='\0';
    }
    // initialize write data
    nWriteThreadTerminate = 0;

    m_pstsuExtractChparam->BufferSize      =   CONST_4MB;
    m_pstsuExtractChparam->ReadQSize       =   12;
    m_pstsuExtractChparam->NoOfReadThread  =   2;
    m_pstsuExtractChparam->NoOfWriteThread =   2;
    m_pstsuExtractChparam->WriteQSize      =   12;

    // initialize readch10 by passing channel parameter and stanagfile info
    rc = ReadCh10(m_pstsuExtractChparam, pSustanagFileInfo);

    if(rc.bCode !=K_RETURN_CODE_SUCCESSFUL)
    {
        QString sErrorMsg( rc.carrLog->c_str());
        QStringList list = sErrorMsg.split("\n\r");
        QString sErrMsg;

        for(auto msg :list)
        {
            msg.lastIndexOf('\n')!=-1? msg=msg.left(msg.lastIndexOf('\n')): msg;
            msg =msg.trimmed();
            if(msg.length()>0)
            {
                sprintf(carMsg,"ERROR::%s:%s",m_pstsuExtractChparam->pSourceFileName,(char*)msg.toStdString().c_str());
                emit SigStatus(carMsg);
            }
        }

        ReleaseMemory(this);
        m_pstsuExtractChparam->bAbort =true;
        m_pstsuExtractChparam->bWriteExtractionCompleted = true;
        return;
    }
    // initialize mutex for writing
    WriteMutex = CreateMutex(NULL,false,NULL);
    //mFileSize = new LARGE_INTEGER[nMaxCh];
    for(int nCh=0 ; nCh<nMaxCh; nCh++)
    {
        WriteHandle = CreateFileA(m_pChannelName[nCh],GENERIC_READ|GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, 0);

        // check write handle is invalid to log write error
        if (INVALID_HANDLE_VALUE == WriteHandle)
        {
            sprintf(carMsg,"ERROR::%s:Invalid Handle",m_pstsuExtractChparam->pSourceFileName);
            emit SigStatus(carMsg);
            ReleaseMemory(this);
            m_pstsuExtractChparam->bAbort =true;
            m_pstsuExtractChparam->bWriteExtractionCompleted = true;
            return;
        }
        //mFileSize[nCh].QuadPart = 0;
        CloseHandle(WriteHandle);
    }

    m_stThreadStatus = new ST_SuThreadStatus[m_pstsuExtractChparam->NoOfWriteThread];
    if(m_stThreadStatus == nullptr)
    {
        sprintf(carMsg,"ERROR::Can't Allocate Memory");
        emit SigStatus(carMsg);
        ReleaseMemory(this);
        m_pstsuExtractChparam->bAbort =true;
        m_pstsuExtractChparam->bWriteExtractionCompleted = true;
        return;
    }

    int ith = 0;

    // for the given NoOfWriteThread create thread for writedata
    for(int nThread=0; nThread< m_pstsuExtractChparam->NoOfWriteThread; nThread++)
    {
        CreateThread(NULL, 0,CChannelExtraction::WriteData ,this, 0, &lThreadId);
        m_stThreadStatus[ith].nThreadId = lThreadId;
        m_stThreadStatus[ith].bStatus = false;
        ith++;
    }
    nWriteThreadTerminate = lThreadId;
}

/**********************************************************************************/
/* Method Name : WriteData                                                        */
/* Purpose     : This function is used write the select channel data to channel   */
/*               file till flag is set completed or aborted.                      */
/*               Release memory once channel data is downloading is completed     */
/* Parameters  : 1. Parameter - lpParam (input)                                   */
/*                  Type - LPVOID                                                 */
/*                  Passed - pass by reference                                    */
/* Return Value: DWORD                                                            */
/**********************************************************************************/
DWORD WINAPI CChannelExtraction::WriteData(LPVOID lpParam)
{
    char carMsg[MAX_PATH];
    LARGE_INTEGER   Offset;
    OVERLAPPED      *pCompletedOvrp;
    ULONG_PTR        ulCompletionKey;
    DWORD           dwBytesTransferred  = 0;
    DWORD           Node                = 0;
    HANDLE          *WriteHandle         = nullptr;
    HANDLE          *hCompletionPort     = nullptr;
    HANDLE          hThread             = nullptr;
    BOOL            bWirte              = FALSE;
    int32_t         nThreadNo           = 0;
    int64_t m_nChIndex;

    // initialize offset
    Offset.QuadPart         = 0;
    // --1.0
    CChannelExtraction *pChExtraction = reinterpret_cast<CChannelExtraction*>(lpParam);

    if(pChExtraction->m_pstsuExtractChparam->bAbort)
    {
        goto ReleaseMemory;
    }

    // --2.0
    // assing threadno  with thread number of thread parameter
    nThreadNo = pChExtraction->m_pstsuExtractChparam->Threadno;

    // increment the thread no of thread parameter
    pChExtraction->m_pstsuExtractChparam->Threadno++;

    // get the handle of current thread
    hThread=GetCurrentThread();

    // set group affinity with given group and process number
    if(pChExtraction->m_pstsuExtractChparam->GrpAffinity != nullptr && (! pChExtraction->m_pstsuExtractChparam->bAbort))
    {
        SetProcGroupMask(pChExtraction->m_pstsuExtractChparam->GrpAffinity[nThreadNo].wGroupNum,
                         pChExtraction->m_pstsuExtractChparam->GrpAffinity[nThreadNo].dwProcNum,
                         &pChExtraction->m_pstsuExtractChparam->GrpAffinity[nThreadNo].GroupAffinity);
    }
    else
    {
        pChExtraction->m_pstsuExtractChparam->bAbort = true;
        goto ReleaseMemory;
    }

    // set group affinity with current thread and it status is zero log error
    if (SetThreadGroupAndProcAffinity(hThread, &pChExtraction->m_pstsuExtractChparam->GrpAffinity[nThreadNo].GroupAffinity, nullptr,lpParam) == FALSE)
    {
        sprintf(carMsg,"Error::%s: setting affinity mask in thread %u",pChExtraction->m_pstsuExtractChparam->pSourceFileName, nThreadNo);
        pChExtraction->SigStatus(carMsg);
    }

    // --3.0
    // create the destination file with temp file name for writing
    WriteHandle = new (std::nothrow)HANDLE[pChExtraction->nMaxCh];
    hCompletionPort = new (std::nothrow)HANDLE[pChExtraction->nMaxCh];

    if (WriteHandle == nullptr ||hCompletionPort == nullptr)
    {
        sprintf(carMsg,"ERROR::Can't Allocate Memory");
        pChExtraction->SigStatus(carMsg);
        pChExtraction->m_pstsuExtractChparam->bAbort =true;
        goto ReleaseMemory;
    }

    for(int nCh=0 ; nCh<pChExtraction->nMaxCh; nCh++)
    {
        WriteHandle[nCh]     = nullptr;
        hCompletionPort[nCh] = nullptr;
    }

    for(int nCh=0 ; nCh<pChExtraction->nMaxCh; nCh++)
    {
        if(pChExtraction->m_pChannelName[nCh] != nullptr && (! pChExtraction->m_pstsuExtractChparam->bAbort))
        {
            WriteHandle[nCh]     = nullptr;
            hCompletionPort[nCh] = nullptr;

            WriteHandle[nCh] = CreateFileA(pChExtraction->m_pChannelName[nCh],
                                           GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                           OPEN_EXISTING, FILE_FLAG_OVERLAPPED, 0);

            // check write handle is invalid to log write error
            if (INVALID_HANDLE_VALUE == WriteHandle[nCh])
            {
                sprintf(carMsg,"ERROR::%s:Invalid Handle",pChExtraction->m_pstsuExtractChparam->pSourceFileName);
                pChExtraction->SigStatus(carMsg);
                pChExtraction->m_pstsuExtractChparam->bAbort = true;
                goto ReleaseMemory;
            }

            hCompletionPort[nCh] = CreateIoCompletionPort(WriteHandle[nCh], hCompletionPort[nCh], 0, 1);
            // check io completionport is null to log error
            if (nullptr == hCompletionPort[nCh])
            {
                sprintf(carMsg,"ERROR::%s:Invalid Handle",pChExtraction->m_pstsuExtractChparam->pSourceFileName);
                pChExtraction->SigStatus(carMsg);
                pChExtraction->m_pstsuExtractChparam->bAbort = true;
                goto ReleaseMemory;
            }
        }
        else
        {
            sprintf(carMsg,"ERROR::%s:Invalid Handle",pChExtraction->m_pstsuExtractChparam->pSourceFileName);
            pChExtraction->SigStatus(carMsg);
            pChExtraction->m_pstsuExtractChparam->bAbort = true;
            goto ReleaseMemory;
        }
    }

    while(TRUE)
    {
        // wait for the sigle object for writing
        WaitForSingleObject(pChExtraction->WriteMutex,INFINITE);

        // --5.0
        // check readqueue of thread parameter is not empty
        if((pChExtraction->m_pstsuExtractChparam->WriteQueue.GetCount() > 0) &&
                (!pChExtraction->m_pstsuExtractChparam->WriteQueue.IsEmpty()))
        {
            OVERLAPPED *pReadyOverlapped=nullptr;

            // get the overlapped node of writing
            pReadyOverlapped = pChExtraction->m_pstsuExtractChparam->WriteQueue.Remove();

            // get the address of current node
            Node = (DWORD)(pReadyOverlapped - &pChExtraction->m_pstsuExtractChparam->WriteNode[0]);

            // check buffersize of readbuf of thread parameter is greater then zero
            if(pChExtraction->m_pstsuExtractChparam->stCH_Buffer.BufferSize[Node] > 0)
            {
                // write data with given buffer size of given node
                if(pChExtraction->SelChannel(pChExtraction->m_pstsuExtractChparam->stCH_Buffer.Ch_ID[Node],&m_nChIndex))
                {
                    // check write handle is invalid to log write error
                    if (INVALID_HANDLE_VALUE == WriteHandle[m_nChIndex])
                    {
                        sprintf(carMsg,"ERROR::%s:Invalid Handle",pChExtraction->m_pChannelName[m_nChIndex]);
                        pChExtraction->SigStatus(carMsg);
                        pChExtraction->m_pstsuExtractChparam->bAbort =true;
                        break;
                    }

                    bWirte=WriteFile(WriteHandle[m_nChIndex], pChExtraction->m_pstsuExtractChparam->stCH_Buffer.Buffers[Node],
                                     pChExtraction->m_pstsuExtractChparam->stCH_Buffer.BufferSize[Node], nullptr, &pChExtraction->m_pstsuExtractChparam->WriteNode[Node]);

                    // check for write status and last error not equal to io pending error
                    if (!bWirte && GetLastError() != ERROR_IO_PENDING)
                    {
                        sprintf(carMsg,"ERROR::%s:Write error on Node %ld with error code: %ld",pChExtraction->m_pstsuExtractChparam->pSourceFileName, Node, GetLastError());
                        pChExtraction->SigStatus(carMsg);
                        pChExtraction->m_pstsuExtractChparam->bAbort =true;
                        break;
                    }
                }
            }
            else
            {
                pChExtraction->m_pstsuExtractChparam->stCH_Buffer.BufferSize[Node]   = 0;
                pChExtraction->m_pstsuExtractChparam->WriteEmptyQueue.Add(&pChExtraction->m_pstsuExtractChparam->WriteNode[Node]);
            }
        }

        // --6.0
        // get write queue of current node write operation status not equal to zero to update create the new node in read queue of thread parameter
        for(int nCh=0 ; nCh<pChExtraction->nMaxCh; nCh++)
        {
            if (GetQueuedCompletionStatus(hCompletionPort[nCh], &dwBytesTransferred, &ulCompletionKey, &pCompletedOvrp, 0) != 0)
            {
                // get write node adress
                Node = (DWORD)(pCompletedOvrp - &pChExtraction->m_pstsuExtractChparam->WriteNode[0]);

                // reset the read buffer size to zero
                pChExtraction->m_pstsuExtractChparam->stCH_Buffer.BufferSize[Node]   = 0;

                memset(&pChExtraction->m_pstsuExtractChparam->WriteNode[Node],0,sizeof(OVERLAPPED));
                // create the new node of read queue of thread parameter
                pChExtraction->m_pstsuExtractChparam->WriteEmptyQueue.Add(&pChExtraction->m_pstsuExtractChparam->WriteNode[Node]);

            }
            else
            {
                // get last error word
                DWORD err = GetLastError();

                // check error word is not equal to wait timeout to log write error
                if (err != WAIT_TIMEOUT)
                {
                    sprintf(carMsg,"ERROR::%s:Write error during overlapped IO operation (error code: %ld)",pChExtraction->m_pstsuExtractChparam->pSourceFileName, err);
                    pChExtraction->SigStatus(carMsg);
                    pChExtraction->m_pstsuExtractChparam->bAbort =true;
                    break;
                }
            }
        }

        // release writemutex
        ReleaseMutex(pChExtraction->WriteMutex);

        // --8.0
        // check read queue is empty and read end flag is set to true or abort is set to true to stop writing
        if(pChExtraction->m_pstsuExtractChparam->bProcessCompleted)
        {
            break;
        }
        if(pChExtraction->m_pstsuExtractChparam->bAbort == true)
        {
            CancelIoEx(WriteHandle,nullptr);
            break;
        }
    }

    goto ReleaseMemory;
ReleaseMemory:
    {
        // check write handle is not null
        if(WriteHandle!= nullptr)
        {
            for(int nCh=0 ; nCh<pChExtraction->nMaxCh; nCh++)
            {
                if(WriteHandle[nCh] != nullptr)
                {
                    CloseHandle(WriteHandle[nCh]);
                }
                else
                {
                    break;
                }
            }

            delete [] WriteHandle;
            WriteHandle = nullptr;
        }

        if(hCompletionPort!= nullptr)
        {
            delete [] hCompletionPort;
            hCompletionPort = nullptr;
        }

        pCompletedOvrp = nullptr;

        for(int i=0; i<(pChExtraction->m_pstsuExtractChparam->NoOfWriteThread); i++)
        {
            if(pChExtraction->m_stThreadStatus[i].nThreadId == GetCurrentThreadId())
            {
                pChExtraction->m_stThreadStatus[i].bStatus = true;
                break;
            }
        }

        // check of last instance of write thread
        if(pChExtraction->nWriteThreadTerminate == GetCurrentThreadId())
        {
            bool_t l_Flag = false;
            while(!l_Flag)
            {
                l_Flag = true;
                for(int i=0; i<(pChExtraction->m_pstsuExtractChparam->NoOfWriteThread); i++)
                {
                    if(pChExtraction->m_stThreadStatus[i].bStatus == false)
                    {
                        l_Flag = false;
                        Sleep(5);
                        break;
                    }
                }
            }
            // --10.0
            // check writemutex of thread parameter is not null
            if(pChExtraction->WriteMutex != nullptr)
            {
                CloseHandle(pChExtraction->WriteMutex);
                pChExtraction->WriteMutex = nullptr;
            }

            // release memory
            ReleaseMemory(pChExtraction);
            pChExtraction->m_pstsuExtractChparam->bWriteExtractionCompleted = true;
        }
    }
    return 1;
}

/**********************************************************************************/
/* Method Name : SelChannel                                                       */
/* Purpose     : This function is used to return true when given channel number is*/
/*               available in the channel list and also return index of channel   */
/*               w.r.t to channel list else returns false                         */
/* Parameters  : 1. Parameter - pnChNo (input)                                    */
/*                  Type - const int64_t                                          */
/*                  Passed - pass by value                                        */
/*               2. Parameter - pchIndex (input)                                  */
/*                  Type - int64_t *                                              */
/*                  Passed - pass by reference                                    */
/* Return Value: bool                                                             */
/**********************************************************************************/
bool CChannelExtraction::SelChannel(const int64_t pnChNo,int64_t *pchIndex)
{
    bool  bflag  = false;

    for(int64_t nIndex=0 ; nIndex < m_pstsuExtractChparam->iNoofChSelected; nIndex++)
    {
        if(pnChNo == m_pstsuExtractChparam->ichannelList[nIndex])
        {
            *pchIndex = nIndex;

            bflag=true;

            break;
        }
    }
    return bflag;
}

/**********************************************************************************/
/* Method Name : ReleaseMemory                                                    */
/* Purpose     : This function is used to release memory                          */
/* Parameters  : 1. Parameter - lpParam (input)                                   */
/*                  Type - LPVOID                                                 */
/*                  Passed - pass by reference                                    */
/* Return Value: void                                                             */
/**********************************************************************************/
void CChannelExtraction::ReleaseMemory(LPVOID lpParam)
{
    CChannelExtraction *pChExtraction = nullptr;
    pChExtraction = reinterpret_cast<CChannelExtraction*>(lpParam);

    /*if(pChExtraction->m_phWrite!= nullptr)
    {
        delete [] pChExtraction->m_phWrite;
        pChExtraction->m_phWrite = nullptr;
    }

    if(pChExtraction->m_phIOPort!= nullptr)
    {
        delete [] pChExtraction->m_phIOPort;
        pChExtraction->m_phIOPort = nullptr;
    }

    if(pChExtraction->m_pDataBuf!= nullptr)
    {
        delete [] pChExtraction->m_pDataBuf;
        pChExtraction->m_pDataBuf = nullptr;
    }
    if(pChExtraction->pstThreadParam != nullptr)
    {
        delete pChExtraction->pstThreadParam;
        pChExtraction->pstThreadParam = nullptr;
    }*/

    if(pChExtraction->m_pChannelName!= nullptr)
    {
        for(int nItem=0 ; nItem< pChExtraction->nMaxCh; nItem++)
        {
            if(pChExtraction->m_pChannelName[nItem]!= nullptr)
            {
                delete [] pChExtraction->m_pChannelName[nItem];
            }
            else
            {
                break;
            }
        }
        delete [] pChExtraction->m_pChannelName;
        pChExtraction->m_pChannelName= nullptr;
    }

    if(pChExtraction->m_stThreadStatus != nullptr)
    {
        delete [] pChExtraction->m_stThreadStatus;
        pChExtraction->m_stThreadStatus = nullptr;
    }
    /*if(pChExtraction->m_pstsuExtractChparam->pSourceFileName!=nullptr)
    {
        delete [] (char*)pChExtraction->m_pstsuExtractChparam->pSourceFileName;
        pChExtraction->m_pstsuExtractChparam->pSourceFileName = nullptr;
    }

    if(pChExtraction->mFileSize != nullptr)
    {
        delete pChExtraction->mFileSize;
        pChExtraction->mFileSize = nullptr;
    }*/


}


/**********************************************************************************/
/* Method Name : SetProcGroupMask                                                 */
/* Purpose     : This function is used to update groupaffinity with the given     */
/*               group and mask for the given process                             */
/* Parameters  : 1. Parameter - wGroupNum (input)                                 */
/*                  Type - WORD                                                   */
/*                  Passed - pass by value                                        */
/*               2. Parameter - dwProcNum (input)                                 */
/*                  Type - DWORD                                                  */
/*                  Passed - pass by value                                        */
/*               3. Parameter - pGroupAffinity (input)                            */
/*                  Type - GROUP_AFFINITY                                         */
/*                  Passed - pass by reference                                    */
/* Return Value: VOID                                                             */
/**********************************************************************************/
VOID CChannelExtraction::SetProcGroupMask(WORD wGroupNum,
                                          DWORD dwProcNum,
                                          GROUP_AFFINITY *pGroupAffinity)
{
    //must zero this structure first, otherwise it fails to set affinity
    memset(pGroupAffinity, 0, sizeof(GROUP_AFFINITY));

    pGroupAffinity->Group = (USHORT)wGroupNum; // assign active group number
    pGroupAffinity->Mask  = (KAFFINITY)(1<<dwProcNum); // mask the active process number
}


/**********************************************************************************/
/* Method Name : SetThreadGroupAndProcAffinity                                    */
/* Purpose     : This function is used to load kernel32 dll get the address of    */
/*               set group thread affinity pointer.                               */
/*               if  group thread affinity pointer is not null it set thread      */
/*               group affinity else it mask thread group affinity                */
/* Parameters  : 1. Parameter - hThread (input)                                   */
/*                  Type - HANDLE                                                 */
/*                  Passed - pass by value                                        */
/*               2. Parameter - pGroupAffinity (input)                            */
/*                  Type - GROUP_AFFINITY *                                       */
/*                  Passed - pass by reference                                    */
/*               3. Parameter - pPreviousGroupAffinity (input)                    */
/*                  Type - PGROUP_AFFINITY                                        */
/*                  Passed - pass by reference                                    */
/*               4. Parameter - cookie (input)                                    */
/*                  Type - LPVOID                                                 */
/*                  Passed - pass by reference                                    */
/* Return Value: BOOL                                                             */
/**********************************************************************************/
BOOL CChannelExtraction::SetThreadGroupAndProcAffinity(HANDLE hThread,
                                                       const GROUP_AFFINITY *pGroupAffinity,
                                                       PGROUP_AFFINITY pPreviousGroupAffinity,
                                                       LPVOID cookie)
{
    char l_temp[MAX_PATH];
    HMODULE                       kernel32;
    PFN_SET_THREAD_GROUP_AFFINITY SetThreadGroupAffinity;
    DWORD_PTR                     dwpPrevMask;
    DWORD                         dwStatus;

    CChannelExtraction *pChExtraction = nullptr;
    pChExtraction = (CChannelExtraction*)cookie;

    //load kernel32.dll
    kernel32 = LoadLibraryExW(L"kernel32.dll", nullptr, 0);

    if (kernel32 == nullptr)
    {
        sprintf(l_temp,"ERROR::%s: kernel32.dll library failed to load!",pChExtraction->m_pstsuExtractChparam->pSourceFileName);
        pChExtraction->SigStatus(l_temp);
        return FALSE;
    }

    //get pointer of Thread group affinity
    SetThreadGroupAffinity = reinterpret_cast<PFN_SET_THREAD_GROUP_AFFINITY>(GetProcAddress(kernel32, SET_THREAD_GROUP_AFFINITY));

    // check thread group affinity pointer is not null
    if (SetThreadGroupAffinity != nullptr)
    {
        // set thread group affinity pointer with value
        dwStatus = SetThreadGroupAffinity(hThread, pGroupAffinity, pPreviousGroupAffinity);

        if (dwStatus == 0)
        {
            sprintf(l_temp,"ERROR::%s: SetThreadGroupAffinity failed with error: %ld.!",pChExtraction->m_pstsuExtractChparam->pSourceFileName, GetLastError());
            pChExtraction->SigStatus(l_temp);

            return FALSE;
        }
        return TRUE;
    }
    else
    {
        // set group affinity mask value to mask the thread group affinity Mask
        dwpPrevMask = SetThreadAffinityMask(hThread, (DWORD_PTR)(pGroupAffinity->Mask));

        if (dwpPrevMask == 0)
        {
            sprintf(l_temp,"ERROR::%s: SetThreadAffinityMask failed with error: %ld.!",pChExtraction->m_pstsuExtractChparam->pSourceFileName,GetLastError());
            pChExtraction->SigStatus(l_temp);

            return FALSE;
        }
        return TRUE;
    }
}
