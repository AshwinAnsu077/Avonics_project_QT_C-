/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : Global.h                                                         */
/*                                                                                */
/* Description : This is used to Global variable Declaration                      */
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
#ifndef __GLOBAL_H
#define __GLOBAL_H

#include <vector>
#include <string.h>
#include <Windows.h>

/* Constant to define the length of version */
#define K_VERSION_LENGTH	34

/* Constant to define the length of Source identification */
#define K_SOURCE_ID_LENGTH	32

/* Constant to define the length of Channel Data Type */
#define K_CHAN_DATA_TYPE_LENGTH	10

/*	Constant to define the max values */
#define MAX_PATH								260
#define MAX_CHANNEL_LIST						30
#define TMATS_PACKET_CH_ID                      0
/*	Constant to define the Size */
#define FILE_NAME_SIZE                      	56
#define CREATE_DATE_SIZE                    	8
#define CREATE_TIME_SIZE                    	8
#define CLOSE_TIME_SIZE                     	8
#define RESERVED_SIZE                       	7
#define AIRCRAFT_ID_SIZE						6
#define PILOT_ID_SIZE							6
#define FLIGHT_ID_SIZE							4

/*	Constant to define the return code */
#define K_RETURN_NO_MEMORY                          -15
#define K_RETURN_DEVICE_NOT_EXIST					-14
#define K_RETURN_CODE_DEST_FILE_CANT_CREATE			-13
#define K_RETURN_CODE_READ_IN_PROGRESS				-12
#define K_RETURN_CODE_CGPACKET_FORMAT_MISMATCH		-11
#define K_RETURN_CODE_IMPROPER_CGPACKET_CHECKSUM	-10
#define K_RETURN_CODE_CGPACKET_NOT_FOUND			-9
#define K_RETURN_CODE_SYNC_PATERN_NOT_FOUND			-8
#define k_RETURN_INVALID_REV_NUM					-7
#define K_RETURN_CODE_INVALID_FILE_START			-6
#define K_RETURN_CODE_FAULTY_DIR_BLOCK				-5
#define K_RETURN_CODE_NOT_STANAG_DRIVE				-4
#define K_RETURN_CODE_READ_ERROR					-3
#define K_RETURN_CODE_DDC_NOT_OPEN					-2
#define K_RETURN_CODE_FAIL							-1
#define K_RETURN_CODE_SUCCESSFUL					 1

#define STANAG_PARTITRION_TYPE  0x6A

#define TMATS_PACKET_CH_ID                      0
#define IDD_ROOT_NODE                  50
#define IDD_FILE_ENTRY                 3
#define IDD_CHANNEL_VIDEO             11
#define IDD_CHANNEL_MIL1553B          12
#define IDD_CHANNEL_RS422             13
#define IDD_CHANNEL_ETHERNET          14
#define IDD_CHANNEL_PCM_FMT           15
#define IDD_CHANNEL_IRIG_TIME         16
#define IDD_CHANNEL_MSG_ID            17
#define IDD_CHANNEL_ARINC             18
#define IDD_CHANNEL_UNKNOWN           19


#define IDC_VIDEO           "VIDIN"
#define IDC_MIL155B         "1553IN"
#define IDC_RS422           "UARTIN"
#define IDC_ETHERNET        "ETHIN"
#define IDC_PCM_FMT         "PCMIN"
#define IDC_TMATS           "TMATS"
#define IDC_IRIG_TIME       "TIMEIN"
#define IDC_MESSAGE_ID      "MSGIN"
#define IDC_EVENT_ID      "EVENT"
#define IDC_ARINC_ID      "429IN"

#define DEFAULT_BLK_SIZE	    	512
#define MAX_FILE_ENTRY              100
#define VIDEO_DATA_SIZE							188

#define CONT_ID_SOURCE           1
#define CONT_ID_DESTINATION      2
#define CONT_ID_TYPE             3
#define CONT_ID_TOTALSIZE        4
#define CONT_ID_ACTUAL_SIZE      5
#define CONT_ID_PERCENTAGE       6
#define CONT_ID_STATUS           7
#define CONT_ID_STOP             8

#define CONST_GB 1024 * 1024 * 1024
#define CONST_MB 1024 * 1024
#define CONST_4MB  4 * 1024 * 1024
#define CONST_KB 1024

#define MAX_PACKET_SIZE							524288
#define IDD_SEC_HEADER_FLAG						0x80
#define MAX_TMATS_PACKET_SIZE					134217728
#define MAX_PACKET_SIZE							524288
#define MAXIMUM_GROUPS_LARGE					32

#define IDD_SEC_HEADER_FLAG						0x80
#define IDD_CH_ID_ZERO							0x0000
#define FOUR_MB									4 * 1024 * 1024
#define FOUR_MB_BLK								8192
#define CSDW_SIZE                               4

//Win7 kernel32.dll groups and processors exported functions
#define GET_ACTIVE_PROCESSOR_GROUP_COUNT ("GetActiveProcessorGroupCount")
#define GET_ACTIVE_PROCESSOR_COUNT ("GetActiveProcessorCount")
#define SET_THREAD_GROUP_AFFINITY ("SetThreadGroupAffinity")


const int CONST_PROGRESSBAR_MIN   = 0;
const int CONST_PROGRESSBAR_MAX   = 100;

const int CONST_S_DATA     =9;

const int CONST_CH10_SOURCENAME =0;
const int CONST_CH10_NAME       =1;
const int CONST_CH10_TYPE       =2;
const int CONST_CH10_SIZE       =3;
const int CONST_CH10_DATA       =4;

const int CONST_TASK_SOURCE      = 0;
const int CONST_TASK_DESTINATION = 1;
const int CONST_TASK_TYPE        = 2;
const int CONST_TASK_TOTALSIZE   = 3;
const int CONST_TASK_PERSENTAGE  = 4;
const int CONST_TASK_STATUS      = 5;
const int CONST_TASK_ABORT       = 6;

const int CONST_T_DISK_STANAGSTRUCT=2;
const int CONST_T_RECORD_NAME         =0;
const int CONST_T_RECORD_COUNT        =2;
const int CONST_T_SESSION_NAME         =0;
const int CONST_T_SESSION_TIME         =1;
const int CONST_T_SESSION_STRUCT       =2;
const int CONST_T_SESSION_DIR          =3;
const int CONST_T_SESSION_INDEX        =4;
const int CONST_T_SESSION_TIME_STRUCT  =5;
const int CONST_T_CHANNEL_NAME     =0;
#endif //__GLOBAL_H
