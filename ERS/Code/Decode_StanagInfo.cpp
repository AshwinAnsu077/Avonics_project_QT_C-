/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : Decode_Stanaginfo.cpp                                            */
/*                                                                                */
/* Description : This is used to Decode the Stanag inforamation from              */
/*               Cartridge / Archive / Ch10 file                                  */
/**********************************************************************************/

#include "Decode_StanagInfo.h"
#include<tchar.h>
#include <Psapi.h>

extern STReturn G_STReturn;
int (*f_ptr)(const void *pIndex1,const void *pIndex2);


/**********************************************************************************/
/*Method Name		: DecodeFileInfo                                              */
/*Purpose           : To Decode the Records present in a Directory Block          */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pBlkSize (input)                              */
/*	  				    Type      - uint32_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - asuFileEntry (output)                         */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 4.Parameter - pIsCh10 (input)                               */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 5.Parameter - pFillFileInfo (input)                         */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function gets file information from the selected       */
/*					  directory                                                   */
/**********************************************************************************/
int DecodeFileInfo(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,bool pIsCh10,bool pFillFileInfo)
{
    char l_temp[MAX_PATH];
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;
    uint32_t l_BlkSize = pBlkSize;
    DWORD_t noBytesRead = 0;
    BOOL l_bResult  = FALSE;
    char_t *pCGDataBuff = nullptr;
    pCGDataBuff = new (std::nothrow) char_t [MAX_TMATS_PACKET_SIZE];

    if(pCGDataBuff == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return K_RETURN_NO_MEMORY;
    }

    l_FileptrSeekpos.QuadPart = asuFileEntry->uFileStart * l_BlkSize;
    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
    l_bResult = ReadFile(pHandleMedia, pCGDataBuff, l_BlkSize, &noBytesRead, nullptr);

    if(l_Fileptrpos.QuadPart == l_FileptrSeekpos.QuadPart && l_bResult && noBytesRead == l_BlkSize)
    {
        SuI106Ch10Header l_objSuHeader;
        memset(&l_objSuHeader,0,sizeof(SuI106Ch10Header));
        memcpy(&l_objSuHeader, pCGDataBuff, HEADER_SIZE);

        if((l_objSuHeader.uSync == IRIG106_SYNC)&&(l_objSuHeader.uChID == IDD_CH_ID_ZERO)
                && (l_objSuHeader.uChecksum == uCalcHeaderChecksum(&l_objSuHeader)) &&
                (l_objSuHeader.ubyDataType == I106CH10_DTYPE_COMPUTER_1))
        {
            float l_fblockSize = 0;
            uint32_t HeaderSize = 0;
            uint32_t uiLength = 0;
            uint8_t uiBlockSize = 0;
            EnI106Status status;
            SuTmatsInfo l_objSuTmatsInfo;
            SuTmatsInfo *objSuTmatsInfoPtr = nullptr;

            l_objSuTmatsInfo.psuFirstMemBlock = nullptr;
            memset(&l_objSuTmatsInfo,0,sizeof(SuTmatsInfo));
            objSuTmatsInfoPtr = &l_objSuTmatsInfo;

            if((l_objSuHeader.ubyPacketFlags & IDD_SEC_HEADER_FLAG) == IDD_SEC_HEADER_FLAG)
            {
                memcpy_s(&l_objSuHeader.abyTime[0],SEC_HEADER_SIZE, pCGDataBuff+HEADER_SIZE, SEC_HEADER_SIZE);
                HeaderSize = HEADER_SIZE + SEC_HEADER_SIZE;
            }
            else
            {
                HeaderSize = HEADER_SIZE ;
            }

            uiLength = (l_objSuHeader.ulPacketLen - HeaderSize);
            l_fblockSize = (l_objSuHeader.ulPacketLen / float(l_BlkSize));
            uiBlockSize = (uint8_t)ceil(l_fblockSize);

            l_FileptrSeekpos.QuadPart = asuFileEntry->uFileStart * l_BlkSize;
            SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
            l_bResult = ReadFile(pHandleMedia, pCGDataBuff, uiBlockSize*l_BlkSize, &noBytesRead, nullptr);

            if(l_Fileptrpos.QuadPart==l_FileptrSeekpos.QuadPart && l_bResult && noBytesRead == uiBlockSize*l_BlkSize)
            {
                status = enI106_Decode_Tmats(&l_objSuHeader, &pCGDataBuff[HeaderSize], &l_objSuTmatsInfo);
                if(status != I106_OK)
                {
                    if(pCGDataBuff != nullptr)
                    {
                        delete []  (char_t *)pCGDataBuff;
                        pCGDataBuff = nullptr;
                    }

                    G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
                    return K_RETURN_CODE_FAIL;
                }
                if (toupper(l_objSuTmatsInfo.psuFirstGRecord->psuFirstGDataSource->psuRRecord->suRecordingIndex.szEnabled[0]) == 'T')
                {
                    asuFileEntry->stSuFileInfo.bIndexEnabled = true;
                }

                if(!pFillFileInfo)
                {
                    memcpy(&asuFileEntry->stSuFileInfo.stFlightInfo.uAircraftID[0],"      ",AIRCRAFT_ID_SIZE);
                    memcpy(&asuFileEntry->stSuFileInfo.stFlightInfo.uPilotID[0], "      ",PILOT_ID_SIZE);
                    asuFileEntry->stSuFileInfo.stFlightInfo.uCode = ' ';
                    memcpy(&asuFileEntry->stSuFileInfo.stFlightInfo.uFlightID[0], "    ",FLIGHT_ID_SIZE);

                    std::string strTemp =  l_objSuTmatsInfo.psuFirstGRecord->szProgramName;
                    int pos = strTemp.find('_');
                    if(pos >= 0)
                    {
                        int len = strlen(l_objSuTmatsInfo.psuFirstGRecord->szProgramName)-pos;
                        memcpy_s(&asuFileEntry->stSuFileInfo.stFlightInfo.uAircraftID[0],pos,&l_objSuTmatsInfo.psuFirstGRecord->szProgramName[0],pos);
                        memcpy_s(&asuFileEntry->stSuFileInfo.stFlightInfo.uPilotID[0],len,&l_objSuTmatsInfo.psuFirstGRecord->szProgramName[pos+1],len);
                    }
                    else
                    {
                        memcpy(&asuFileEntry->stSuFileInfo.stFlightInfo.uAircraftID[0],"------",AIRCRAFT_ID_SIZE);
                        memcpy(&asuFileEntry->stSuFileInfo.stFlightInfo.uPilotID[0], "------",PILOT_ID_SIZE);
                    }

                    strTemp =  l_objSuTmatsInfo.psuFirstGRecord->szTestItem;
                    pos = strTemp.find('_');
                    if(pos >= 0)
                    {
                        int len = strlen(l_objSuTmatsInfo.psuFirstGRecord->szTestItem)-pos;
                        memcpy_s(&asuFileEntry->stSuFileInfo.stFlightInfo.uCode,pos,&l_objSuTmatsInfo.psuFirstGRecord->szTestItem[0],pos);
                        memcpy_s(&asuFileEntry->stSuFileInfo.stFlightInfo.uFlightID[0],len,&l_objSuTmatsInfo.psuFirstGRecord->szTestItem[pos+1],len);
                    }
                    else
                    {
                        asuFileEntry->stSuFileInfo.stFlightInfo.uCode = '-';
                        memcpy(&asuFileEntry->stSuFileInfo.stFlightInfo.uFlightID[0], "----",FLIGHT_ID_SIZE);
                    }
                }

                SuRDataSource                *pSuRDataSource = nullptr;
                pSuRDataSource = objSuTmatsInfoPtr->psuFirstRRecord->psuFirstDataSource;
                asuFileEntry->stSuFileInfo.SuPCMDataSource = nullptr;

                while(pSuRDataSource != nullptr)
                {
                    if(pSuRDataSource->szEnabled != nullptr)
                    {
                        if(strcmp(pSuRDataSource->szEnabled,"T") == 0)
                        {
                            ST_SumatsInformation stSumatsInformation;
                            strcpy(stSumatsInformation.szDataSourceID,pSuRDataSource->szDataSourceID);
                            stSumatsInformation.iIndex = pSuRDataSource->iIndex;
                            strcpy(stSumatsInformation.szChannelDataType, pSuRDataSource->szChannelDataType);
                            stSumatsInformation.bEnabled = true;

                            if(pFillFileInfo)
                            {
                                if(strcmp(pSuRDataSource->szChannelDataType, "PCMIN") == 0)
                                {
                                    asuFileEntry->stSuFileInfo.SuPCMDataSource = new (std::nothrow) SuRDataSource;

                                    if(asuFileEntry->stSuFileInfo.SuPCMDataSource == nullptr)
                                    {
                                        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
                                        return K_RETURN_NO_MEMORY;
                                    }
                                    asuFileEntry->stSuFileInfo.SuPCMDataSource = pSuRDataSource;
                                }
                                asuFileEntry->stSuFileInfo.stSumatsInformation.push_back(stSumatsInformation);
                            }
                            else
                            {
                                asuFileEntry->stSuFileInfo.uSizeofSumats = asuFileEntry->stSuFileInfo.uSizeofSumats + 1;
                            }
                        }
                    }
                    pSuRDataSource = pSuRDataSource->psuNext;
                }
            }
            else
            {
                if(pCGDataBuff != nullptr)
                {
                    delete []  (char_t *)pCGDataBuff;
                    pCGDataBuff = nullptr;
                }

                G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
                DWORD err = GetLastError();
                if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
                {
                    return K_RETURN_DEVICE_NOT_EXIST;
                }
                return K_RETURN_CODE_FAIL;
            }
        }
        else
        {
            if(pCGDataBuff != nullptr)
            {
                delete []  (char_t *)pCGDataBuff;
                pCGDataBuff = nullptr;
            }

            if(l_objSuHeader.uSync != IRIG106_SYNC)
            {
                if(!pFillFileInfo)
                {
                    sprintf(l_temp,"WARNING::Improper File Entry, could not find Packet Sync Pattern at the File Start Address %lld for the File Entry %s\n\r",asuFileEntry->uFileStart*l_BlkSize,asuFileEntry->achFileName);
                    G_STReturn.carrLog->append(l_temp);
                }
                return K_RETURN_CODE_SYNC_PATERN_NOT_FOUND;
            }

            if(l_objSuHeader.uChID != IDD_CH_ID_ZERO || l_objSuHeader.ubyDataType != I106CH10_DTYPE_COMPUTER_1)
            {
                if(!pFillFileInfo)
                {
                    sprintf(l_temp,"WARNING::Could not find CG Packet Format 1 at File Start Address %lld for the File Entry %s\n\r",asuFileEntry->uFileStart*l_BlkSize,asuFileEntry->achFileName);
                    G_STReturn.carrLog->append(l_temp);
                }
                return K_RETURN_CODE_CGPACKET_NOT_FOUND;
            }

            if(l_objSuHeader.uChecksum != uCalcHeaderChecksum(&l_objSuHeader))
            {
                if(!pFillFileInfo)
                {
                    sprintf(l_temp,"WARNING::Improper CG Packet Header Checksum for the File Entry %s\n\r",asuFileEntry->achFileName);
                    G_STReturn.carrLog->append(l_temp);
                }
                return K_RETURN_CODE_IMPROPER_CGPACKET_CHECKSUM;
            }
            /*if(l_objSuHeader.ubyDataType != I106CH10_DTYPE_COMPUTER_1)
            {
            G_STReturn.carrLog->append("WARNING::First packet is not Computer Generated Packet, Format 1");
            return K_RETURN_CODE_CGPACKET_FORMAT_MISMATCH;
            }*/
        }
    }
    else
    {
        if(pCGDataBuff != nullptr)
        {
            delete []  (char_t *)pCGDataBuff;
            pCGDataBuff = nullptr;
        }
        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");

        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return K_RETURN_DEVICE_NOT_EXIST;
        }
        return K_RETURN_CODE_READ_ERROR;
    }

    if(pCGDataBuff != nullptr)
    {
        delete []  (char_t *)pCGDataBuff;
        pCGDataBuff = nullptr;
    }
    return K_RETURN_CODE_SUCCESSFUL;
}

/**********************************************************************************/
/*Method Name		: DecodeStartEndTime                                          */
/*Purpose           : To Get the Start and End Time of the Records                */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pBlkSize (input)                              */
/*	  				    Type      - uint32_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - asuFileEntry (output)                         */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 4.Parameter - pIsCh10 (input)                               */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 5.Parameter - pFillFileInfo (input)                         */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function gets file Start and End time                  */
/**********************************************************************************/
int DecodeStartEndTime(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,bool pIsCh10,bool pFillFileInfo)
{
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;

    char_t l_temp[MAX_PATH];
    char_t *InBuffer = NULL;
    InBuffer = new (std::nothrow)char_t[FOUR_MB*4];

    if(InBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return K_RETURN_NO_MEMORY;
    }

    SuIrig106Time  IrigTime;
    SuI106Ch10Header pHeader;
    memset(&pHeader,0,sizeof(SuI106Ch10Header));
    memset(&asuFileEntry->stSuFileInfo.StartDatation,0,sizeof(STDatation));
    memset(&asuFileEntry->stSuFileInfo.EndDatation,0,sizeof(STDatation));

    BOOL l_ReadFlag		= TRUE;
    BOOL l_bResult		= FALSE;
    int64_t offset		= 0;
    DWORD_t noBytesRead	= 0;
    int64_t remaining	= 0;
    BOOL l_bIndexFlag = FALSE;

    int64_t l_uFileEndAddr = ((asuFileEntry->uFileBlkCnt + asuFileEntry->uFileStart) * pBlkSize);
    l_FileptrSeekpos.QuadPart = asuFileEntry->uFileStart * pBlkSize;
    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);

    //if(l_uFileEndAddr >= (FOUR_MB * 4))
    if(asuFileEntry->uFileBlkCnt * pBlkSize >= (FOUR_MB * 4))
    {
        l_bResult = ReadFile(pHandleMedia, InBuffer, (FOUR_MB * 4), &noBytesRead, nullptr);
    }
    else
    {
        l_bResult = ReadFile(pHandleMedia, InBuffer,(DWORD) (asuFileEntry->uFileBlkCnt * pBlkSize), &noBytesRead, nullptr);
    }

    if((l_Fileptrpos.QuadPart == l_FileptrSeekpos.QuadPart) && l_bResult && noBytesRead > 0)
    {
        remaining = noBytesRead;

        while(((remaining - HEADER_SIZE) >= 0) && l_ReadFlag)
        {
            memcpy_s(&pHeader,HEADER_SIZE,&InBuffer[offset],HEADER_SIZE);
            if((pHeader.uSync == 0xEB25) && (pHeader.ubyDataType == I106CH10_DTYPE_IRIG_TIME) && (pHeader.uChecksum == uCalcHeaderChecksum(&pHeader)))
            {
                IrigTime.ulFrac = 0L;
                IrigTime.ulSecs = 0L;
                uint32_t uDataLen = pHeader.ulDataLen;
                char_t *pcBuffer;
                pcBuffer = new (std::nothrow) char_t [uDataLen];

                if(pcBuffer == nullptr)
                {
                    G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
                    return K_RETURN_NO_MEMORY;
                }

                memcpy_s(pcBuffer,uDataLen,&InBuffer[offset+HEADER_SIZE],uDataLen);
                enI106_Decode_TimeF1(&pHeader, pcBuffer, &IrigTime);
                enI106_SetRelTime(1,&IrigTime,pHeader.aubyRefTime);
                struct tm     * psuTmTime;

                // Convert IRIG time into it's components
                psuTmTime = gmtime((time_t *)&(IrigTime.ulSecs));
                asuFileEntry->stSuFileInfo.StartDatation.DayOfYear = psuTmTime->tm_yday+1;
                asuFileEntry->stSuFileInfo.StartDatation.Hour = psuTmTime->tm_hour;
                asuFileEntry->stSuFileInfo.StartDatation.Minute = psuTmTime->tm_min;
                if(psuTmTime->tm_sec <=0)
                {
                    if(asuFileEntry->stSuFileInfo.StartDatation.Minute !=1)
                    {
                        asuFileEntry->stSuFileInfo.StartDatation.Minute -=1;
                    }
                    else
                    {
                        asuFileEntry->stSuFileInfo.StartDatation.Minute = 59;
                        if(asuFileEntry->stSuFileInfo.StartDatation.Hour !=1)
                        {
                            asuFileEntry->stSuFileInfo.StartDatation.Hour -=1;
                        }
                        else
                        {
                            asuFileEntry->stSuFileInfo.StartDatation.Hour = 23;
                            if(asuFileEntry->stSuFileInfo.StartDatation.DayOfYear <= 1)
                            {
                                asuFileEntry->stSuFileInfo.StartDatation.DayOfYear = 365;
                            }
                            else
                            {
                                asuFileEntry->stSuFileInfo.StartDatation.DayOfYear -= 1;
                            }
                        }
                    }
                    asuFileEntry->stSuFileInfo.StartDatation.Second = 59;
                }
                else
                {
                    asuFileEntry->stSuFileInfo.StartDatation.Second = psuTmTime->tm_sec-1;
                }

                asuFileEntry->stSuFileInfo.StartDatation.MilliSecond = IrigTime.ulFrac / 10000;
                l_ReadFlag = false;

                delete []  (char_t *)pcBuffer;
                pcBuffer = nullptr;
            }
            else
            {
                offset = offset + 1;
                remaining = remaining - 1;
            }
            if((remaining - HEADER_SIZE) < 0)
            {
                asuFileEntry->stSuFileInfo.StartDatation.DayOfYear = 0;
                asuFileEntry->stSuFileInfo.StartDatation.Hour = 0;
                asuFileEntry->stSuFileInfo.StartDatation.Minute = 0;
                asuFileEntry->stSuFileInfo.StartDatation.Second = 0;
                asuFileEntry->stSuFileInfo.StartDatation.MilliSecond = 0;
                if(!pFillFileInfo)
                {
                    sprintf(l_temp,"WARNING::Unable to find Start Time within 16Mb for the File Entry %s\n\r",asuFileEntry->achFileName);
                    G_STReturn.carrLog->append(l_temp);
                }
                l_ReadFlag = false;
                break;
            }
        }
    }
    else
    {
        delete []  (char_t *)InBuffer;
        InBuffer = nullptr;

        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return K_RETURN_DEVICE_NOT_EXIST;
        }
        return K_RETURN_CODE_FAIL;
    }

    if(pIsCh10)
    {
        l_uFileEndAddr = asuFileEntry->uFileSize;
    }
    else
    {
        l_uFileEndAddr = ((asuFileEntry->uFileBlkCnt + asuFileEntry->uFileStart) * pBlkSize);
    }

    if(l_uFileEndAddr >= (FOUR_MB * 4))
    {
        l_FileptrSeekpos.QuadPart = l_uFileEndAddr - (FOUR_MB * 4);
        SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
        l_bResult = ReadFile(pHandleMedia, InBuffer, (FOUR_MB * 4), &noBytesRead, nullptr);
    }
    else
    {
        l_FileptrSeekpos.QuadPart = asuFileEntry->uFileStart * pBlkSize;
        SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
        l_bResult = ReadFile(pHandleMedia, InBuffer,(DWORD) (asuFileEntry->uFileBlkCnt * pBlkSize), &noBytesRead, nullptr);
    }

    if(!l_bResult||noBytesRead <= 0)
    {
        delete []  (char_t *)InBuffer;
        InBuffer = nullptr;

        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return K_RETURN_DEVICE_NOT_EXIST;
        }
        return K_RETURN_CODE_FAIL;
    }

    l_ReadFlag = true;
    offset = noBytesRead - HEADER_SIZE;
    remaining = noBytesRead - HEADER_SIZE;

    if(l_Fileptrpos.QuadPart == l_FileptrSeekpos.QuadPart && l_bResult)
    {
        while(((remaining - HEADER_SIZE) >= 0) && l_ReadFlag)
        {
            memcpy_s(&pHeader,HEADER_SIZE,&InBuffer[offset],HEADER_SIZE);
            if((pHeader.uSync == 0xEB25) && (pHeader.ubyDataType == I106CH10_DTYPE_IRIG_TIME) && (pHeader.uChecksum == uCalcHeaderChecksum(&pHeader)))
            {
                IrigTime.ulFrac = 0L;
                IrigTime.ulSecs = 0L;
                enI106_Rel2IrigTime(1,pHeader.aubyRefTime,&IrigTime);

                struct tm     * psuTmTime;
                // Convert IRIG time into it's components
                psuTmTime = gmtime((time_t *)&(IrigTime.ulSecs));
                asuFileEntry->stSuFileInfo.EndDatation.DayOfYear=psuTmTime->tm_yday+1;
                asuFileEntry->stSuFileInfo.EndDatation.Hour = psuTmTime->tm_hour;
                asuFileEntry->stSuFileInfo.EndDatation.Minute = psuTmTime->tm_min;
                asuFileEntry->stSuFileInfo.EndDatation.Second = psuTmTime->tm_sec+1;
                asuFileEntry->stSuFileInfo.EndDatation.MilliSecond = IrigTime.ulFrac / 10000;

                if(asuFileEntry->stSuFileInfo.EndDatation.Second >= 60)
                {
                    asuFileEntry->stSuFileInfo.EndDatation.Second -= 60;

                    asuFileEntry->stSuFileInfo.EndDatation.Minute += 1;

                    if(asuFileEntry->stSuFileInfo.EndDatation.Minute >= 60)
                    {
                        asuFileEntry->stSuFileInfo.EndDatation.Minute -= 60;

                        asuFileEntry->stSuFileInfo.EndDatation.Hour += 1;

                        if(asuFileEntry->stSuFileInfo.EndDatation.Hour >=24)
                        {
                            asuFileEntry->stSuFileInfo.EndDatation.Hour -= 24;

                            asuFileEntry->stSuFileInfo.EndDatation.DayOfYear += 1;

                            if(asuFileEntry->stSuFileInfo.EndDatation.DayOfYear >=365)
                            {
                                asuFileEntry->stSuFileInfo.EndDatation.DayOfYear -= 365;
                            }
                        }
                    }

                }
                l_ReadFlag = false;
            }
            else
            {
                if(asuFileEntry->stSuFileInfo.bIndexEnabled)
                {
                    if(pHeader.uSync == 0xEB25 && l_bIndexFlag == FALSE)
                    {
                        if( (pHeader.uChID==0) && (pHeader.ubyDataType==I106CH10_DTYPE_RECORDING_INDEX) &&
                                (pHeader.uChecksum == uCalcHeaderChecksum(&pHeader)))
                        {
                            EnI106Status status;
                            char_t *pBuffer = nullptr;
                            SuIndex_CurrMsg  psuMsg;

                            pBuffer = new (std::nothrow) char_t[pHeader.ulDataLen];

                            if(pBuffer == nullptr)
                            {
                                G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
                                return K_RETURN_NO_MEMORY;
                            }

                            memcpy(pBuffer,&InBuffer[offset + HEADER_SIZE] ,pHeader.ulDataLen);
                            status = enI106_Decode_FirstIndex(&pHeader,pBuffer,&psuMsg);

                            if(status != I106_INDEX_ROOT)
                            {
                                if(!pFillFileInfo)
                                {
                                    sprintf(l_temp,"WARNING::Last Packet is not a Root Index Packet for the File Entry %s\n\r",asuFileEntry->achFileName);
                                    G_STReturn.carrLog->append(l_temp);
                                }
                                asuFileEntry->stSuFileInfo.bIndexEnabled = false;
                            }

                            delete [](char_t*) pBuffer;
                            pBuffer = nullptr;
                        }
                        else
                        {
                            if( (pHeader.uChID != 0) || (pHeader.ubyDataType != I106CH10_DTYPE_RECORDING_INDEX))
                            {
                                if(!pFillFileInfo)
                                {
                                    sprintf(l_temp,"WARNING::Last Packet is not a Index Packet for the File Entry %s\n\r",asuFileEntry->achFileName);
                                    G_STReturn.carrLog->append(l_temp);
                                }
                                asuFileEntry->stSuFileInfo.bIndexEnabled = false;
                            }
                            else
                            {
                                if(!pFillFileInfo)
                                {
                                    sprintf(l_temp,"WARNING::Improper Index packet header checksum for the File Entry %s\n\r",asuFileEntry->achFileName);
                                    G_STReturn.carrLog->append(l_temp);
                                }
                                asuFileEntry->stSuFileInfo.bIndexEnabled = false;
                            }
                        }

                        l_bIndexFlag = TRUE;
                    }
                }
                offset = offset - 1;
                remaining = remaining - 1;
            }
            if((remaining - HEADER_SIZE) < 0)
            {
                asuFileEntry->stSuFileInfo.EndDatation.DayOfYear = 0;
                asuFileEntry->stSuFileInfo.EndDatation.Hour = 0;
                asuFileEntry->stSuFileInfo.EndDatation.Minute = 0;
                asuFileEntry->stSuFileInfo.EndDatation.Second = 0;
                asuFileEntry->stSuFileInfo.EndDatation.MilliSecond = 0;
                if(!pFillFileInfo)
                {
                    sprintf(l_temp,"WARNING::Unable to find End Time within 16Mb for the File Entry %s\n\r",asuFileEntry->achFileName);
                    G_STReturn.carrLog->append(l_temp);
                }
                l_ReadFlag = false;
                break;
            }
        }
    }
    else
    {
        delete []  (char_t *)InBuffer;
        InBuffer= nullptr;

        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return K_RETURN_DEVICE_NOT_EXIST;
        }
        return K_RETURN_CODE_FAIL;
    }

    delete []  (char_t *)InBuffer;
    InBuffer= nullptr;

    return K_RETURN_CODE_SUCCESSFUL;
}

/**********************************************************************************/
/*Method Name		: DecodeIndexPacket                                           */
/*Purpose           : To Decode the Index packets present in a Record             */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pBlkSize (input)                              */
/*	  				    Type      - uint32_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - asuFileEntry (output)                         */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 4.Parameter - pIsCh10 (input)                               */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 5.Parameter - pFillFileInfo (input)                         */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function gets file Index information                   */
/**********************************************************************************/
int DecodeIndexPacket(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,bool pIsCh10,bool pFillFileInfo)
{
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;
    SuI106Ch10Header l_suHeader;

    EnI106Status enStatus = I106_OK;
    uint64_t l_uBlkSize = 0;
    uint64_t l_uFileStartAddr = 0;
    uint64_t l_uFileEndAddr = 0;
    uint64_t l_uEndAddr = 0;
    int64_t l_uNextRootIndexOffset = 0;
    int64_t l_uCurRootIndexOffset = 0;
    int64_t l_offset = 0;
    int64_t l_remaining = 0;
    DWORD_t l_noBytesRead = 0;
    BOOL l_ReadFlag = TRUE;
    char_t *l_InBuffer;

    l_uBlkSize = pBlkSize;

    l_InBuffer = new (std::nothrow)char_t[FOUR_MB*4];

    if(l_InBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return K_RETURN_NO_MEMORY;
    }

    l_uFileStartAddr = asuFileEntry->uFileStart * l_uBlkSize;
    //l_FileptrSeekpos.QuadPart   = (asuFileEntry->uFileBlkCnt * l_uBlkSize) + l_uFileStartAddr;
    ////////////Setting Current File Position to File Start Address/////////////////////
    if(pIsCh10)
    {
        l_uFileEndAddr = asuFileEntry->uFileSize;
    }
    else
    {
        l_uFileEndAddr   = (asuFileEntry->uFileBlkCnt * l_uBlkSize) + l_uFileStartAddr;
    }

    l_FileptrSeekpos.QuadPart = l_uFileEndAddr;
    l_uEndAddr = l_uFileEndAddr;
    if(l_uFileEndAddr != 0)
    {
        if(l_uFileEndAddr >= (FOUR_MB * 4))
        {
            l_FileptrSeekpos.QuadPart = l_FileptrSeekpos.QuadPart - (FOUR_MB * 4);
            SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
            l_ReadFlag = ReadFile(pHandleMedia, l_InBuffer, (FOUR_MB * 4), &l_noBytesRead, nullptr);
        }
        else
        {
            l_FileptrSeekpos.QuadPart = l_uFileStartAddr;
            SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
            l_FileptrSeekpos.QuadPart = asuFileEntry->uFileBlkCnt * pBlkSize;
            l_ReadFlag = ReadFile(pHandleMedia, l_InBuffer,(DWORD) l_FileptrSeekpos.QuadPart, &l_noBytesRead, nullptr);
        }

        if(!l_ReadFlag||l_noBytesRead <= 0)
        {

            delete []  (char_t *)l_InBuffer;
            l_InBuffer = nullptr;

            G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
            DWORD err = GetLastError();
            if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
            {
                return K_RETURN_DEVICE_NOT_EXIST;
            }
            return K_RETURN_CODE_FAIL;
        }

        l_remaining = l_noBytesRead;
        l_offset = l_remaining - HEADER_SIZE;

        while(((l_remaining - HEADER_SIZE) >= 0) && l_ReadFlag )
        {
            memcpy_s(&l_suHeader,HEADER_SIZE,&l_InBuffer[l_remaining-HEADER_SIZE],HEADER_SIZE);

            if(l_suHeader.uSync == IRIG106_SYNC && l_suHeader.uChID == IDD_CH_ID_ZERO &&
                    l_suHeader.ubyDataType == I106CH10_DTYPE_RECORDING_INDEX && l_suHeader.uChecksum == uCalcHeaderChecksum(&l_suHeader))
            {
                l_remaining = l_remaining - HEADER_SIZE;
                l_uEndAddr = l_uEndAddr - HEADER_SIZE;

                l_uCurRootIndexOffset = l_uEndAddr-l_uFileStartAddr;

                while(true)
                {
                    // Process the root packet at the given offset
                    enStatus = Process_Root_Index_Packet(pHandleMedia,pBlkSize,asuFileEntry,l_uCurRootIndexOffset,l_uNextRootIndexOffset,pFillFileInfo);

                    // Check for exit conditions
                    if (enStatus != I106_OK || l_uCurRootIndexOffset == l_uNextRootIndexOffset)
                        break;

                    // Not done so setup for the next root index packet
                    l_uCurRootIndexOffset = l_uNextRootIndexOffset;
                }
                l_ReadFlag = false;
                break;
            }
            else
            {
                //offset
                l_remaining = l_remaining - 1;
                l_uEndAddr = l_uEndAddr - 1;
            }
        }
    }

    delete []  (char_t *)l_InBuffer;
    l_InBuffer = nullptr;

    if(enStatus == I106_OPEN_ERROR)
        return K_RETURN_DEVICE_NOT_EXIST;
    else if(enStatus == I106_BUFFER_TOO_SMALL)
        return K_RETURN_NO_MEMORY;
    else
        return 1;
}

/**********************************************************************************/
/*Method Name		: Process_Root_Index_Packet                                   */
/*Purpose           : To Decode the Root Index packets present in a Record        */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pBlkSize (input)                              */
/*	  				    Type      - uint32_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - asuFileEntry (output)                         */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 4.Parameter - pRootIndexOffset (input)                      */
/*	  				    Type      - uint16_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 5.Parameter - uNextRootIndexOffset (output)                 */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 6.Parameter - pFillFileInfo (input)                         */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function gets file Root Index information              */
/**********************************************************************************/
EnStatus Process_Root_Index_Packet(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,int64_t pRootIndexOffset,int64_t &uNextRootIndexOffset,bool pFillFileInfo)
{
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;
    EnI106Status  enStatus = I106_OK;
    int64_t l_dataBuffersize = 0;
    uint32_t l_uDataLen = 0;
    int64_t l_diffOffset = 0;
    int64_t l_nodeoffset = 0;
    int64_t l_uBlkSize = pBlkSize;
    int64_t l_NodeIndexOffset = 0;
    DWORD l_noBytesRead = 0;
    int64_t l_buffersize = l_uBlkSize*2;
    char_t *l_ReadBuffer;
    char_t *l_PktBuffer;
    BOOL l_ReadFlag = FALSE;
    SuI106Ch10Header l_suHeader;
    SuIndex_CurrMsg  l_suMsg;

    if ((pRootIndexOffset % l_uBlkSize) == 0)
    {
        l_nodeoffset = pRootIndexOffset;
    }
    else
    {
        l_nodeoffset = pRootIndexOffset / l_uBlkSize;
        l_nodeoffset = l_nodeoffset * l_uBlkSize;
        l_diffOffset = pRootIndexOffset - l_nodeoffset;
    }

    l_nodeoffset = l_nodeoffset + (asuFileEntry->uFileStart * l_uBlkSize);

    l_FileptrSeekpos.QuadPart = l_nodeoffset;
    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);

    l_ReadBuffer = new (std::nothrow)char_t[MAX_PACKET_SIZE];

    if(l_ReadBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return I106_BUFFER_TOO_SMALL;
    }

    l_ReadFlag=ReadFile(pHandleMedia, l_ReadBuffer,(DWORD) l_buffersize, &l_noBytesRead, nullptr);
    if(!l_ReadFlag)
    {
        delete []  (char_t *)l_ReadBuffer;
        l_ReadBuffer = nullptr;

        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return I106_OPEN_ERROR;
        }
        return I106_READ_ERROR;
    }

    memcpy_s(&l_suHeader,HEADER_SIZE,&l_ReadBuffer[l_diffOffset],HEADER_SIZE);

    if(l_suHeader.uSync == IRIG106_SYNC && l_suHeader.uChID == IDD_CH_ID_ZERO &&
            l_suHeader.ubyDataType == I106CH10_DTYPE_RECORDING_INDEX && l_suHeader.uChecksum == uCalcHeaderChecksum(&l_suHeader))
    {
        NULL;
    }
    else
    {
        //G_STReturn.carrLog->append("ERROR::Decoding Index Packet\n\r");
        return I106_INVALID_DATA;
    }
    l_dataBuffersize = (int64_t)ceil(long double(l_diffOffset+l_suHeader.ulPacketLen/l_uBlkSize));

    l_dataBuffersize = l_dataBuffersize * (int)l_uBlkSize;

    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);

    l_uDataLen = l_suHeader.ulDataLen;

    l_buffersize = l_dataBuffersize;

    l_ReadFlag = ReadFile(pHandleMedia, l_ReadBuffer,(DWORD) l_buffersize, &l_noBytesRead, nullptr);
    if(!l_ReadFlag)
    {
        delete []  (char_t *)l_ReadBuffer;
        l_ReadBuffer = nullptr;
        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return I106_OPEN_ERROR;
        }
        return I106_READ_ERROR;
    }
    l_PktBuffer = new (std::nothrow) char_t[l_uDataLen];

    if(l_PktBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return I106_BUFFER_TOO_SMALL;
    }

    if((l_suHeader.ubyPacketFlags & IDD_SEC_HEADER_FLAG) == IDD_SEC_HEADER_FLAG &&
            l_suHeader.uSecChecksum==uCalcSecHeaderChecksum(&l_suHeader))
    {
        memcpy_s(l_PktBuffer,l_uDataLen,&l_ReadBuffer[l_diffOffset + HEADER_SIZE + SEC_HEADER_SIZE],l_uDataLen);
    }
    else
    {
        memcpy_s(l_PktBuffer,l_uDataLen,&l_ReadBuffer[l_diffOffset+HEADER_SIZE],l_uDataLen);
    }

    enStatus = enI106_Decode_FirstIndex(&l_suHeader,l_PktBuffer,&l_suMsg);

    l_NodeIndexOffset = l_suMsg.plFileOffset[0] ;
    while(true)
    {
        if(enStatus == I106_INDEX_ROOT)
        {
            enStatus = Process_Node_Index_Packet(pHandleMedia,pBlkSize,asuFileEntry,l_NodeIndexOffset,pFillFileInfo);

            if (enStatus != I106_OK)
                break;
        }
        else if (enStatus == I106_INDEX_ROOT_LINK)
        {
            uNextRootIndexOffset = *(l_suMsg.plFileOffset);
        }
        else if(enStatus == I106_INDEX_NODE)
        {
            enStatus = I106_INVALID_DATA;
            break;
        }
        else if (enStatus == I106_NO_MORE_DATA)// Done reading messages from the index buffer
        {
            enStatus = I106_OK;
            break;
        }
        else// Any other return status is an error of some sort
        {
            break;
        }

        // Get the next root index message
        enStatus = enI106_Decode_NextIndex(&l_suMsg);
        l_NodeIndexOffset = l_suMsg.plFileOffset[0] ;
    }

    delete []  (char_t *)l_ReadBuffer;
    l_ReadBuffer = nullptr;

    delete []  (char_t *)l_PktBuffer;
    l_PktBuffer = nullptr;

    return enStatus;
}

/**********************************************************************************/
/*Method Name		: FileTimeCompare                                             */
/*Purpose           : To compare the time for sorting                             */
/*Parameters		: 1.Parameter - pIndex1 (input)                               */
/*	  				    Type      - contant void pointer                          */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 2.Parameter - pIndex2 (input)                               */
/*	  				    Type      - contant void pointer                          */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function compare the time and returns 1 if time is     */
/*					  greater else return 0                                       */
/**********************************************************************************/
int FileTimeCompare(const void *pIndex1,const void *pIndex2)
{

    if (((ST_SuPacketIndexInfo *)pIndex1)->lRelTime > ((ST_SuPacketIndexInfo *)pIndex2)->lRelTime)
        return 1;

    if (((ST_SuPacketIndexInfo *)pIndex1)->lRelTime < ((ST_SuPacketIndexInfo *)pIndex2)->lRelTime)
        return 0;

    return 0;

}

/**********************************************************************************/
/*Method Name		: Process_Node_Index_Packet                                   */
/*Purpose           : To Decode the Node Index packets present in a Record        */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pBlkSize (input)                              */
/*	  				    Type      - uint16_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - asuFileEntry (output)                         */
/*	  				    Type      - ST_SuStanagFileInfo                           */
/*					    Passed    - passed by address                             */
/*                                                                                */
/*					: 4.Parameter - pNodeOffset (input)                           */
/*	  				    Type      - uint16_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 5.Parameter - pFillFileInfo (input)                         */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function gets file Node Index information              */
/**********************************************************************************/
EnI106Status Process_Node_Index_Packet(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry, int64_t pNodeOffset,bool pFillFileInfo)
{
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;
    EnI106Status  enStatus = I106_OK;
    int l_dataBuffersize = 0;
    uint32_t l_uDataLen = 0;
    int64_t l_diffOffset = 0;
    int64_t l_nodeoffset = 0;
    uint64_t l_uBlkSize = pBlkSize;
    DWORD l_buffersize = (DWORD)l_uBlkSize * 2;
    DWORD l_noBytesRead = 0;
    BOOL l_ReadFlag = false;
    char_t *l_ReadBuffer = nullptr;
    char_t *l_PktBuffer = nullptr;
    SuI106Ch10Header l_suHeader;
    SuIndex_CurrMsg  l_suMsg;
    ST_SuPacketIndexInfo l_SuPktIndexInfo;


    if ((pNodeOffset % l_uBlkSize) == 0)
    {
        l_nodeoffset = pNodeOffset;
    }
    else
    {
        l_nodeoffset = pNodeOffset / l_uBlkSize;
        l_nodeoffset = l_nodeoffset * l_uBlkSize;
        l_diffOffset = pNodeOffset - l_nodeoffset;
    }

    l_nodeoffset = l_nodeoffset+(asuFileEntry->uFileStart * l_uBlkSize);

    l_FileptrSeekpos.QuadPart = l_nodeoffset;
    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);

    l_ReadBuffer = new (std::nothrow) char_t[MAX_PACKET_SIZE];

    if(l_ReadBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return I106_BUFFER_TOO_SMALL;
    }

    l_ReadFlag = ReadFile(pHandleMedia, l_ReadBuffer, l_buffersize, &l_noBytesRead, nullptr);

    if(!l_ReadFlag)
    {
        delete []  (char_t *)l_ReadBuffer;
        l_ReadBuffer = nullptr;

        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return I106_OPEN_ERROR;
        }
        return I106_READ_ERROR;
    }
    memcpy_s(&l_suHeader,HEADER_SIZE,&l_ReadBuffer[l_diffOffset],HEADER_SIZE);

    if(l_suHeader.uSync == IRIG106_SYNC && l_suHeader.uChID == IDD_CH_ID_ZERO &&
            l_suHeader.ubyDataType == I106CH10_DTYPE_RECORDING_INDEX && l_suHeader.uChecksum == uCalcHeaderChecksum(&l_suHeader))
    {
        NULL;
    }
    else
    {
        //G_STReturn.carrLog->append("ERROR::Decoding Index Packet\n\r");
        return I106_INVALID_DATA;
    }

    l_dataBuffersize = (int)ceil(long double(l_diffOffset+l_suHeader.ulPacketLen/l_uBlkSize));
    l_dataBuffersize = l_dataBuffersize * (int)l_uBlkSize;

    l_uDataLen = l_suHeader.ulDataLen;

    l_buffersize = l_dataBuffersize;

    l_PktBuffer = new (std::nothrow) char_t[l_uDataLen];

    if(l_PktBuffer == nullptr)
    {
        G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
        return I106_BUFFER_TOO_SMALL;
    }

    SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);

    l_ReadFlag=ReadFile(pHandleMedia, l_ReadBuffer, l_buffersize, &l_noBytesRead, nullptr);

    if(!l_ReadFlag)
    {
        delete []  (char_t *)l_ReadBuffer;
        l_ReadBuffer = nullptr;

        delete []  (char_t *)l_PktBuffer;
        l_PktBuffer = nullptr;

        G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
        DWORD err = GetLastError();
        if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
        {
            return I106_OPEN_ERROR;
        }
        return I106_READ_ERROR;
    }
    if((l_suHeader.ubyPacketFlags & IDD_SEC_HEADER_FLAG) == IDD_SEC_HEADER_FLAG &&
            l_suHeader.uSecChecksum==uCalcSecHeaderChecksum(&l_suHeader))
    {
        memcpy_s(l_PktBuffer,l_uDataLen,&l_ReadBuffer[l_diffOffset + HEADER_SIZE + SEC_HEADER_SIZE],l_uDataLen);
    }
    else
    {
        memcpy_s(l_PktBuffer,l_uDataLen,&l_ReadBuffer[l_diffOffset+HEADER_SIZE],l_uDataLen);
    }

    enStatus = enI106_Decode_FirstIndex(&l_suHeader,l_PktBuffer,&l_suMsg);

    l_SuPktIndexInfo.lFileOffset = l_suMsg.plFileOffset[0] ;
    l_SuPktIndexInfo.uChID = l_suMsg.psuNodeData->uChannelID;
    l_SuPktIndexInfo.ubyDataType = l_suMsg.psuNodeData->uDataType;
    l_SuPktIndexInfo.lRelTime = l_suMsg.psuTime->llTime;
    SuIrig106Time   l_suTime;
    enI106_RelInt2IrigTime(1,l_suMsg.psuTime->llTime,&l_suTime);

    struct tm     * l_suTmTime;

    // Convert IRIG time into it's components
    l_suTmTime = gmtime((time_t *)&(l_suTime.ulSecs));
    l_SuPktIndexInfo.suTime.DayOfYear = l_suTmTime->tm_yday+1;
    l_SuPktIndexInfo.suTime.Hour = l_suTmTime->tm_hour;
    l_SuPktIndexInfo.suTime.Minute = l_suTmTime->tm_min;
    l_SuPktIndexInfo.suTime.Second = l_suTmTime->tm_sec;
    l_SuPktIndexInfo.suTime.MilliSecond = l_suTime.ulFrac / 10000;

    while(true)
    {
        if(enStatus == I106_INDEX_NODE)
        {
            if(pFillFileInfo)
            {
                asuFileEntry->stSuFileInfo.stSuPacketIndexInfo.push_back(l_SuPktIndexInfo);
            }
            else
            {
                asuFileEntry->stSuFileInfo.uSizeofPacketIndex = asuFileEntry->stSuFileInfo.uSizeofPacketIndex + 1;
            }

            if(l_SuPktIndexInfo.uChID == I106CH10_DTYPE_COMPUTER_0 &&
                    l_SuPktIndexInfo.ubyDataType == I106CH10_DTYPE_RECORDING_EVENT)
            {
                if(pFillFileInfo)
                {
                    asuFileEntry->stSuFileInfo.stSuEventInfo.push_back(l_SuPktIndexInfo);
                }
                else
                {
                    asuFileEntry->stSuFileInfo.uSizeofEvent = asuFileEntry->stSuFileInfo.uSizeofEvent + 1;
                }
            }
        }
        else if ((enStatus == I106_INDEX_ROOT) || (enStatus == I106_INDEX_ROOT_LINK))
        {
            enStatus = I106_INVALID_DATA;
            break;
        }
        else if (enStatus == I106_NO_MORE_DATA)
        {
            enStatus = I106_OK;
            break;
        }
        else
        {
            break;
        }
        enStatus = enI106_Decode_NextIndex(&l_suMsg);

        l_SuPktIndexInfo.lFileOffset = l_suMsg.plFileOffset[0] ;
        l_SuPktIndexInfo.uChID = l_suMsg.psuNodeData->uChannelID;
        l_SuPktIndexInfo.ubyDataType = l_suMsg.psuNodeData->uDataType;
        l_SuPktIndexInfo.lRelTime = l_suMsg.psuTime->llTime;
        enI106_RelInt2IrigTime(1,l_suMsg.psuTime->llTime,&l_suTime);

        // Convert IRIG time into it's components
        l_suTmTime = gmtime((time_t *)&(l_suTime.ulSecs));
        l_SuPktIndexInfo.suTime.DayOfYear = l_suTmTime->tm_yday+1;
        l_SuPktIndexInfo.suTime.Hour = l_suTmTime->tm_hour;
        l_SuPktIndexInfo.suTime.Minute = l_suTmTime->tm_min;
        l_SuPktIndexInfo.suTime.Second = l_suTmTime->tm_sec;
        l_SuPktIndexInfo.suTime.MilliSecond = l_suTime.ulFrac / 10000;
    }
    if(pFillFileInfo)
    {
        f_ptr = FileTimeCompare;
        qsort(&asuFileEntry->stSuFileInfo.stSuPacketIndexInfo.at(0),
              asuFileEntry->stSuFileInfo.stSuPacketIndexInfo.size(),
              sizeof(ST_SuPacketIndexInfo),
              f_ptr);
    }

    delete []  (char_t *)l_ReadBuffer;
    l_ReadBuffer = nullptr;

    delete []  (char_t *)l_PktBuffer;
    l_PktBuffer = nullptr;

    return enStatus;
}

/**********************************************************************************/
/*Method Name		: DecodeSpatialIndexPacket                                    */
/*Purpose           : To Decode the spatial Index packets present in a Record     */
/*Parameters		: 1.Parameter - pHandleMedia (input)                          */
/*	  				    Type      - void pointer                                  */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 2.Parameter - pBlkSize (input)                              */
/*	  				    Type      - uint16_t                                      */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 3.Parameter - pIsCh10 (input)                               */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*					: 4.Parameter - pFillFileInfo (input)                         */
/*	  				    Type      - bool                                          */
/*					    Passed    - passed by value                               */
/*                                                                                */
/*Return Value		: int                                                         */
/*Description		: This function gets file spatial Index information           */
/**********************************************************************************/
int DecodeSpatialIndexPacket(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,bool pIsCh10,bool pFillFileInfo)
{
    LARGE_INTEGER l_Fileptrpos;
    LARGE_INTEGER l_FileptrSeekpos;
    SuI106Ch10Header l_suHeader;
    ST_SuSpatialIndexInfo l_SuSpatialtIndexInfo;

    EnI106Status enStatus = I106_OK;
    uint32_t l_uDataLen = 0;
    uint64_t l_uFileStartAddr = 0;
    uint64_t l_uEndAddr = 0;
    int64_t l_remaining = 0;
    DWORD_t l_noBytesRead = 0;
    BOOL l_ReadFlag = TRUE;

    l_uFileStartAddr = asuFileEntry->uFileStart * pBlkSize;
    if(pIsCh10)
    {
        l_uEndAddr = asuFileEntry->uFileSize;
    }
    else
    {
        l_uEndAddr   = (asuFileEntry->uFileBlkCnt * pBlkSize) + l_uFileStartAddr;
    }
    l_FileptrSeekpos.QuadPart   = l_uEndAddr;

    ////////////Setting Current File Position to File Start Address/////////////////////

    if(l_uEndAddr!=0 && l_ReadFlag)
    {
        char_t *l_InBuffer;
        l_InBuffer = new(std::nothrow) char_t[FOUR_MB*4];

        if(l_InBuffer == nullptr)
        {
            G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
            return K_RETURN_NO_MEMORY;
        }

        if(l_uEndAddr >= (FOUR_MB*4))
        {
            l_FileptrSeekpos.QuadPart = l_FileptrSeekpos.QuadPart - (FOUR_MB*4);
            SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
            l_ReadFlag = ReadFile(pHandleMedia, l_InBuffer, FOUR_MB*4, &l_noBytesRead, nullptr);
        }
        else
        {
            l_FileptrSeekpos.QuadPart = l_uFileStartAddr;
            SetFilePointerEx(pHandleMedia,l_FileptrSeekpos, &l_Fileptrpos, FILE_BEGIN);
            l_FileptrSeekpos.QuadPart = asuFileEntry->uFileBlkCnt * pBlkSize;
            l_ReadFlag = ReadFile(pHandleMedia, l_InBuffer,(DWORD) l_FileptrSeekpos.QuadPart, &l_noBytesRead, nullptr);
        }

        if(!l_ReadFlag || l_noBytesRead <= 0)
        {
            G_STReturn.carrLog->append("ERROR::Unable to read the Drive/File\n\r");
            DWORD err = GetLastError();
            if(err == ERROR_DEV_NOT_EXIST || err == ERROR_NOT_READY)
            {
                delete []  (char_t *)l_InBuffer;
                l_InBuffer = nullptr;

                return K_RETURN_DEVICE_NOT_EXIST;
            }
        }
        l_remaining = l_noBytesRead;

        while(((l_remaining - HEADER_SIZE) >= 0) && l_ReadFlag )
        {
            memcpy_s(&l_suHeader,HEADER_SIZE,&l_InBuffer[l_remaining-HEADER_SIZE],HEADER_SIZE);

            if(l_suHeader.uSync==IRIG106_SYNC &&
                    l_suHeader.uChID==IDD_CH_ID_ZERO &&
                    l_suHeader.ubyDataType == I106CH10_DTYPE_USER_DEFINED &&
                    l_suHeader.uChecksum==uCalcHeaderChecksum(&l_suHeader))
            {
                char_t *l_PktBuf;
                l_uDataLen = l_suHeader.ulDataLen;
                l_PktBuf = new (std::nothrow) char_t[l_uDataLen];

                if(l_PktBuf == nullptr)
                {
                    G_STReturn.carrLog->append("ERROR::Unable to Create Memory");
                    return K_RETURN_NO_MEMORY;
                }

                if((l_suHeader.ubyPacketFlags & IDD_SEC_HEADER_FLAG) == IDD_SEC_HEADER_FLAG &&
                        l_suHeader.uSecChecksum==uCalcSecHeaderChecksum(&l_suHeader))
                {
                    l_remaining = l_remaining - (HEADER_SIZE + SEC_HEADER_SIZE);
                    l_uEndAddr  = l_uEndAddr - (HEADER_SIZE + SEC_HEADER_SIZE);
                    memcpy_s(l_PktBuf,l_uDataLen,&l_InBuffer[l_remaining + HEADER_SIZE + SEC_HEADER_SIZE],l_uDataLen);
                }
                else
                {
                    l_remaining = l_remaining - HEADER_SIZE;
                    l_uEndAddr = l_uEndAddr - HEADER_SIZE;
                    memcpy_s(l_PktBuf,l_uDataLen,&l_InBuffer[l_remaining + HEADER_SIZE],l_uDataLen);
                }
                SuSpatialF0_CurrMsg psuCurrMsg;
                enStatus = enI106_Decode_FirstSpatialF0(&l_suHeader,l_PktBuf,&psuCurrMsg);
                while(enStatus==I106_OK)
                {
                    if(pFillFileInfo)
                    {
                        /*l_SuSpatialtIndexInfo.uChannel				= psuCurrMsg.psuSpatial_Attributes->uChannel;
                        l_SuSpatialtIndexInfo.uSubChannel			= psuCurrMsg.psuSpatial_Attributes->uSubChannel;
                        l_SuSpatialtIndexInfo.uDataSourceSizeLsb	= psuCurrMsg.psuSpatial_Attributes->uDataSourceSizeLsb;
                        l_SuSpatialtIndexInfo.uDataSourceSizeMsb	= psuCurrMsg.psuSpatial_Attributes->uDataSourceSizeMsb;*/
                        memcpy(&l_SuSpatialtIndexInfo,psuCurrMsg.psuSpatial_Attributes,sizeof(ST_SuSpatialIndexInfo));
                        asuFileEntry->stSuFileInfo.stSpatialIndexinfo.push_back(l_SuSpatialtIndexInfo);
                    }
                    else
                    {
                        asuFileEntry->stSuFileInfo.uSizeofSpatialIndex = asuFileEntry->stSuFileInfo.uSizeofSpatialIndex + 1;
                    }
                    enStatus = enI106_Decode_NextSpatialF0(&l_suHeader,&psuCurrMsg);
                }
                l_ReadFlag = false;

                delete []  (char_t *)l_PktBuf;
                l_PktBuf = nullptr;

                break;
            }
            else
            {
                //offset
                l_remaining = l_remaining - 1;
                l_uEndAddr = l_uEndAddr - 1;
            }
        }
        if(l_InBuffer!= nullptr)
        {
            delete []  (char_t *)l_InBuffer;
            l_InBuffer = nullptr;
        }
    }
    return K_RETURN_CODE_SUCCESSFUL;
}

