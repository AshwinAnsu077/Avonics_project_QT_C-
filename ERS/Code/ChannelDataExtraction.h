/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : ChannelDataExtraction.cpp                                        */
/*                                                                                */
/* Description : This is used to extract channel data from Ch10 file              */
/**********************************************************************************/

#pragma once
#ifndef __CHANNELDATAEXTRACTION_H
#define __CHANNELDATAEXTRACTION_H

#include "Global_Types.h"
#include "IRIG_106/irig106ch10.h"
#include "IRIG_106/i106_time.h"
#include "IRIG_106/i106_decode_video.h"
#include "IRIG_106/i106_decode_videof12.h"
#include "IRIG_106/i106_decode_ethernet.h"
#include "IRIG_106/i106_decode_uart.h"
#include "IRIG_106/i106_decode_1553f1.h"
#include "IRIG_106/i106_decode_message.h"
#include "IRIG_106/i106_decode_time.h"
#include "IRIG_106/i106_decode_tmats.h"
#include "IRIG_106/i106_decode_tmats_r.h"
#include "IRIG_106/i106_decode_pcmf1.h"
#include "IRIG_106/i106_decode_arinc429.h"
#include "IRIG_106/i106_decode_discrete.h"

using namespace Irig106;

/* Function to Initialize the channel Data extraction operation from Ch10 File	*/
int InitializeCh10(ST_SuExtractChannelParameters *pThreadParameter,ST_SuStanagFileInfo* pSStanagFile);

/* Functions to Initialize the Affinity for the Thread used for Extraction of channel Data	*/
int InitializeAffinity(ST_SuLocThreadParameters *pLocThreadParameter);

VOID SetProcGroupMask(WORD wGroupNum, DWORD dwProcNum, GROUP_AFFINITY *pGroupAffinity);

BOOL SetThreadGroupAndProcAffinity(HANDLE hThread, const GROUP_AFFINITY *pGroupAffinity, PGROUP_AFFINITY pPreviousGroupAffinity);

bool _GetActiveGroupsAndProcs();

void ReleaseMemory(LPVOID cookie);

/* Function to Read the Data from source for  the channel Data extraction 	*/
DWORD WINAPI  ReadData(LPVOID cookie);

/* Function to Process the Data that is Read for channel Data extraction	*/
DWORD WINAPI  Process(LPVOID cookie);

/* Function to get the index of channel if it is selected for extraction 	*/
bool SelChannel(const int64_t iChNo, int64_t *chIndex,ST_SuLocThreadParameters *pLocThreadParameter);

/* Function to get the Next Packet Header information 	*/
bool ReadNextHeader(SuI106Ch10Header *pHeader,char *InBuffer,int64_t *offset,int64_t *remaining,int64_t *HeaderSize);

void ExtractEventTxt(char_t * p_pcwBuffer,char_t * p_ObjBuffer,SuI106Ch10Header p_objNextSuI106Ch10Header,int32_t pThreadId,uint32_t *vallen);

#endif //__CHANNELDATAEXTRACTION_H
