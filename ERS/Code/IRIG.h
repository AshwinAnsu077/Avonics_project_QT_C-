/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : IRIG.h                                                        */
/*                                                                                */
/* Description : This is used for interface function delaration for the IRIGDLL   */
/*                                                                                */
/* Created On  :   06-07-2023                                                     */
/**********************************************************************************/
/*                       Modification History                                     */
/**********************************************************************************/
/* SL NO  | Rev No    | Modified Date| Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  |     KK     | Initial                       */
/**********************************************************************************/

#pragma once
#ifndef __IRIG_H
#define __IRIG_H

#include "Global_Types.h"


/*	Function to Open the Media	*/
 STReturn OpenDevice(void* *ppHandleMedia, const char * pMediaName);

/*	Function to Close the Opened Media	*/
 STReturn CloseDevice(void* pHandleMedia);

/*	Function to Decode the File information of the CH10 file*/
 STReturn DirCH10(void * pHandleMedia, ST_SuStanagFileInfo* pSStanagFile);

/*	Function to initialize the Channel Data Extraction from a CH10 File	*/
 STReturn ReadCh10(ST_SuExtractChannelParameters* pSExtractChannelParameters, ST_SuStanagFileInfo* pSStanagFile);

/*	Function to get the Error Log	*/
STReturn GetErrorLog(void);

#endif //__IRIG_H
