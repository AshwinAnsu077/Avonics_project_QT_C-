/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : Decode_Stanaginfo.h                                              */
/*                                                                                */
/* Description : This is used to Decode the Stanag inforamation from              */
/*               Cartridge / Archive / Ch10 file                                  */
/**********************************************************************************/

#pragma once
#ifndef __DECODE_STANAGINFO_H
#define __DECODE_STANAGINFO_H

#include "Global_Types.h"
#include "IRIG_106/irig106ch10.h"
#include "IRIG_106/i106_decode_tmats.h"
#include "IRIG_106/i106_time.h"
#include "IRIG_106/i106_decode_time.h"
#include "IRIG_106/i106_decode_index.h"
#include "IRIG_106/i106_decode_spatial.h"

using namespace Irig106;

/* Function to Decode the Records present in a Directory Block	*/
int DecodeFileInfo(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *pstFileinfo,bool pIsCh10,bool pFillFileInfo);

/* Function to Get the Start and End Time of the Records	*/
int DecodeStartEndTime(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *pstFileinfo,bool pIsCh10,bool pFillFileInfo);

/* Functions to Decode the Index packets present in a Record	*/
int DecodeIndexPacket(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,bool pIsCh10,bool pFillFileInfo);
EnI106Status Process_Root_Index_Packet(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,int64_t pRootIndexOffset,int64_t &uNextRootIndexOffset,bool pFillFileInfo);
EnI106Status Process_Node_Index_Packet(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry, int64_t pNodeOffset,bool pFillFileInfo);

/* Functions to Decode the User defined/Spatial index  packets present in a Record	*/
int DecodeSpatialIndexPacket(void * pHandleMedia, uint32_t pBlkSize,ST_SuStanagFileInfo *asuFileEntry,bool pIsCh10,bool pFillFileInfo);

#endif //__DECODE_STANAGINFO_H
