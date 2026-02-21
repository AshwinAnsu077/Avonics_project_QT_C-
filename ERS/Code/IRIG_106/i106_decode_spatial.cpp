/****************************************************************************

 i106_decode_spatial.c -

 Copyright (c) 2005 Irig106.org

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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stdint.h"

#include "irig106ch10.h"
#include "i106_decode_spatial.h"

#ifdef __cplusplus
namespace Irig106 {
#endif



/*
 * Macros and definitions
 * ----------------------
 */


/*
 * Data structures
 * ---------------
 */


/*
 * Module data
 * -----------
 */



/*
 * Function Declaration
 * --------------------
 */



/* ======================================================================= */

/// Setup reading multiple Spatial Format 0 messages

EnI106Status I106_CALL_DECL
    enI106_Decode_FirstSpatialF0(SuI106Ch10Header  * psuHeader,
                               void              * pvBuff,
                               SuSpatialF0_CurrMsg * psuCurrMsg)
    {

    // Save pointer to channel specific data
    psuCurrMsg->psuChanSpec = (SuSpatialF0_ChanSpec *)pvBuff;

    psuCurrMsg->ulCounter=0;
  //  psuCurrMsg->psuSpatial_IndexOffset->uIndexOffsetLsb=0;
 //   psuCurrMsg->psuSpatial_IndexOffset->uIndexOffsetMsb=0;

    psuCurrMsg->ulSpatialLength = psuHeader->ulDataLen;

    // Set the pointer to the first Index Header
    psuCurrMsg->psuSpatial_IndexHeader = (SuSpatialF0_IndexHeader *)
								   ((char *)(pvBuff)     +
                                   sizeof(SuSpatialF0_ChanSpec));

    if(psuCurrMsg->psuSpatial_IndexHeader->uIndexEntryCnt==0)
        return I106_NO_MORE_DATA;			

    // Set the pointer to the Spatial Attributes data
    psuCurrMsg->pachTSData     = (uint8_t *)psuCurrMsg->psuSpatial_IndexHeader +
                                sizeof(SuSpatialF0_IndexHeader);

    psuCurrMsg->psuSpatial_Attributes	= (SuSpatialF0_Attributes *)
                                           psuCurrMsg->pachTSData ;
	
	
    return I106_OK;
    }

/* ----------------------------------------------------------------------- */

EnI106Status I106_CALL_DECL
    enI106_Decode_NextSpatialF0(SuI106Ch10Header  * psuHeader,
                               SuSpatialF0_CurrMsg * psuCurrMsg)
    {

    // Check for no more messages
    psuCurrMsg->ulCounter++;
    if (psuCurrMsg->ulCounter >= psuCurrMsg->psuSpatial_IndexHeader->uIndexEntryCnt)
        return I106_NO_MORE_DATA;

    // Set pointer to the next ethernet message intrapacket header
    // Note that the next packet header must fall on an even byte boundary
//    psuCurrMsg->psuIPHeader = (SuIndexF0_Header *)NULL;
                             

    // Set the pointer to the Spatial Attributes data
  /*  psuCurrMsg->pachTSData          = (uint8_t *)psuCurrMsg->pachTSData +
                                sizeof(SuSpatialEntryF0);
*/
    psuCurrMsg->pachTSData	= (uint8_t *)
                                           psuCurrMsg->pachTSData+
										   sizeof(SuSpatialF0_Attributes);				
	
    psuCurrMsg->psuSpatial_Attributes	= (SuSpatialF0_Attributes *)
                                           psuCurrMsg->pachTSData ;

    if (psuCurrMsg->ulCounter == psuCurrMsg->psuSpatial_IndexHeader->uIndexEntryCnt-1)
	{	

        psuCurrMsg->pachTSData	= (uint8_t *)
                                               psuCurrMsg->pachTSData+
                                               sizeof(SuSpatialF0_Attributes);

		psuCurrMsg->psuSpatial_IndexOffset = (SuSpatialF0_IndexOffset*)
                                           ((uint8_t *)psuCurrMsg->pachTSData);
	}
    return I106_OK;
    }

/* ----------------------------------------------------------------------- */

#ifdef __cplusplus
} // end namespace Irig106
#endif
