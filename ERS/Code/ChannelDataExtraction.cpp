/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : ChannelDataExtraction.cpp                                        */
/*                                                                                */
/* Description : This is used to extract channel data from                        */
/*               Cartridge / Archive / Ch10 file                                  */
/**********************************************************************************/

#include "ChannelDataExtraction.h"
#include "Decode_StanagInfo.h"

STReturn G_STReturn;
static ULONG volatile g_ulProcCount = 0; //number of CPUs present in the system
PACTIVE_GROUPS_AND_PROCS g_pActiveGroupsAndProcs;

/**********************************************************************************/
/*Method Name		: OpenDevice                                                  */
/*Purpose           : To Open the Media                                           */
/*Parameters		: 1.Parameter - pHandleMedia (Output)                         */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 2.Parameter - pMediaName (input)                            */
/*	  				    Type      - Constant charcter pointer                     */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: STReturn                                                    */
/*Description		: This function open the media and give back the handle       */
/*					  of the media                                                */
/**********************************************************************************/
STReturn OpenDevice(void* *pHandleMedia, const char * pMediaName)
{
    if(G_STReturn.carrLog == nullptr)
        G_STReturn.carrLog = new string;

    G_STReturn.carrLog->assign("");
    char l_temp[MAX_PATH];
    *pHandleMedia = CreateFileA(pMediaName,GENERIC_READ, FILE_SHARE_READ| FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, 0);

    if (INVALID_HANDLE_VALUE == *pHandleMedia)
    {
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        sprintf(l_temp,"ERROR::Invalid file handle for File: %s error: %ld\n\r",pMediaName,GetLastError());
        G_STReturn.carrLog->assign(l_temp);
    }
    else
    {
        G_STReturn.bCode = K_RETURN_CODE_SUCCESSFUL;
    }

    return G_STReturn;
}

/**********************************************************************************/
/*Method Name		: CloseDevice                                                 */
/*Purpose           : To close the opened Media                                   */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: STReturn                                                    */
/*Description		: This function close the handle of the media that is opened  */
/**********************************************************************************/
STReturn CloseDevice(void * pHandleMedia)
{
    if(G_STReturn.carrLog == nullptr)
        G_STReturn.carrLog = new string;

    G_STReturn.carrLog->assign("");
    char l_temp[MAX_PATH];
    BOOL l_bResult=CloseHandle(pHandleMedia);

    if(l_bResult == TRUE)
        G_STReturn.bCode = K_RETURN_CODE_SUCCESSFUL;
    else
    {
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        sprintf(l_temp,"ERROR::File handle : %ld\n\r",GetLastError());
        G_STReturn.carrLog->assign(l_temp);
    }

    return G_STReturn;
}
/**********************************************************************************/
/*Method Name		: DirCH10                                                     */
/*Purpose           : To Decode the File information of the CH10 file             */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pSStanagFile (output)                         */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: STReturn                                                    */
/*Description		: This function decodes the and gives the File information    */
/**********************************************************************************/
STReturn DirCH10(void * pHandleMedia, ST_SuStanagFileInfo* pSStanagFile)
{
    if(G_STReturn.carrLog == nullptr)
        G_STReturn.carrLog = new string;

    G_STReturn.carrLog->assign("");
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;

    uint16_t l_BlkSize = DEFAULT_BLK_SIZE;
    memset(pSStanagFile,0,sizeof(ST_SuStanagFileInfo));
    memset(&pSStanagFile->stSuFileInfo,0,sizeof(ST_SuFlightInfo));

    pSStanagFile->stSuFileInfo.uSizeofSumats = 0;
    pSStanagFile->stSuFileInfo.uSizeofPacketIndex = 0;
    pSStanagFile->stSuFileInfo.uSizeofEvent = 0;
    pSStanagFile->stSuFileInfo.uSizeofSpatialIndex = 0;
    pSStanagFile->bValidFileEntry = false;

    l_FileptrSeekpos.QuadPart = 0;
    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_END);
    pSStanagFile->uFileSize = l_Fileptrpos.QuadPart;
    pSStanagFile->uFileBlkCnt = pSStanagFile->uFileSize/l_BlkSize;

    G_STReturn.bCode=DecodeFileInfo(pHandleMedia,l_BlkSize,pSStanagFile,true ,false);

    if(G_STReturn.bCode == K_RETURN_CODE_SUCCESSFUL)
    {
        pSStanagFile->stSuFileInfo.stSumatsInformation.reserve( pSStanagFile->stSuFileInfo.uSizeofSumats);

        G_STReturn.bCode=DecodeFileInfo(pHandleMedia,l_BlkSize,pSStanagFile,true ,true);
    }
    if(G_STReturn.bCode == K_RETURN_CODE_SUCCESSFUL)
    {
        G_STReturn.bCode = DecodeStartEndTime(pHandleMedia,l_BlkSize,pSStanagFile,true ,false);
        if(G_STReturn.bCode == K_RETURN_DEVICE_NOT_EXIST)
        {
            return G_STReturn;
        }
        if(pSStanagFile->stSuFileInfo.bIndexEnabled)
        {
            G_STReturn.bCode = DecodeIndexPacket(pHandleMedia,l_BlkSize,pSStanagFile,true ,false);
            if(G_STReturn.bCode == K_RETURN_DEVICE_NOT_EXIST)
            {
                return G_STReturn;
            }

            pSStanagFile->stSuFileInfo.stSuPacketIndexInfo.reserve( pSStanagFile->stSuFileInfo.uSizeofPacketIndex);
            pSStanagFile->stSuFileInfo.stSuEventInfo.reserve( pSStanagFile->stSuFileInfo.uSizeofEvent);

            G_STReturn.bCode = DecodeIndexPacket(pHandleMedia,l_BlkSize,pSStanagFile,true ,true);

            if(G_STReturn.bCode == K_RETURN_DEVICE_NOT_EXIST)
            {
                return G_STReturn;
            }
        }
        G_STReturn.bCode = DecodeSpatialIndexPacket(pHandleMedia,l_BlkSize,pSStanagFile,true ,false);
        if(G_STReturn.bCode == K_RETURN_DEVICE_NOT_EXIST)
        {
            return G_STReturn;
        }

        pSStanagFile->stSuFileInfo.stSpatialIndexinfo.reserve( pSStanagFile->stSuFileInfo.uSizeofSpatialIndex);

        G_STReturn.bCode = DecodeSpatialIndexPacket(pHandleMedia,l_BlkSize,pSStanagFile,true ,true);
        if(G_STReturn.bCode == K_RETURN_DEVICE_NOT_EXIST)
        {
            return G_STReturn;
        }
    }
    else
    {
        return G_STReturn;
    }
    pSStanagFile->bValidFileEntry = true;
    return G_STReturn;
}

/**********************************************************************************/
/*Method Name		: ReadCh10                                                    */
/*Purpose           : To initialize the Channel Data Extraction from a CH10 file  */
/*Parameters		: 1.Parameter - pSThreadParameter (Input/Output)              */
/*	  				    Type      - ST_SuExtractChannelParameters                 */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 2.Parameter - pSStanagFile (input)                          */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: STReturn                                                    */
/*Description		: This function initialize the extraction of the selected     */
/*					  channel data from the CH10 file                             */
/**********************************************************************************/
STReturn ReadCh10(ST_SuExtractChannelParameters* pSThreadParameter, ST_SuStanagFileInfo* pSStanagFile)
{
    if(G_STReturn.carrLog == nullptr)
        G_STReturn.carrLog = new string;

    G_STReturn.carrLog->assign("");
    pSThreadParameter->bExtractionCompleted = false;
    G_STReturn.bCode = InitializeCh10(pSThreadParameter, pSStanagFile);

    return G_STReturn;
}

/**********************************************************************************/
/*Method Name		: InitializeCh10                                              */
/*Purpose           : To Initialize the channel Data extraction operation from    */
/*                     CH10 File												  */
/*Parameters		: 1.Parameter - pThreadParameter (input/output)               */
/*	  				    Type      - ST_SuExtractChannelParameters                 */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 2.Parameter - pSStanagFile (input)                          */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function Initialize the channel Data extraction        */
/*					  operation from CH10 file                                    */
/**********************************************************************************/
int InitializeCh10(ST_SuExtractChannelParameters *pThreadParameter,ST_SuStanagFileInfo* pSStanagFile)
{
    LARGE_INTEGER li;
    li.QuadPart = 0;
    int32_t l_iBufferSize = 0;
    int32_t l_iReadQSize = 0;
    int32_t l_iblkSize = 0;
    int32_t l_iWriteQSize = 0;

    ST_SuLocThreadParameters *l_LocThreadParameter = new (std::nothrow) ST_SuLocThreadParameters;

    if(l_LocThreadParameter == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Can't Allocate Memory\n");
        G_STReturn.bCode = K_RETURN_CODE_FAIL;

        if(pThreadParameter->pSourceFileName != nullptr)
        {
            delete [] pThreadParameter->pSourceFileName;
            pThreadParameter->pSourceFileName = nullptr;
        }

        pThreadParameter->bAbort = true;
        pThreadParameter->bExtractionCompleted = true;
        return K_RETURN_NO_MEMORY;
    }

    memset(l_LocThreadParameter,0,sizeof(ST_SuLocThreadParameters));
    l_LocThreadParameter->stThreadParameter=pThreadParameter;

    /////////////////////////////////////////////////////////////
    if(l_LocThreadParameter->stThreadParameter->NoOfReadThread >0)
        l_LocThreadParameter->NoOfReadThread = l_LocThreadParameter->stThreadParameter->NoOfReadThread;
    else
        l_LocThreadParameter->NoOfReadThread      = 2;

    if(l_LocThreadParameter->stThreadParameter->NoOfWriteThread >0)
        l_LocThreadParameter->NoOfWriteThread = l_LocThreadParameter->stThreadParameter->NoOfWriteThread;
    else
        l_LocThreadParameter->NoOfWriteThread      = 1;

    if((l_LocThreadParameter->stThreadParameter->ReadQSize/2) >0)
        l_LocThreadParameter->ReadQSize = (l_LocThreadParameter->stThreadParameter->ReadQSize/2);
    else
        l_LocThreadParameter->ReadQSize      = 4;

    if((l_LocThreadParameter->stThreadParameter->WriteQSize/2) >0)
        l_LocThreadParameter->WriteQSize = (l_LocThreadParameter->stThreadParameter->WriteQSize/2);
    else
        l_LocThreadParameter->WriteQSize      = 4;

    if(l_LocThreadParameter->stThreadParameter->BufferSize >0)
        l_LocThreadParameter->BufferSize = l_LocThreadParameter->stThreadParameter->BufferSize;
    else
        l_LocThreadParameter->BufferSize      = FOUR_MB;

    ///////////////////////////////////////////////////////

    l_iblkSize = DEFAULT_BLK_SIZE;
    l_iBufferSize = l_LocThreadParameter->BufferSize;
    l_iReadQSize  = l_LocThreadParameter->ReadQSize;
    l_iWriteQSize = l_LocThreadParameter->WriteQSize;

    l_LocThreadParameter->stThreadParameter->bAbort = false;
    l_LocThreadParameter->stThreadParameter->bProcessCompleted = false;
    l_LocThreadParameter->stThreadParameter->bExtractionCompleted = false;
    l_LocThreadParameter->ReadEnd = false;
    l_LocThreadParameter->ProcessEnd = false;
    l_LocThreadParameter->stThreadParameter->Threadno = 0;
    l_LocThreadParameter->Readsize.QuadPart = 0;
    l_LocThreadParameter->Readsentsize.QuadPart =0;
    l_LocThreadParameter->bTimeFlag = false;
    l_LocThreadParameter->nReadThreadTerminate  = 0;

    l_LocThreadParameter->PCMSourceData = pSStanagFile->stSuFileInfo.SuPCMDataSource;

    l_LocThreadParameter->ReadOffset = pSStanagFile->uFileStart * l_iblkSize;
    l_LocThreadParameter->FileSize.QuadPart = pSStanagFile->uFileSize;

    l_LocThreadParameter->PrgFileSize.QuadPart = l_LocThreadParameter->FileSize.QuadPart + l_iBufferSize;
    l_LocThreadParameter->ReadNode.reserve(l_iReadQSize);
    l_LocThreadParameter->stThreadParameter->WriteNode.reserve(l_iWriteQSize);
    l_LocThreadParameter->stCHInfo.reserve(l_LocThreadParameter->stThreadParameter->iNoofChSelected);
    //Geting channel info
    for(int j = 0; j < l_LocThreadParameter->stThreadParameter->iNoofChSelected; j++)
    {
        for(unsigned int i = 0; i < pSStanagFile->stSuFileInfo.stSumatsInformation.size(); i++)
        {
            if(pSStanagFile->stSuFileInfo.stSumatsInformation[i].iIndex == l_LocThreadParameter->stThreadParameter->ichannelList[j])
            {
                l_LocThreadParameter->stCHInfo.push_back(pSStanagFile->stSuFileInfo.stSumatsInformation[i]);
                break;
            }
            if(l_LocThreadParameter->stThreadParameter->ichannelList[j] == 0)
            {
                ST_SumatsInformation temp;
                temp.iIndex = 0;
                l_LocThreadParameter->stCHInfo.push_back(temp);
                break;
            }
            if(l_LocThreadParameter->stThreadParameter->ichannelList[j] == 65536)
            {
                ST_SumatsInformation temp;
                temp.iIndex = 1;
                l_LocThreadParameter->stCHInfo.push_back(temp);
                break;
            }
        }
    }

    //Affinity setting
    InitializeAffinity(l_LocThreadParameter);

    if(l_LocThreadParameter->stThreadParameter->bAbort == true)
    {
        ReleaseMemory(l_LocThreadParameter);
        l_LocThreadParameter->stThreadParameter->bExtractionCompleted = true;
        return K_RETURN_NO_MEMORY;
    }

    //Read Queue
    l_LocThreadParameter->Buf.Buffers = new  (std::nothrow)char*[l_iReadQSize];
    l_LocThreadParameter->Buf.BufferSize = new  (std::nothrow)int64_t[l_iReadQSize];
    l_LocThreadParameter->NodesToRead           = new  (std::nothrow)OVERLAPPED[l_iReadQSize];

    if(l_LocThreadParameter->Buf.Buffers == nullptr || l_LocThreadParameter->Buf.BufferSize == nullptr ||
            l_LocThreadParameter->NodesToRead == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at start\n");
        l_LocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at start\n");
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        ReleaseMemory(l_LocThreadParameter);
        l_LocThreadParameter->stThreadParameter->bAbort = true;
        l_LocThreadParameter->stThreadParameter->bExtractionCompleted = true;
        return K_RETURN_NO_MEMORY;
    }

    for(int i = 0; i < l_LocThreadParameter->ReadQSize; i++)
    {
        l_LocThreadParameter->Buf.Buffers[i] = new (std::nothrow)char[l_iBufferSize];

        if(l_LocThreadParameter->Buf.Buffers[i] == nullptr)
        {
            G_STReturn.carrLog->append("ERROR::Can't Allocate Memory -  at read node creation\n");
            l_LocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory -  at read node creation\n");
            G_STReturn.bCode = K_RETURN_CODE_FAIL;
            ReleaseMemory(l_LocThreadParameter);
            l_LocThreadParameter->stThreadParameter->bAbort = true;
            l_LocThreadParameter->stThreadParameter->bExtractionCompleted = true;
            return K_RETURN_NO_MEMORY;
        }

        if (i != 0)
        {
            l_LocThreadParameter->ReadOffset = l_LocThreadParameter->ReadOffset + l_iBufferSize;
            li.QuadPart = l_LocThreadParameter->ReadOffset;
        }
        else
        {
            li.QuadPart = l_LocThreadParameter->ReadOffset;
        }

        memset(&l_LocThreadParameter->NodesToRead[i],0,sizeof(OVERLAPPED));
        l_LocThreadParameter->NodesToRead[i].Offset     = li.LowPart;
        l_LocThreadParameter->NodesToRead[i].OffsetHigh = li.HighPart;
        l_LocThreadParameter->ReadNode.push_back(l_LocThreadParameter->NodesToRead[i]);

        l_LocThreadParameter->ReadEmptyQueue.Add(&l_LocThreadParameter->ReadNode[i]);
    }

    //Write Queue
    l_LocThreadParameter->WriteOffset         = new (std::nothrow)uint64_t[l_LocThreadParameter->stThreadParameter->iNoofChSelected];
    l_LocThreadParameter->stThreadParameter->stCH_Buffer.Buffers     = new (std::nothrow)char*[l_iWriteQSize];
    l_LocThreadParameter->stThreadParameter->stCH_Buffer.BufferSize  = new (std::nothrow)int64_t[l_iWriteQSize];
    l_LocThreadParameter->stThreadParameter->stCH_Buffer.Ch_ID       = new (std::nothrow)int[l_iWriteQSize];
    l_LocThreadParameter->NodesToWrite        = new (std::nothrow)OVERLAPPED[l_iWriteQSize];

    if(l_LocThreadParameter->WriteOffset == nullptr ||l_LocThreadParameter->stThreadParameter->stCH_Buffer.Buffers == nullptr || l_LocThreadParameter->stThreadParameter->stCH_Buffer.BufferSize == nullptr ||
            l_LocThreadParameter->stThreadParameter->stCH_Buffer.Ch_ID==nullptr || l_LocThreadParameter->NodesToWrite == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at write start\n");
        l_LocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at write start\n");
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        ReleaseMemory(l_LocThreadParameter);
        l_LocThreadParameter->stThreadParameter->bAbort = true;
        l_LocThreadParameter->stThreadParameter->bExtractionCompleted = true;
        return K_RETURN_NO_MEMORY;
    }

    for(int i = 0; i < l_iWriteQSize; i++)
    {
        l_LocThreadParameter->stThreadParameter->stCH_Buffer.Buffers[i] = new (std::nothrow) char[l_iBufferSize];

        if(l_LocThreadParameter->stThreadParameter->stCH_Buffer.Buffers[i] == nullptr)
        {
            G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at write node creation\n");
            l_LocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at write node creation\n");
            G_STReturn.bCode = K_RETURN_CODE_FAIL;
            ReleaseMemory(l_LocThreadParameter);
            l_LocThreadParameter->stThreadParameter->bAbort = true;
            l_LocThreadParameter->stThreadParameter->bExtractionCompleted = true;
            return K_RETURN_NO_MEMORY;
        }

        l_LocThreadParameter->stThreadParameter->stCH_Buffer.BufferSize[i] = 0;
        memset(&l_LocThreadParameter->NodesToWrite[i],0,sizeof(OVERLAPPED));
        l_LocThreadParameter->NodesToWrite[i].Offset     = 0;
        l_LocThreadParameter->NodesToWrite[i].OffsetHigh = 0;
        l_LocThreadParameter->stThreadParameter->WriteNode.push_back(l_LocThreadParameter->NodesToWrite[i]);
        l_LocThreadParameter->stThreadParameter->WriteEmptyQueue.Add(&l_LocThreadParameter->stThreadParameter->WriteNode[i]);
    }

    for(int j = 0; j < l_LocThreadParameter->stThreadParameter->iNoofChSelected; j++)
    {
        l_LocThreadParameter->WriteOffset[j] = 0;
        l_LocThreadParameter->PrintHeader[j] = true;
    }

    l_LocThreadParameter->stThreadStatus = new ST_SuThreadStatus[l_LocThreadParameter->NoOfReadThread + 1];
    if(l_LocThreadParameter->stThreadStatus == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - write at node creation\n");
        l_LocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - write at node creation\n");
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        ReleaseMemory(l_LocThreadParameter);
        l_LocThreadParameter->stThreadParameter->bAbort = true;
        l_LocThreadParameter->stThreadParameter->bExtractionCompleted = true;
        return K_RETURN_NO_MEMORY;
    }

    int ith = 0;
    /**********************Thread Creations**************************************/
    l_LocThreadParameter->ReadMutex = CreateMutex(NULL,false,NULL);
    //Read Thread
    DWORD dwThreadId;
    for(int i = 0; i < l_LocThreadParameter->NoOfReadThread; i++)
    {
        CreateThread(NULL, 0, ReadData, l_LocThreadParameter, 0, &dwThreadId);
        l_LocThreadParameter->stThreadStatus[ith].nThreadId = dwThreadId;
        l_LocThreadParameter->stThreadStatus[ith].bStatus = false;
        ith++;
    }

    l_LocThreadParameter->nReadThreadTerminate = dwThreadId;
    //Process Thread
    l_LocThreadParameter->ProcessMutex = CreateMutex(NULL,false,NULL);

    CreateThread(NULL, 0, Process, l_LocThreadParameter, 0, &dwThreadId);
    l_LocThreadParameter->stThreadStatus[ith].nThreadId = dwThreadId;
    l_LocThreadParameter->stThreadStatus[ith].bStatus = false;
    ith++;

    return K_RETURN_CODE_SUCCESSFUL;
}

/**********************************************************************************/
/*Method Name		: InitializeAffinity                                          */
/*Purpose           : To Initialize the Affinity for the Thread used for          */
/*                    Extraction of channel Data                                  */
/*Parameters		: 1.Parameter - pLocThreadParameter (input/output)            */
/*	  				    Type      - ST_SuLocThreadParameters                      */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function Initialize the Affinity for the Thread used   */
/*					  for Extraction of channel Data                              */
/**********************************************************************************/
int InitializeAffinity(ST_SuLocThreadParameters *pLocThreadParameter)
{
    char l_temp[MAX_PATH];
    WORD wGroupCtr = 0;
    DWORD dwProcCtr = 0;
    g_pActiveGroupsAndProcs = (PACTIVE_GROUPS_AND_PROCS)malloc(sizeof(ACTIVE_GROUPS_AND_PROCS));
    if (g_pActiveGroupsAndProcs == NULL)
    {
        sprintf(l_temp,"ERROR: Memory allocation for groups and procs structure failed!\r\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
        G_STReturn.carrLog->append(l_temp);
        return 0;
    }
    if (_GetActiveGroupsAndProcs() == false)
    {
        sprintf(l_temp,"ERROR: Failed to get groups and processors information!\r\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
        G_STReturn.carrLog->append(l_temp);
        return 0;
    }

    pLocThreadParameter->stThreadParameter->GrpAffinity= new (std::nothrow) ST_SuAffinity[pLocThreadParameter->NoOfReadThread+pLocThreadParameter->NoOfWriteThread+1];

    if (pLocThreadParameter->stThreadParameter->GrpAffinity == nullptr)
    {
        sprintf(l_temp,"ERROR::Can't Allocate Memory - write at start\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
        G_STReturn.carrLog->append(l_temp);
        pLocThreadParameter->stThreadParameter->bAbort = true;
        return 0;
    }

    for(int i = 0; i < (pLocThreadParameter->NoOfReadThread+pLocThreadParameter->NoOfWriteThread + 1); i++)
    {
        pLocThreadParameter->stThreadParameter->GrpAffinity[i].wGroupNum = wGroupCtr;
        pLocThreadParameter->stThreadParameter->GrpAffinity[i].dwProcNum = dwProcCtr;

        if (dwProcCtr == g_pActiveGroupsAndProcs->dwaActiveProcsCount[wGroupCtr] - 1)
        {
            dwProcCtr = 0;
            if (wGroupCtr == g_pActiveGroupsAndProcs->wActiveGroupCount - 1)
            {
                wGroupCtr = 0;
            }
            else
            {
                wGroupCtr++;
            }
        }
        else
        {
            dwProcCtr++;
        }
    }
    return 1;
}

/**********************************************************************************/
/*Method Name		: SetProcGroupMask                                            */
/*Purpose           : To Set the Processor and Group Number                       */
/*Parameters		: 1.Parameter - wGroupNum (input)                             */
/*	  				    Type      - WORD                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - dwProcNum (input)                             */
/*	  				    Type      - DWORD                                         */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - pGroupAffinity (output)                       */
/*	  				    Type      - GROUP_AFFINITY                                */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: void                                                        */
/*Description		: This function assign the processor and group number         */
/**********************************************************************************/
VOID SetProcGroupMask(WORD wGroupNum, DWORD dwProcNum, GROUP_AFFINITY *pGroupAffinity)
{
    //must zero this structure first, otherwise it fails to set affinity
    memset(pGroupAffinity, 0, sizeof(GROUP_AFFINITY));

    pGroupAffinity->Group = (USHORT)wGroupNum;
    pGroupAffinity->Mask = (KAFFINITY)1<<dwProcNum;
}

/**********************************************************************************/
/*Method Name		: SetThreadGroupAndProcAffinity                               */
/*Purpose           : To Set the thread Processor and Group Number                */
/*Parameters		: 1.Parameter - hThread (input)                               */
/*	  				    Type      - HANDLE                                        */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pGroupAffinity (input)                        */
/*	  				    Type      - constant GROUP_AFFINITY                       */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 3.Parameter - pPreviousGroupAffinity (output)               */
/*	  				    Type      - PGROUP_AFFINITY                               */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: BOOL                                                        */
/*Description		: This function assign the processor and group number to      */
/*                     the thread                                                 */
/**********************************************************************************/
BOOL SetThreadGroupAndProcAffinity(HANDLE hThread, const GROUP_AFFINITY *pGroupAffinity, PGROUP_AFFINITY pPreviousGroupAffinity)
{
    char l_temp[MAX_PATH];
    HMODULE kernel32;
    PFN_SET_THREAD_GROUP_AFFINITY SetThreadGroupAffinity;
    DWORD_PTR dwpPrevMask;
    BOOL bStatus;

    //load kernel32.dll
    kernel32 = LoadLibraryExW(L"kernel32.dll", NULL, 0);
    if (kernel32 == NULL)
    {
        G_STReturn.carrLog->append("\nERROR: kernel32.dll library failed to load!\r\n");
        return FALSE;
    }

    //get function address from kernel32.dll
    SetThreadGroupAffinity = (PFN_SET_THREAD_GROUP_AFFINITY)GetProcAddress(
                kernel32, SET_THREAD_GROUP_AFFINITY);

    if (SetThreadGroupAffinity != NULL)
    {
        bStatus = SetThreadGroupAffinity(hThread, pGroupAffinity, pPreviousGroupAffinity);
        if (bStatus == FALSE)
        {
            sprintf(l_temp,"\nERROR: SetThreadGroupAffinity failed with error: %d.!\r\n",(int) GetLastError());
            G_STReturn.carrLog->append(l_temp);
            return FALSE;
        }

        return TRUE;
    }
    else
    {
        dwpPrevMask = SetThreadAffinityMask(hThread, (DWORD_PTR)(pGroupAffinity->Mask));
        if (dwpPrevMask == 0)
        {
            sprintf(l_temp,"\nERROR: SetThreadAffinityMask failed with error: %d.!\r\n", (int)GetLastError());
            G_STReturn.carrLog->append(l_temp);
            return FALSE;
        }

        return TRUE;
    }
}

/**********************************************************************************/
/*Method Name		: _GetActiveGroupsAndProcs                                    */
/*Purpose           : To Get the active no of Processors and Groups               */
/*Parameters		: Nil                                                         */
/*                                                                                */
/*Return Value		: bool                                                        */
/*Description		: This function get the number of active Processors and groups*/
/**********************************************************************************/
bool _GetActiveGroupsAndProcs()
{
    char l_temp[MAX_PATH];
    HMODULE kernel32;
    PFN_GET_ACTIVE_PROCESSOR_GROUP_COUNT GetActiveProcessorGroupCount;
    PFN_GET_ACTIVE_PROCESSOR_COUNT GetActiveProcessorCount;
    WORD wActiveGroupCtr = 0;
    SYSTEM_INFO SystemInfo;

    //load kernel32.dll
    kernel32 = LoadLibraryExW(L"kernel32.dll", NULL, 0);
    if (kernel32 == NULL)
    {
        G_STReturn.carrLog->append("ERROR: kernel32.dll library failed to load!\r\n");
        return false;
    }

    //get function address from kernel32.dll for groups
    GetActiveProcessorGroupCount = (PFN_GET_ACTIVE_PROCESSOR_GROUP_COUNT)GetProcAddress(kernel32, GET_ACTIVE_PROCESSOR_GROUP_COUNT);

    if (GetActiveProces sorGroupCount != NULL)
    {
        g_pActiveGroupsAndProcs->wActiveGroupCount = GetActiveProcessorGroupCount();

        //verify that group count number is not bigger than maximume groups supported by the OS
        if (g_pActiveGroupsAndProcs->wActiveGroupCount > MAXIMUM_GROUPS_LARGE)
        {
            sprintf(l_temp,"ERROR: pActiveGroupsAndProcs->wActiveGroupCount = %d\r\n", g_pActiveGroupsAndProcs->wActiveGroupCount);
            G_STReturn.carrLog->append(l_temp);
            sprintf(l_temp,"ERROR: Incorrect value; there can be max %d groups in the system\r\n", MAXIMUM_GROUPS_LARGE);
            G_STReturn.carrLog->append(l_temp);
            return false;
        }

        //get function address from kernel32.dll for processors per group
        GetActiveProcessorCount = (PFN_GET_ACTIVE_PROCESSOR_COUNT)GetProcAddress(kernel32, GET_ACTIVE_PROCESSOR_COUNT);

        if (GetActiveProcessorCount != NULL)
        {
            g_ulProcCount = 0;

            //get number of processors per group
            for (wActiveGroupCtr = 0; wActiveGroupCtr < g_pActiveGroupsAndProcs->wActiveGroupCount; wActiveGroupCtr++)
            {
                g_pActiveGroupsAndProcs->dwaActiveProcsCount[wActiveGroupCtr] =
                        GetActiveProcessorCount(wActiveGroupCtr);
                g_ulProcCount += g_pActiveGroupsAndProcs->dwaActiveProcsCount[wActiveGroupCtr];
            }
        }
        else
        {
            sprintf(l_temp,"ERROR: GetActiveProcessorCount address not obtained with error: %d.!\r\n", (int)GetLastError());
            G_STReturn.carrLog->append(l_temp);
            return false;
        }
    }
    else
    {
        g_pActiveGroupsAndProcs->wActiveGroupCount = 1;
        g_pActiveGroupsAndProcs->dwaActiveProcsCount[0] = 0;

        GetSystemInfo(&SystemInfo);
        g_pActiveGroupsAndProcs->dwaActiveProcsCount[0] = SystemInfo.dwNumberOfProcessors;
        g_ulProcCount = g_pActiveGroupsAndProcs->dwaActiveProcsCount[0];

        if (g_ulProcCount < 1)
        {
            printf(l_temp,"ERROR: Processor count = %d\n",(int) g_pActiveGroupsAndProcs->dwaActiveProcsCount[0]);
            G_STReturn.carrLog->append(l_temp);
            G_STReturn.carrLog->append("ERROR: Incorrect value; there has to be at least 1 processor in the system\n");
            return false;
        }
    }
    if (g_pActiveGroupsAndProcs->wActiveGroupCount > 1 || g_ulProcCount > 64)
    {
        printf(l_temp,"WARNING: Complete CPU utilization cannot currently be gathered within DISKSPD for this system.\n"
                      "         Use alternate mechanisms to gather this data such as perfmon/logman.\n"
                      "         Active KGroups %u > 1 and/or processor count %u > 64.\n",
               g_pActiveGroupsAndProcs->wActiveGroupCount,
               (int)g_ulProcCount);
        G_STReturn.carrLog->append(l_temp);
    }
    return true;
}

/**********************************************************************************/
/*Method Name		: SelChannel                                                  */
/*Purpose           : To get the index of channel if it is selected               */
/*                     for extraction                                             */
/*Parameters		: 1.Parameter - iChNo (input)                                 */
/*	  				    Type      - constant int64_t                              */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pchIndex (output)                             */
/*	  				    Type      - int64_t                                       */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 3.Parameter - pLocThreadParameter (input)                   */
/*	  				    Type      - ST_SuLocThreadParameters                      */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: bool                                                        */
/*Description		: This function assign index of the channel no, if it is      */
/*					  selected for the  extraction                                */
/**********************************************************************************/
bool SelChannel(const int64_t iChNo, int64_t *pchIndex,ST_SuLocThreadParameters *pLocThreadParameter)
{
    bool  flag  = false;
    int64_t index = 0;

    for(index = 0; index < pLocThreadParameter->stThreadParameter->iNoofChSelected; index++)
    {
        if(iChNo == pLocThreadParameter->stThreadParameter->ichannelList[index])
        {
            *pchIndex = index;
            flag = true;
            break;
        }
    }

    return flag;
}

/**********************************************************************************/
/*Method Name		: ReadData                                                    */
/*Purpose           : To  Read the Data from source for the channel Data          */
/*                     extraction                                                 */
/*Parameters		: 1.Parameter - cookie (input)                                */
/*	  				    Type      - LPVOID                                        */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: DWORD                                                       */
/*Description		: This function reads the media for extraction of channel     */
/*					  data                                                        */
/**********************************************************************************/
DWORD WINAPI ReadData(LPVOID cookie)
{
    char l_temp[MAX_PATH];
    OVERLAPPED * pCompletedOvrp;
    ULONG_PTR ulCompletionKey;
    DWORD dwBytesTransferred = 0;
    HANDLE ReadHandle = nullptr;
    HANDLE hCompletionPort = nullptr;
    int32_t l_iBufferSize = 0;
    BOOL rslt = FALSE;

    ST_SuLocThreadParameters *pLocThreadParameter = reinterpret_cast<ST_SuLocThreadParameters *>(cookie);

    if(pLocThreadParameter->stThreadParameter->bAbort)
    {
        goto ReleaseMemory;
    }

    l_iBufferSize = pLocThreadParameter->BufferSize;
    //Affinity
    int th = pLocThreadParameter->stThreadParameter->Threadno;
    HANDLE hThread = GetCurrentThread();
    SetProcGroupMask(pLocThreadParameter->stThreadParameter->GrpAffinity[th].wGroupNum, pLocThreadParameter->stThreadParameter->GrpAffinity[th].dwProcNum, &pLocThreadParameter->stThreadParameter->GrpAffinity[th].GroupAffinity);
    if (SetThreadGroupAndProcAffinity(hThread, &pLocThreadParameter->stThreadParameter->GrpAffinity[th].GroupAffinity, nullptr) == FALSE)
    {
        sprintf(l_temp,"\nError setting affinity mask in thread %u\n", th);
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
    }
    pLocThreadParameter->stThreadParameter->Threadno++;

    ReadHandle = CreateFileA(pLocThreadParameter->stThreadParameter->pSourceFileName, GENERIC_READ, FILE_SHARE_READ| FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, 0);

    if (INVALID_HANDLE_VALUE == ReadHandle)
    {
        G_STReturn.carrLog->append("ERROR::Invalid Handle\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Invalid Handle\n");
        G_STReturn.bCode = K_RETURN_CODE_DDC_NOT_OPEN;
        pLocThreadParameter->stThreadParameter->bAbort = true;
        goto ReleaseMemory;
    }

    hCompletionPort = CreateIoCompletionPort(ReadHandle, hCompletionPort, 0, 1);

    if (nullptr == hCompletionPort)
    {
        G_STReturn.carrLog->append("ERROR::Invalid Handle\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Invalid Handle\n");
        CloseHandle(ReadHandle);
        pLocThreadParameter->stThreadParameter->bAbort = true;
        goto ReleaseMemory;
    }

    while(TRUE)
    {
        WaitForSingleObject(pLocThreadParameter->ReadMutex,INFINITE);
        if((pLocThreadParameter->ReadEmptyQueue.GetCount() > 0) && (!pLocThreadParameter->ReadEmptyQueue.IsEmpty()))
        {
            OVERLAPPED *pReadyOverlapped = NULL;
            pReadyOverlapped = pLocThreadParameter->ReadEmptyQueue.Remove();

            if((pLocThreadParameter->Readsentsize.QuadPart + l_iBufferSize) > pLocThreadParameter->FileSize.QuadPart)
            {
                l_iBufferSize =  (pLocThreadParameter->FileSize.QuadPart-pLocThreadParameter->Readsentsize.QuadPart);
            }

            DWORD Node = (DWORD)(pReadyOverlapped - &pLocThreadParameter->ReadNode[0]);

            if(l_iBufferSize > 0)
            {
                rslt = ReadFile(ReadHandle, pLocThreadParameter->Buf.Buffers[Node], l_iBufferSize, nullptr, pReadyOverlapped);

                if (!rslt && GetLastError() != ERROR_IO_PENDING)
                {
                    sprintf(l_temp,"\nRead error on Node %ld with error code: %ld", Node, GetLastError());
                    G_STReturn.carrLog->append(l_temp);
                    pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
                    pLocThreadParameter->stThreadParameter->bAbort = true;
                    break;
                }

                pLocThreadParameter->Readsentsize.QuadPart = pLocThreadParameter->Readsentsize.QuadPart + l_iBufferSize;
            }
        }

        if (GetQueuedCompletionStatus(hCompletionPort, &dwBytesTransferred, &ulCompletionKey, &pCompletedOvrp, 0) != 0)
        {
            DWORD Node = (DWORD)(pCompletedOvrp - &pLocThreadParameter->ReadNode[0]);
            pLocThreadParameter->Buf.BufferSize[Node] = dwBytesTransferred;

            memset(&pLocThreadParameter->ReadNode[Node],0,sizeof(OVERLAPPED));
            pLocThreadParameter->ReadQueue.Add(&pLocThreadParameter->ReadNode[Node]);
            pLocThreadParameter->Readsize.QuadPart = pLocThreadParameter->Readsize.QuadPart + dwBytesTransferred;
            printf("\nRead  %lld",pLocThreadParameter->Readsize.QuadPart);
        }
        else
        {
            DWORD err = GetLastError();
            if (err != WAIT_TIMEOUT)
            {
                sprintf(l_temp,"Read error during overlapped IO operation (error code: %ld)\n", err);
                G_STReturn.carrLog->append(l_temp);
                pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
                pLocThreadParameter->stThreadParameter->bAbort = true;
                break;
            }
        }
        ReleaseMutex(pLocThreadParameter->ReadMutex);
        if((pLocThreadParameter->Readsize.QuadPart >= pLocThreadParameter->FileSize.QuadPart)|| pLocThreadParameter->stThreadParameter->bAbort == true)
        {
            break;
        }
    }

    goto ReleaseMemory;

ReleaseMemory:
    {
        if(ReadHandle!= nullptr)
            CloseHandle(ReadHandle);

        for(int i=0; i<(pLocThreadParameter->NoOfReadThread +1); i++)
        {
            if(pLocThreadParameter->stThreadStatus[i].nThreadId == GetCurrentThreadId())
            {
                pLocThreadParameter->stThreadStatus[i].bStatus = true;
                break;
            }
        }

        if(pLocThreadParameter->nReadThreadTerminate == GetCurrentThreadId())
        {
            printf("\nEnd of Read");
            pLocThreadParameter->ReadEnd = true;
        }
        pCompletedOvrp = nullptr;
    }
    return 1;
}

/**********************************************************************************/
/*Method Name		: Process                                                     */
/*Purpose           : To  Process the Data that is Read for channel Data          */
/*                     extraction                                                 */
/*Parameters		: 1.Parameter - cookie (input)                                */
/*	  				    Type      - LPVOID                                        */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: DWORD                                                       */
/*Description		: This function process the read data for extraction of       */
/*					  channel data                                                */
/**********************************************************************************/
DWORD WINAPI Process(LPVOID cookie)
{
    char l_temp[MAX_PATH];
    EnI106Status     enStatus;
    SuPcmF1_CurrMsg    PCM_Packet;
    SuI106Ch10Header objNextSuI106Ch10Header;
    SuIrig106Time TDP_Packet1;

    char *InBuffer    = nullptr;
    char **l_chBuffer = nullptr;
    char *pcBuffer    = nullptr;
    char *pcwBuffer   = nullptr;
    int64_t HeaderSize = 0;
    int64_t l_iLength = 0;
    int64_t remaining = 0;
    int64_t Offset = 0;
    int64_t *l_chOffset = nullptr;
    int32_t l_iBufferSize = 0;
    int32_t l_iReadQSize = 0;
    int32_t l_queuesize = 0;
    int32_t nThreadId= 0;
    static int32_t gThreadId= 0;
    LARGE_INTEGER li;
    bool l_bProcessFlag = FALSE;
    bool bTimeSource = false;

    ST_SuLocThreadParameters *pLocThreadParameter = reinterpret_cast<ST_SuLocThreadParameters *>(cookie);

    if(pLocThreadParameter->stThreadParameter->bAbort)
    {
        goto ReleaseMemory;
    }

    //Affinity
    int th = pLocThreadParameter->stThreadParameter->Threadno;
    HANDLE hThread=GetCurrentThread();
    SetProcGroupMask(pLocThreadParameter->stThreadParameter->GrpAffinity[th].wGroupNum, pLocThreadParameter->stThreadParameter->GrpAffinity[th].dwProcNum, &pLocThreadParameter->stThreadParameter->GrpAffinity[th].GroupAffinity);
    if (SetThreadGroupAndProcAffinity(hThread, &pLocThreadParameter->stThreadParameter->GrpAffinity[th].GroupAffinity, nullptr) == FALSE)
    {
        sprintf(l_temp,"\nError setting affinity mask in thread %u\n", th);
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append(l_temp);
    }
    pLocThreadParameter->stThreadParameter->Threadno++;

    l_iBufferSize = pLocThreadParameter->BufferSize;
    l_iReadQSize = pLocThreadParameter->ReadQSize;

    li.QuadPart = 0;
    nThreadId          = gThreadId;
    gThreadId++;

    if(gThreadId>=MAX_HANDLES)
    {
        gThreadId = 0;
    }

    InBuffer    = new(std::nothrow) char[l_iBufferSize*2];
    pcBuffer    = new(std::nothrow) char[MAX_PACKET_SIZE];
    pcwBuffer   = new(std::nothrow) char[FOUR_MB*2];

    if(InBuffer == nullptr || pcBuffer == nullptr ||pcwBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at process\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at process\n");
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        pLocThreadParameter->stThreadParameter->bAbort = true;
        goto ReleaseMemory;
    }

    l_chBuffer = new (std::nothrow)char*[pLocThreadParameter->stThreadParameter->iNoofChSelected];
    l_chOffset = new (std::nothrow) int64_t[pLocThreadParameter->stThreadParameter->iNoofChSelected];

    if(l_chBuffer == nullptr ||l_chOffset == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at process\n");
        pLocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at process\n");
        G_STReturn.bCode = K_RETURN_CODE_FAIL;
        pLocThreadParameter->stThreadParameter->bAbort = true;
        goto ReleaseMemory;
    }

    for(int i = 0; i < pLocThreadParameter->stThreadParameter->iNoofChSelected; i++)
    {
        l_chBuffer[i] = new (std::nothrow) char[FOUR_MB*2];

        if(l_chBuffer[i] == nullptr)
        {
            G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at process\n");
            pLocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at process\n");
            G_STReturn.bCode = K_RETURN_CODE_FAIL;
            pLocThreadParameter->stThreadParameter->bAbort = true;
            goto ReleaseMemory;
        }
        l_chOffset[i] = 0;
    }

    while(TRUE)
    {
        WaitForSingleObject(pLocThreadParameter->ProcessMutex,INFINITE);

        if(pLocThreadParameter->stThreadParameter->bAbort == true)
            goto ReleaseMemory;

        if((pLocThreadParameter->ReadQueue.GetCount() == (size_t)pLocThreadParameter->ReadQSize)
                ||(pLocThreadParameter->Readsize.QuadPart >= pLocThreadParameter->FileSize.QuadPart))
        {
            l_queuesize = pLocThreadParameter->ReadQueue.GetCount();

            while(!pLocThreadParameter->ReadQueue.IsEmpty())
            {
                pLocThreadParameter->ReadQueue.Remove();

                if(pLocThreadParameter->stThreadParameter->bAbort == true)
                    goto ReleaseMemory;
            }

            if(remaining != 0)
            {
                memmove_s(&InBuffer[0],(int)remaining,&InBuffer[Offset],(int)remaining);
            }

            for(int i = 0; i < l_queuesize; i++)
            {
                if(remaining != 0)
                {
                    memmove_s(&InBuffer[0],(int)remaining,&InBuffer[Offset],(int)remaining);
                }

                if((remaining + pLocThreadParameter->Buf.BufferSize[i]) > (l_iBufferSize*2))
                {
                    G_STReturn.carrLog->append("ERROR::Can't Allocate Memory - at process\n");
                    pLocThreadParameter->stThreadParameter->carrErrorMsg.append("ERROR::Can't Allocate Memory - at process\n");
                    G_STReturn.bCode = K_RETURN_CODE_FAIL;
                    pLocThreadParameter->stThreadParameter->bAbort = true;
                    goto ReleaseMemory;
                }

                memcpy_s((char*)&InBuffer[remaining],(uint32_t)pLocThreadParameter->Buf.BufferSize[i],&pLocThreadParameter->Buf.Buffers[i][0],(uint32_t)pLocThreadParameter->Buf.BufferSize[i]);
                l_iLength = l_iLength + pLocThreadParameter->Buf.BufferSize[i];
                remaining = remaining + pLocThreadParameter->Buf.BufferSize[i];

                pLocThreadParameter->ReadOffset = pLocThreadParameter->ReadOffset + l_iBufferSize;
                li.QuadPart = pLocThreadParameter->ReadOffset;
                pLocThreadParameter->ReadNode[i].Offset = li.LowPart;
                pLocThreadParameter->ReadNode[i].OffsetHigh = li.HighPart;
                pLocThreadParameter->ReadEmptyQueue.Add(&pLocThreadParameter->ReadNode[i]);

                memset(&objNextSuI106Ch10Header,0,sizeof(SuI106Ch10Header));
                Offset = 0;

                while(remaining > 0)
                {
                    if(!ReadNextHeader(&objNextSuI106Ch10Header,InBuffer,&Offset,&remaining,&HeaderSize))
                        break;

                    if((remaining-(objNextSuI106Ch10Header.ulPacketLen-HeaderSize)) >= 0)
                    {
                        int64_t nItem = 0;
                        l_bProcessFlag = false;
                        uint32_t p_BufferSize = 0;

                        const uint32_t uDataLen = objNextSuI106Ch10Header.ulDataLen;
                        memcpy_s(&pcBuffer[0],uDataLen,&InBuffer[Offset],uDataLen);

                        if( objNextSuI106Ch10Header.ubyDataType == I106CH10_DTYPE_TMATS)
                        {
                            SuTmatsInfo        TmatsInfo;
                            TmatsInfo.psuFirstMemBlock = nullptr;
                            memset(&TmatsInfo,0,sizeof(SuTmatsInfo));

                            if( SelChannel(objNextSuI106Ch10Header.uChID,&nItem,pLocThreadParameter))
                            {
                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],(uDataLen- CSDW_SIZE),&InBuffer[Offset + CSDW_SIZE],(uDataLen - CSDW_SIZE));
                                l_chOffset[nItem] = l_chOffset[nItem] + (uDataLen - CSDW_SIZE);
                            }

                            SuPcmF1_Attributes suPCM_Attributes;

                            SuRDataSource * psuFirstDataSource= reinterpret_cast<SuRDataSource *>(pLocThreadParameter->PCMSourceData);
                            if(psuFirstDataSource != nullptr)
                            {
                                enStatus = Set_Attributes_PcmF1(psuFirstDataSource, &suPCM_Attributes); //setting PCM attributes
                                PCM_Packet.psuAttributes = &suPCM_Attributes;
                            }
                        }
                        else if(objNextSuI106Ch10Header.ubyDataType == I106CH10_DTYPE_RECORDING_EVENT )
                        {
                            if(SelChannel(65536,&nItem,pLocThreadParameter))
                            {
                                ExtractEventTxt(pcwBuffer,pcBuffer,objNextSuI106Ch10Header,nThreadId,&p_BufferSize);
                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;
                            }
                        }
                        else if( objNextSuI106Ch10Header.ubyDataType == I106CH10_DTYPE_IRIG_TIME)
                        {
                            enI106_Decode_TimeF1(&objNextSuI106Ch10Header, pcBuffer, &TDP_Packet1);
                            enI106_SetRelTime(nThreadId,&TDP_Packet1,objNextSuI106Ch10Header.aubyRefTime);

                            SuTimeF1_ChanSpec psuChanSpecTime;
                            memcpy(&psuChanSpecTime,pcBuffer,sizeof (SuTimeF1_ChanSpec));

                            if(psuChanSpecTime.uTimeSrc == 1)
                            {
                                bTimeSource = false;
                            }
                            else
                            {
                                bTimeSource = true;
                            }
                        }
                        else
                        {
                            if(SelChannel(objNextSuI106Ch10Header.uChID,&nItem,pLocThreadParameter))
                            {
                                l_bProcessFlag = true;
                            }
                        }
                        if(l_bProcessFlag)
                        {
                            bool l_bWriteFlag = false;
                            while(pLocThreadParameter->stThreadParameter->WriteEmptyQueue.IsEmpty())
                            {
                                Sleep(1);

                                if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                    goto ReleaseMemory;
                            }
                            switch(objNextSuI106Ch10Header.ubyDataType)
                            {
                            case I106CH10_DTYPE_VIDEO_FMT_0:
                            {
                                SuVideoF0_CurrMsg  psuCurrMsg;
                                enStatus = enI106_Decode_FirstVideoF0(&objNextSuI106Ch10Header,pcBuffer,&psuCurrMsg);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+VIDEO_DATA_SIZE,
                                             (char_t*)psuCurrMsg.pachTSData,VIDEO_DATA_SIZE);
                                    p_BufferSize = p_BufferSize + VIDEO_DATA_SIZE;
                                    enStatus = enI106_Decode_NextVideoF0(&objNextSuI106Ch10Header,&psuCurrMsg);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }
                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;
                            }
                                break;
                            case I106CH10_DTYPE_VIDEO_FMT_1:
                            {
                                SuVideoF1_CurrMsg  psuCurrMsg;
                                enStatus = enI106_Decode_FirstVideoF1(&objNextSuI106Ch10Header,pcBuffer,&psuCurrMsg);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+VIDEO_DATA_SIZE,
                                             (char_t*)psuCurrMsg.pachTSData,VIDEO_DATA_SIZE);
                                    p_BufferSize = p_BufferSize + VIDEO_DATA_SIZE;
                                    enStatus = enI106_Decode_NextVideoF1(&objNextSuI106Ch10Header,&psuCurrMsg);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }
                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;
                            }
                                break;
                            case I106CH10_DTYPE_VIDEO_FMT_2:
                            {
                                SuVideoF2_CurrMsg  psuCurrMsg;
                                enStatus = enI106_Decode_FirstVideoF2(&objNextSuI106Ch10Header,pcBuffer,&psuCurrMsg);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+VIDEO_DATA_SIZE,
                                             (char_t*)psuCurrMsg.pachTSData,VIDEO_DATA_SIZE);
                                    p_BufferSize = p_BufferSize + VIDEO_DATA_SIZE;
                                    enStatus = enI106_Decode_NextVideoF2(&objNextSuI106Ch10Header,&psuCurrMsg);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;
                            }
                                break;
                            case I106CH10_DTYPE_1553_FMT_1:
                            {
                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],uDataLen,&InBuffer[Offset],uDataLen);
                                l_chOffset[nItem] = l_chOffset[nItem] + uDataLen;
//                                Su1553F1_CurrMsg psuCurrMsg;
//                                enStatus=enI106_Decode_First1553F1(&objNextSuI106Ch10Header, pcBuffer, &psuCurrMsg);
//                                if(enStatus != I106_OK)
//                                    break;

//                                while(true)
//                                {
//                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+psuCurrMsg.ulDataLen,
//                                             (char_t*)psuCurrMsg.pauData,psuCurrMsg.ulDataLen);
//                                    p_BufferSize = p_BufferSize + psuCurrMsg.ulDataLen;
//                                    enStatus = enI106_Decode_Next1553F1(&psuCurrMsg);

//                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
//                                        goto ReleaseMemory;

//                                    if(enStatus != I106_OK)
//                                        break;
//                                }

//                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
//                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;

                            }
                                break;

                            case I106CH10_DTYPE_MESSAGE:
                            {
                                SuMessageF0_CurrMsg psuCurrMsg;

                                enStatus=enI106_Read_FirstMSGF0(&objNextSuI106Ch10Header, pcBuffer, &psuCurrMsg);
                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+psuCurrMsg.psuMSGF0Hdr->uMsgLength,
                                             (char_t*)psuCurrMsg.pauData,psuCurrMsg.psuMSGF0Hdr->uMsgLength);
                                    p_BufferSize = p_BufferSize + psuCurrMsg.psuMSGF0Hdr->uMsgLength;
                                    enStatus = enI106_Read_NextMSGF0(&psuCurrMsg);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;

                            }
                                break;

                            case I106CH10_DTYPE_ETHERNET_FMT_0:
                            {
                                SuEthernetF0_CurrMsg PsuCurrEthMsg;

                                enStatus = enI106_Decode_FirstEthernetF0(&objNextSuI106Ch10Header, pcBuffer, &PsuCurrEthMsg);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+PsuCurrEthMsg.psuEthernetF0Hdr->uMsgDataLen,
                                             (char_t*)PsuCurrEthMsg.pauData,PsuCurrEthMsg.psuEthernetF0Hdr->uMsgDataLen);
                                    p_BufferSize = p_BufferSize + PsuCurrEthMsg.psuEthernetF0Hdr->uMsgDataLen;
                                    enStatus = enI106_Decode_NextEthernetF0(&PsuCurrEthMsg);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;
                            }
                                break;

                            case I106CH10_DTYPE_UART_FMT_0:
                            {
                                SuUartF0_CurrMsg RS422_Packet;

                                enStatus = enI106_Decode_FirstUartF0(&objNextSuI106Ch10Header,pcBuffer,&RS422_Packet);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+RS422_Packet.psuUartHdr->uDataLength,
                                             RS422_Packet.pauData,RS422_Packet.psuUartHdr->uDataLength);
                                    p_BufferSize = p_BufferSize + RS422_Packet.psuUartHdr->uDataLength;
                                    enStatus = enI106_Decode_NextUartF0(&RS422_Packet);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;

                            }
                                break;

                            case I106CH10_DTYPE_PCM_FMT_1:
                            {

                                enStatus = enI106_Decode_FirstPcmF1(&objNextSuI106Ch10Header, pcBuffer, &PCM_Packet);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+PCM_Packet.ulSubPacketLen,
                                             PCM_Packet.pauData,PCM_Packet.ulSubPacketLen);
                                    p_BufferSize = p_BufferSize + PCM_Packet.ulSubPacketLen;
                                    enStatus = enI106_Decode_NextPcmF1(&PCM_Packet);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;


                            }
                                break;
                            case I106CH10_DTYPE_ARINC_429_FMT_0:
                            {
                                SuArinc429F0_CurrMsg  psuCurrMsg;

                                enStatus = enI106_Decode_FirstArinc429F0(&objNextSuI106Ch10Header, pcBuffer, &psuCurrMsg);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+sizeof(SuArinc429F0_Header),
                                             psuCurrMsg.psu429Hdr,p_BufferSize+sizeof(SuArinc429F0_Header));
                                    p_BufferSize = p_BufferSize + sizeof(SuArinc429F0_Header);

                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+sizeof(SuArinc429F0_Data),
                                             psuCurrMsg.psu429Data,p_BufferSize+sizeof(SuArinc429F0_Data));
                                    p_BufferSize = p_BufferSize + sizeof(SuArinc429F0_Data);

                                    enStatus = enI106_Decode_NextArinc429F0(&psuCurrMsg);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;

                            }
                                break;
                            case I106CH10_DTYPE_DISCRETE:
                            {
                                SuDiscreteF1_CurrMsg  psuCurrMsg;
                                SuTimeRef             psuTimeRef;

                                enStatus = enI106_Decode_FirstDiscreteF1(&objNextSuI106Ch10Header, pcBuffer, &psuCurrMsg,&psuTimeRef);

                                if(enStatus != I106_OK)
                                    break;

                                while(true)
                                {
                                    memcpy_s(&pcwBuffer[p_BufferSize],p_BufferSize+sizeof(psuCurrMsg.uDiscreteData),
                                             &psuCurrMsg.uDiscreteData,p_BufferSize+sizeof(psuCurrMsg.uDiscreteData));
                                    p_BufferSize = p_BufferSize + sizeof(psuCurrMsg.uDiscreteData);

                                    enStatus = enI106_Decode_NextDiscreteF1(&objNextSuI106Ch10Header,&psuCurrMsg,&psuTimeRef);

                                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                        goto ReleaseMemory;

                                    if(enStatus != I106_OK)
                                        break;
                                }

                                memcpy_s(&l_chBuffer[nItem][l_chOffset[nItem]],p_BufferSize,&pcwBuffer[0],p_BufferSize);
                                l_chOffset[nItem] = l_chOffset[nItem] + p_BufferSize;

                            }
                                break;
                            default:
                                break;
                            }

                            while(l_chOffset[nItem] >= MAX_PACKET_SIZE && !pLocThreadParameter->stThreadParameter->bAbort)
                            {
                                while(pLocThreadParameter->stThreadParameter->WriteEmptyQueue.IsEmpty() && !pLocThreadParameter->stThreadParameter->bAbort)
                                {
                                    Sleep(1);
                                }

                                if(pLocThreadParameter->stThreadParameter->bAbort == true)
                                    goto ReleaseMemory;

                                OVERLAPPED *process = NULL;
                                process = pLocThreadParameter->stThreadParameter->WriteEmptyQueue.Remove();
                                DWORD Index = (DWORD)(process - &pLocThreadParameter->stThreadParameter->WriteNode[0]);

                                memset(&pLocThreadParameter->stThreadParameter->WriteNode[Index],0,sizeof(OVERLAPPED));
                                memcpy_s(&pLocThreadParameter->stThreadParameter->stCH_Buffer.Buffers[Index][0],MAX_PACKET_SIZE,&l_chBuffer[nItem][0],MAX_PACKET_SIZE);
                                pLocThreadParameter->stThreadParameter->stCH_Buffer.BufferSize[Index] = MAX_PACKET_SIZE;
                                pLocThreadParameter->stThreadParameter->stCH_Buffer.Ch_ID[Index]=objNextSuI106Ch10Header.uChID;

                                li.QuadPart = pLocThreadParameter->WriteOffset[nItem];
                                pLocThreadParameter->stThreadParameter->WriteNode[Index].Offset = li.LowPart;
                                pLocThreadParameter->stThreadParameter->WriteNode[Index].OffsetHigh = li.HighPart;

                                pLocThreadParameter->stThreadParameter->WriteQueue.Add(&pLocThreadParameter->stThreadParameter->WriteNode[Index]);
                                pLocThreadParameter->WriteOffset[nItem] = pLocThreadParameter->WriteOffset[nItem] + MAX_PACKET_SIZE;

                                l_chOffset[nItem] = l_chOffset[nItem] - MAX_PACKET_SIZE;
                                memmove_s(&l_chBuffer[nItem][0],l_chOffset[nItem],&l_chBuffer[nItem][MAX_PACKET_SIZE],l_chOffset[nItem]);
                                l_bWriteFlag = false;
                            }
                        }
                        remaining = remaining - (objNextSuI106Ch10Header.ulPacketLen-HeaderSize);
                        Offset = Offset + objNextSuI106Ch10Header.ulPacketLen-HeaderSize;
                    }
                    else
                    {
                        // header correction
                        remaining = remaining + HeaderSize;
                        Offset = Offset - HeaderSize;
                        break;
                    }

                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                        goto ReleaseMemory;
                }

                if(pLocThreadParameter->stThreadParameter->bAbort == true)
                    goto ReleaseMemory;

                pLocThreadParameter->stThreadParameter->uiProgressbarval = uint64_t(((double)l_iLength/((uint64_t)pLocThreadParameter->PrgFileSize.QuadPart))*100);
            }
            pLocThreadParameter->stThreadParameter->uiProgressbarval = uint64_t(((double)l_iLength/((uint64_t)pLocThreadParameter->PrgFileSize.QuadPart))*100);
        }

        if(pLocThreadParameter->stThreadParameter->bAbort == true)
            goto ReleaseMemory;

        if((pLocThreadParameter->ReadEnd == true) && pLocThreadParameter->ReadQueue.IsEmpty() && (pLocThreadParameter->stThreadParameter->bAbort != true))
        {
            for(int i = 0; i < pLocThreadParameter->stThreadParameter->iNoofChSelected; i++)
            {
                if(pLocThreadParameter->stThreadParameter->bAbort == true)
                    goto ReleaseMemory;

                while(l_chOffset[i] != 0 && !pLocThreadParameter->stThreadParameter->bAbort)
                {
                    while(pLocThreadParameter->stThreadParameter->WriteEmptyQueue.IsEmpty() && !pLocThreadParameter->stThreadParameter->bAbort)
                    {
                        Sleep(1);
                    }

                    if(pLocThreadParameter->stThreadParameter->bAbort == true)
                        goto ReleaseMemory;

                    int64_t BuffSize = 0;
                    if(l_chOffset[i] > l_iBufferSize)
                    {
                        BuffSize = l_iBufferSize;
                    }
                    else
                    {
                        BuffSize = l_chOffset[i];
                    }
                    OVERLAPPED *process = NULL;
                    process = pLocThreadParameter->stThreadParameter->WriteEmptyQueue.Remove();
                    DWORD Index = (DWORD)(process - &pLocThreadParameter->stThreadParameter->WriteNode[0]);
                    memset(&pLocThreadParameter->stThreadParameter->WriteNode[Index],0,sizeof(OVERLAPPED));
                    memcpy_s(&pLocThreadParameter->stThreadParameter->stCH_Buffer.Buffers[Index][0],BuffSize,&l_chBuffer[i][0],BuffSize);
                    pLocThreadParameter->stThreadParameter->stCH_Buffer.BufferSize[Index] = BuffSize;
                    pLocThreadParameter->stThreadParameter->stCH_Buffer.Ch_ID[Index] = pLocThreadParameter->stThreadParameter->ichannelList[i];
                    li.QuadPart = pLocThreadParameter->WriteOffset[i];
                    pLocThreadParameter->stThreadParameter->WriteNode[Index].Offset = li.LowPart;
                    pLocThreadParameter->stThreadParameter->WriteNode[Index].OffsetHigh = li.HighPart;
                    pLocThreadParameter->stThreadParameter->WriteQueue.Add(&pLocThreadParameter->stThreadParameter->WriteNode[Index]);
                    pLocThreadParameter->WriteOffset[i] = pLocThreadParameter->WriteOffset[i] +BuffSize;
                    l_chOffset[i] = l_chOffset[i]-BuffSize;
                }
            }
            ReleaseMutex(pLocThreadParameter->ProcessMutex);
            break;
        }
        ReleaseMutex(pLocThreadParameter->ProcessMutex);
    }

    goto ReleaseMemory;

ReleaseMemory:
    {
        for(int i=0; i<(pLocThreadParameter->NoOfReadThread +1); i++)
        {
            if(pLocThreadParameter->stThreadStatus[i].nThreadId == GetCurrentThreadId())
            {
                pLocThreadParameter->stThreadStatus[i].bStatus = true;
                break;
            }
        }

        if(pLocThreadParameter->ProcessMutex != nullptr)
            CloseHandle(pLocThreadParameter->ProcessMutex);

        printf("\nEnd of Process");

        if(InBuffer != nullptr)
        {
            delete [] (char_t *)InBuffer;
            InBuffer = nullptr;
        }

        if(pcBuffer != nullptr)
        {
            delete [] (char_t *)pcBuffer;
            pcBuffer = nullptr;
        }

        if(pcwBuffer != nullptr)
        {
            delete [] (char_t *)pcwBuffer;
            pcwBuffer = nullptr;
        }

        if(l_chBuffer != nullptr)
        {
            for(int i = 0; i < pLocThreadParameter->stThreadParameter->iNoofChSelected; i++)
            {
                if(l_chBuffer[i] != nullptr)
                {
                    delete [] (char_t *)l_chBuffer[i];
                }
                else
                {
                    break;
                }
            }

            delete [] (char_t *)l_chBuffer;
            l_chBuffer = nullptr;
        }

        if(l_chOffset != nullptr)
        {
            delete[] (int*)l_chOffset;
            l_chOffset = nullptr;
        }

        pLocThreadParameter->ProcessEnd = true;

        uint32_t l_count = 0;
        // release memory
        while((((pLocThreadParameter->stThreadParameter->WriteQueue.GetCount() > 0) &&
                (!pLocThreadParameter->stThreadParameter->WriteQueue.IsEmpty())) ||
               (pLocThreadParameter->stThreadParameter->WriteEmptyQueue.GetCount() != pLocThreadParameter->WriteQSize)) &&
              l_count < 65535)
        {
            l_count += 1;
            Sleep(1);
            if(pLocThreadParameter->stThreadParameter->bAbort == true)
                break;
        }

        bool_t l_Flag = false;
        while(!l_Flag)
        {
            l_Flag = true;
            for(int i=0; i<(pLocThreadParameter->NoOfReadThread +1); i++)
            {
                if(pLocThreadParameter->stThreadStatus[i].bStatus == false)
                {
                    l_Flag = false;
                    Sleep(5);
                    break;
                }
            }
        }

        if(pLocThreadParameter->ReadMutex != nullptr)
        {
            CloseHandle(pLocThreadParameter->ReadMutex);
            pLocThreadParameter->ReadMutex = nullptr;
        }
        pLocThreadParameter->stThreadParameter->bProcessCompleted = true;
        while(!pLocThreadParameter->stThreadParameter->bWriteExtractionCompleted)
        {
            Sleep(5);
        }

        ReleaseMemory(pLocThreadParameter);
        pLocThreadParameter->stThreadParameter->bExtractionCompleted = true;
        pLocThreadParameter->stThreadParameter->uiProgressbarval = 100;
    }

    return 1;
}

/**********************************************************************************/
/*Method Name		: ReadNextHeader                                              */
/*Purpose           : To Get the Next Packet Header information                   */
/*Parameters		: 1.Parameter - pHeader (input)                               */
/*	  				    Type      - SuI106Ch10Header                              */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 2.Parameter - InBuffer (input)                              */
/*	  				    Type      - char pointer                                  */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 3.Parameter - offset (output)                               */
/*	  				    Type      - int64_t                                       */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 4.Parameter - remaining (input)                             */
/*	  				    Type      - int64_t                                       */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 5.Parameter - HeaderSize (output)                           */
/*	  				    Type      - int64_t                                       */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: bool                                                        */
/*Description		: This function traverse to the nexp packet header and        */
/*					   retrive the information                                    */
/**********************************************************************************/
bool ReadNextHeader(SuI106Ch10Header *pHeader,char *InBuffer,int64_t *offset,int64_t *remaining,int64_t *HeaderSize)
{
    bool flag = true;
    while(1)
    {
        if((*remaining - HEADER_SIZE) >= 0)
        {
            memcpy_s(pHeader,HEADER_SIZE,&InBuffer[*offset],HEADER_SIZE);

            if((pHeader->uSync == IRIG106_SYNC) && (pHeader->uChecksum == uCalcHeaderChecksum(pHeader)))
            {
                if((pHeader->ubyPacketFlags & IDD_SEC_HEADER_FLAG) == IDD_SEC_HEADER_FLAG)
                {
                    if((*remaining - (HEADER_SIZE+SEC_HEADER_SIZE)) >= 0)
                    {
                        memcpy_s(&pHeader->abyTime[0],SEC_HEADER_SIZE,&InBuffer[*offset+HEADER_SIZE],SEC_HEADER_SIZE);

                        if(pHeader->uSecChecksum != uCalcSecHeaderChecksum(pHeader))
                        {
                            flag = false;
                            *remaining = *remaining - 1;
                            *offset = *offset + 1;
                        }
                        else
                        {
                            *HeaderSize = HEADER_SIZE + SEC_HEADER_SIZE;
                            *remaining   = *remaining - *HeaderSize;
                            *offset      = *offset + *HeaderSize;
                            flag = true;
                            break;
                        }
                    }
                    else
                    {
                        flag = false;
                        break;
                    }
                }
                else
                {
                    *HeaderSize  = HEADER_SIZE;
                    *remaining  = *remaining - *HeaderSize;
                    *offset     = *offset + *HeaderSize;
                    flag = true;
                    break;
                }
            }
            else
            {
                flag = false;
                // move to next byte
                *remaining = *remaining - 1;
                *offset = *offset + 1;
            }
        }
        else
        {
            flag = false;
            break;
        }
    }
    return flag;
}

/**********************************************************************************/
/*Method Name		: ExtractEventTxt                                             */
/*Purpose           : To Get the Event Data                                       */
/*Parameters		: 1.Parameter - p_pcwBuffer (input)                           */
/*	  				    Type      - char_t pointer                                */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 2.Parameter - p_ObjBuffer (output)                          */
/*	  				    Type      - char pointer                                  */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 3.Parameter - p_objNextSuI106Ch10Header (output)            */
/*	  				    Type      - SuI106Ch10Header                              */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 4.Parameter - pThreadId (input)                             */
/*	  				    Type      - int32_t                                       */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 5.Parameter - p_BufferSize (output)                         */
/*	  				    Type      - uint32_t                                      */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: void                                                        */
/*Description		: This function assigns the Event Data                        */
/*					   with  Header Information for text generation               */
/**********************************************************************************/
void ExtractEventTxt(char_t * p_pcwBuffer,char_t* p_ObjBuffer,SuI106Ch10Header p_objNextSuI106Ch10Header,int32_t pThreadId,uint32_t* p_BufferSize)
{
    SuEventxt event_cnt;
    SuIrig106Time_S lIrig106Time;
    uint32_t len =0;
    string sTime = "";
    char_t l_TempBuf[30];

    memset(&event_cnt,0,sizeof(SuEventxt));
    memcpy_s(&event_cnt,sizeof(SuEventxt),&p_ObjBuffer[12],sizeof(SuEventxt));
    enI106_Rel2IrigTime(pThreadId,p_objNextSuI106Ch10Header.aubyRefTime,&lIrig106Time);
    sprintf(l_TempBuf,"%s%03d",IrigTime2String(&lIrig106Time), ((lIrig106Time.ulFrac%10000)/10));

    sTime = l_TempBuf;

    memcpy(&p_pcwBuffer[len],sTime.c_str(),sTime.length());
    len += sTime.length();

    memcpy(&p_pcwBuffer[len]," ",1);
    len += 1;

    sprintf(&p_pcwBuffer[len],"%d",event_cnt.unumber);
    len += sizeof(int8_t);// bqz 12 bits

    memcpy(&p_pcwBuffer[len],"\n",1);
    len += 1;

    *p_BufferSize = len;
}

/**********************************************************************************/
/*Method Name		: ReleaseMemory                                               */
/*Purpose           : To Release the memory allocated during channel              */
/*                      data extraction                                           */
/*Parameters		: 1.Parameter - Cookie (input)                                */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: void                                                        */
/*Description		: This function deletes the read write memory allocated       */
/*                      for channel data extraction                               */
/**********************************************************************************/
void ReleaseMemory(LPVOID cookie)
{
    ST_SuLocThreadParameters *obj = reinterpret_cast<ST_SuLocThreadParameters *>(cookie);

    // check read empty queue is not empty
    while(obj->ReadEmptyQueue.GetCount()>0)
    {
        obj->ReadEmptyQueue.Remove();
    }

    // check read queue is not empty
    while(obj->ReadQueue.GetCount()>0)
    {
        obj->ReadQueue.Remove();
    }

    // check read Buffer is not null
    if(obj->Buf.Buffers!=nullptr)
    {
        for(int nItem=0 ; nItem< obj->ReadQSize; nItem++)
        {
            if(obj->Buf.Buffers[nItem]!=nullptr)
            {
                delete [] obj->Buf.Buffers[nItem];
            }
            else
            {
                break;
            }
        }
        delete [] obj->Buf.Buffers;
        obj->Buf.Buffers= nullptr;
    }

    // check read BufferSize is not null
    if(obj->Buf.BufferSize!=nullptr)
    {
        delete [] obj->Buf.BufferSize;
        obj->Buf.BufferSize = nullptr;
    }

    // check Write offset is not null
    if(obj->WriteOffset!=nullptr)
    {
        delete [] obj->WriteOffset;
        obj->WriteOffset = nullptr;
    }

    // check write Buffer is not null
    if(obj->stThreadParameter->stCH_Buffer.Buffers!=nullptr)
    {
        for(int nItem=0 ; nItem< obj->WriteQSize; nItem++)
        {
            if(obj->stThreadParameter->stCH_Buffer.Buffers[nItem]!=nullptr)
            {
                delete [] obj->stThreadParameter->stCH_Buffer.Buffers[nItem];
            }
            else
            {
                break;
            }
        }
        delete [] obj->stThreadParameter->stCH_Buffer.Buffers;
        obj->stThreadParameter->stCH_Buffer.Buffers= nullptr;
    }

    // check write BufferSize is not null
    if(obj->stThreadParameter->stCH_Buffer.BufferSize!=nullptr)
    {
        delete [] obj->stThreadParameter->stCH_Buffer.BufferSize;
        obj->stThreadParameter->stCH_Buffer.BufferSize = nullptr;
    }

    // check write chid is not null
    if(obj->stThreadParameter->stCH_Buffer.Ch_ID!=nullptr)
    {
        delete [] obj->stThreadParameter->stCH_Buffer.Ch_ID;
        obj->stThreadParameter->stCH_Buffer.Ch_ID = nullptr;
    }

    // check Group affinity is not null
    if(obj->stThreadParameter->GrpAffinity != nullptr)
    {
        delete [](ST_SuAffinity*) obj->stThreadParameter->GrpAffinity;
        obj->stThreadParameter->GrpAffinity= nullptr;
    }

    if(obj->NodesToRead!=nullptr)
    {
        delete[] obj->NodesToRead;
        obj->NodesToRead= nullptr;
    }

    if(obj->NodesToWrite!=nullptr)
    {
        delete[] obj->NodesToWrite;
        obj->NodesToWrite= nullptr;
    }

    if(obj->stThreadStatus != nullptr)
    {
        delete [] obj->stThreadStatus;
        obj->stThreadStatus = nullptr;
    }
}

