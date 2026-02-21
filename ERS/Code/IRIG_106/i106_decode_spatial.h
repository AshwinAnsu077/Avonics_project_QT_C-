/****************************************************************************

 i106_decode_spatial.h - Spatial Attributes decoding routines

 Copyright (c) 2006 Irig106.org

 All rights reserved.

 Redistribution and use in source and binary forms, with or without 
 modification, are permitted provided that the following conditions are 
 met:

   * Redistributions of source code must retain the above copyright 
     notice, this list of conditions and the following disclaimer.

   * Redistributions in binary form must reproduce the above copyright 
     notice, this list of conditions and the following disclaimer in the 
     documentation and/or other materials provided with the distribution.

   * Neither the name Irig106.org nor the names of its contributors may 
     be used to endorse or promote products derived from this software 
     without specific prior written permission.

 This software is provided by the copyright holders and contributors 
 "as is" and any express or implied warranties, including, but not 
 limited to, the implied warranties of merchantability and fitness for 
 a particular purpose are disclaimed. In no event shall the copyright 
 owner or contributors be liable for any direct, indirect, incidental, 
 special, exemplary, or consequential damages (including, but not 
 limited to, procurement of substitute goods or services; loss of use, 
 data, or profits; or business interruption) however caused and on any 
 theory of liability, whether in contract, strict liability, or tort 
 (including negligence or otherwise) arising in any way out of the use 
 of this software, even if advised of the possibility of such damage.

 ****************************************************************************/

#ifndef _I106_DECODE_SPATIAL_H
#define _I106_DECODE_SPATIAL_H


#include "irig106ch10.h"

#ifdef __cplusplus
namespace Irig106 {
extern "C" {
#endif

/*
 * Macros and definitions
 * ----------------------
 */



/*
 * Data structures
 * ---------------
 */

#if defined(_MSC_VER)
#pragma pack(push,1)
#endif

/* Video Format 0 */

/// Spatial Format 0 channel specific header
typedef struct 
    {
    uint32_t    Reserved;   
#if !defined(__GNUC__)
    } SuSpatialF0_ChanSpec;
#else
    } __attribute__ ((packed)) SuSpatialF0_ChanSpec;
#endif

/// Spatial Format 0 Index header
typedef struct 
    {
 /*   uint32_t    uPeriod		       : 12;
	uint32_t    uPeriodType        : 4; 	
    uint32_t    uIndexEntryCnt     : 16; */



    uint32_t    uIndexEntryCnt     : 16;
    uint32_t    uPeriodType        : 4;
    uint32_t    uPeriod		       : 12;
#if !defined(__GNUC__)
    } SuSpatialF0_IndexHeader;
#else
    } __attribute__ ((packed)) SuSpatialF0_IndexHeader;
#endif

/// Spatial Format 0 Attributes header
typedef struct 
    {
    uint32_t    uChannel	        : 8;
    uint32_t    uSubChannel         : 14;
    uint32_t    Reserved1           : 10;
	uint32_t    uDataSourceSizeLsb;  
	uint32_t    uDataSourceSizeMsb;  
	uint32_t    uDataPacketOffsetLsb;  
	uint32_t    uDataPacketOffsetMsb;  
#if !defined(__GNUC__)
    } SuSpatialF0_Attributes;
#else
    } __attribute__ ((packed)) SuSpatialF0_Attributes;
#endif


/// Spatial Format 0 IndexOffset
typedef struct 
    {
    uint32_t    uIndexOffsetLsb     ;   
	uint32_t    uIndexOffsetMsb     ;   
#if !defined(__GNUC__)
    } SuSpatialF0_IndexOffset;
#else
    } __attribute__ ((packed)) SuSpatialF0_IndexOffset;
#endif

/// Current Spatial format 0 data message
typedef struct
    {
	uint32_t                ulCounter;
	uint32_t                ulSpatialLength;
    SuSpatialF0_ChanSpec    * psuChanSpec;  ///< Pointer to channel specific header
    SuSpatialF0_IndexHeader * psuSpatial_IndexHeader;  ///< Pointer to index-packet header
    uint8_t               * pachTSData;   ///< Pointer to transport stream data
	SuSpatialF0_Attributes  * psuSpatial_Attributes; ///< Pointer to Spatial attributes
	SuSpatialF0_IndexOffset * psuSpatial_IndexOffset; ///< Pointer to index offset
	
#if !defined(__GNUC__)
    } SuSpatialF0_CurrMsg;
#else
    } __attribute__ ((packed)) SuSpatialF0_CurrMsg;
#endif

#if defined(_MSC_VER)
#pragma pack(pop)
#endif


/*
 * Function Declaration
 * --------------------
 */
EnI106Status I106_CALL_DECL
    enI106_Decode_FirstSpatialF0(SuI106Ch10Header  * psuHeader,
                               void              * pvBuff,
                               SuSpatialF0_CurrMsg * psuCurrMsg);

EnI106Status I106_CALL_DECL
    enI106_Decode_NextSpatialF0 (SuI106Ch10Header  * psuHeader,
                               SuSpatialF0_CurrMsg * psuCurrMsg);

#ifdef __cplusplus
}
}
#endif

#endif
