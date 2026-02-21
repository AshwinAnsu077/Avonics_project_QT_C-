/****************************************************************************

 i106_decode_video.h - Video message decoding routines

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

#ifndef _I106_DECODE_VIDEOF12_H
#define _I106_DECODE_VIDEOF12_H


#include "i106_decode_video.h"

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

/// Current video format 1 data message
typedef struct
    {
    SuVideoF1_ChanSpec    * psuChanSpec;  ///< Pointer to channel specific header
    SuVideoF0_Header      * psuIPHeader;  ///< Pointer to intra-packet header
    uint8_t               * pachTSData;   ///< Pointer to transport stream data
#if !defined(__GNUC__)
    } SuVideoF1_CurrMsg;
#else
    } __attribute__ ((packed)) SuVideoF1_CurrMsg;
#endif

/// Current video format 2 data message
typedef struct
    {
    SuVideoF2_ChanSpec    * psuChanSpec;  ///< Pointer to channel specific header
    SuVideoF0_Header      * psuIPHeader;  ///< Pointer to intra-packet header
    uint8_t               * pachTSData;   ///< Pointer to transport stream data
#if !defined(__GNUC__)
    } SuVideoF2_CurrMsg;
#else
    } __attribute__ ((packed)) SuVideoF2_CurrMsg;
#endif

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

/*
 * Function Declaration
 * --------------------
 */

EnI106Status I106_CALL_DECL
    enI106_Decode_FirstVideoF1(SuI106Ch10Header  * psuHeader,
                               void              * pvBuff,
                               SuVideoF1_CurrMsg * psuCurrMsg);

EnI106Status I106_CALL_DECL
    enI106_Decode_NextVideoF1 (SuI106Ch10Header  * psuHeader,
                               SuVideoF1_CurrMsg * psuCurrMsg);

EnI106Status I106_CALL_DECL
    enI106_Decode_FirstVideoF2(SuI106Ch10Header  * psuHeader,
                               void              * pvBuff,
                               SuVideoF2_CurrMsg * psuCurrMsg);

EnI106Status I106_CALL_DECL
    enI106_Decode_NextVideoF2(SuI106Ch10Header  * psuHeader,
                               SuVideoF2_CurrMsg * psuCurrMsg);
#ifdef __cplusplus
}
}
#endif

#endif
