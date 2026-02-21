/**********************************************************************************/
/* Project Name: ERS                                                              */
/* File Name   : Global_Types.h                                                   */
/*                                                                                */
/* Description : This is used to Global structure Declaration                     */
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
#ifndef __GLOBAL_TYPES_H
#define __GLOBAL_TYPES_H
#include "Global.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <iostream>
#include <windows.h>
#include <vector>
#include <algorithm>
#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
#include<cstddef>
#include<list>
#include <QMetaType>
#include <ntddscsi.h>
#include "map"
#include <Global.h>

#include <QProgressBar>
#include <QPushButton>
#include <QTableWidgetItem>

using namespace std;

//#if defined(_MSC_VER)
#pragma pack(push,1)
//#endif


/*Type to define the Common Data Types */
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long long          int64_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long long uint64_t;
typedef  bool              bool_t;
typedef  char              char_t;
typedef  long              long_t;
typedef  DWORD             DWORD_t;

/*	Structure to define the return log of the DLL	*/
typedef struct _STReturn
{
    int bCode;
    string *carrLog;
}STReturn;

/*	Structure to define the datation format	*/
typedef struct _STDatation
{
    uint32_t DayOfYear;		/* [1..366] */
    uint32_t Hour;			/* [0..23] */
    uint32_t Minute;		/* [0..59] */
    uint32_t Second;		/* [0..59] */
    uint32_t MilliSecond;	/* [0..999] */
}STDatation;

/*	Structure to define the Index Packet information	*/
typedef struct _ST_SuPacketIndexInfo
{
    uint32_t		 uChID;              ///< Channel ID
    uint32_t         ubyDataType;        ///< Data type
    uint64_t         lRelTime;           ///< 48 bit relative time
    STDatation		suTime;				///< Absolute time
    int64_t         lFileOffset;        ///< File offset to packet
}ST_SuPacketIndexInfo;

/*	Structure to define the Tmats information	*/
typedef struct _ST_SumatsInformation
{
    char_t         szDataSourceID[K_SOURCE_ID_LENGTH];			// R-x\DSI-n
    int16_t        iIndex;										// R-x\DST-n (-04 only)
    char_t         szChannelDataType[K_CHAN_DATA_TYPE_LENGTH];	// R-x\CDT-n
    bool_t         bEnabled;									// R-x\TK1-n
    //int16_t        uNumDataSources;       	// R-x\N
} ST_SumatsInformation;

/* Structure to define the Spatial Index Packet */
typedef struct _ST_SuSpatialIndexInfo
{
    uint32_t    uChannel	        : 8;
    uint32_t    uSubChannel         : 14;
    uint32_t    Reserved1           : 10;
    uint32_t    uDataSourceSizeLsb;
    uint32_t    uDataSourceSizeMsb;
    uint32_t    uDataPacketOffsetLsb;
    uint32_t    uDataPacketOffsetMsb;
} ST_SuSpatialIndexInfo;

/* Structure to define the FlightInfo */
typedef struct _ST_SuFlightInfo
{
    uint8_t         uAircraftID[AIRCRAFT_ID_SIZE];
    uint8_t         uCode;							/*0 - UNKN (unknown); 1 - EGR; 2 - LSTT; 3 - HSTT; 4 - GNDT; 5 - FLIGHT*/
    uint8_t         uPilotID[PILOT_ID_SIZE];
    uint8_t         uFlightID[FLIGHT_ID_SIZE];

} ST_SuFlightInfo;

/*	Structure to define the Record information	*/
typedef struct _ST_SuFileInfo
{	
    bool_t				bIndexEnabled;
    uint32_t			uSizeofSumats;
    uint32_t			uSizeofPacketIndex;
    uint32_t			uSizeofEvent;
    uint32_t			uSizeofSpatialIndex;
    ST_SuFlightInfo		stFlightInfo;
    STDatation 			StartDatation;				/* First datation of the record */
    STDatation 			EndDatation;				/* Last datation of the record */
    void * SuPCMDataSource;
    vector<ST_SumatsInformation> stSumatsInformation;
    vector<ST_SuPacketIndexInfo> stSuPacketIndexInfo;
    vector<ST_SuPacketIndexInfo> stSuEventInfo;
    vector<ST_SuSpatialIndexInfo> stSpatialIndexinfo;
}ST_SuFileInfo;
/*	Structure to define the Record information	*/
typedef struct _ST_SuStanagFileInfo
{
    uint8_t achFileName[FILE_NAME_SIZE];		// File name
    uint64_t uFileStart;						// File start block addr
    uint64_t uFileBlkCnt;						// File block count
    uint64_t uFileSize;							// File size in bytes
    uint8_t uCreateDate[CREATE_DATE_SIZE];		// File create date
    uint8_t uCreateTime[CREATE_TIME_SIZE];		// File create time
    uint8_t uTimeType;							// Date and time type
    uint8_t achReserved[RESERVED_SIZE];			//
    uint8_t uCloseTime[CLOSE_TIME_SIZE];		// File close time
    ST_SuFileInfo stSuFileInfo;
    bool_t bValidFileEntry;
}ST_SuStanagFileInfo;


/*	Class for Queue Operation	*/
class OverlappedQueue
{
public:
    OverlappedQueue::OverlappedQueue(void) :
        _pHead(nullptr),
        _pTail(nullptr),
        _cItems(0)
    {
        m_Mutex = CreateMutex(NULL,false,NULL);
    }

    void OverlappedQueue::Add(OVERLAPPED *pOverlapped)
    {
        WaitForSingleObject(m_Mutex,INFINITE);
        pOverlapped->Internal = NULL;
        if (_pHead == nullptr)
        {
            assert(_pTail == nullptr);
            _pHead = pOverlapped;
        }
        else
        {
            assert(_pTail != nullptr);
            _pTail->Internal = (ULONG_PTR)pOverlapped;
        }
        _pTail = pOverlapped;
        _cItems++;
        ReleaseMutex(m_Mutex);
    }

    bool OverlappedQueue::IsEmpty(void) const
    {
        return (_pHead == nullptr);
    }

    OVERLAPPED *OverlappedQueue::Remove(void)
    {
        WaitForSingleObject(m_Mutex,INFINITE);
        assert(!IsEmpty());

        OVERLAPPED *pOverlapped = _pHead;
        _pHead = (OVERLAPPED *)pOverlapped->Internal;
        if (_pHead == nullptr)
        {
            _cItems = 1;
            _pTail = nullptr;
        }
        _cItems--;
        if(_cItems==0)
        {
            _pHead = nullptr;
            _pTail = nullptr;
        }
        ReleaseMutex(m_Mutex);
        return pOverlapped;
    }

    int32_t OverlappedQueue::GetCount() const
    {
        return _cItems;
    }

private:
    OVERLAPPED *_pHead;
    OVERLAPPED *_pTail;
    int32_t _cItems;
    HANDLE m_Mutex;
};

/*	Structure to define the Affinity	*/
typedef struct _ST_SuAffinity
{
    //group affinity
    WORD wGroupNum;						//Affinity Group number
    DWORD dwProcNum;					//Affinity Processor number
    GROUP_AFFINITY GroupAffinity;		//Group Affinity info
}ST_SuAffinity;

/*	Structure to define the Buffer information for Channel Data Extraction	*/
typedef struct _ST_SuCHBuffer
{
    int			*Ch_ID;					//Channel Id
    char**		Buffers;				//Buffers to store Data
    int64_t*	BufferSize;				//Size of each buffer
}ST_SuCHBuffer;


/*Structure to get the information about channel selection*/
typedef struct _ST_Channel_Selection
{
    bool b1553B;
    bool bUART;
    bool bPCM;
    bool bMsg;
    bool bEthernet;
    bool bArinc;
    bool bDiscrete;
}ST_Channel_Selection;

/*	Structure to define the I/O of Channel Data Extraction	*/
typedef struct _ST_SuExtractChannelParameters
{
    //Inputs
    char *pSourceFileName;				//Source file Path
    int iDirBlockNo;					//Directory Block Number
    int iRecordNo;						//Record Number
    int iNoofChSelected;				//Number of channels to be extracted
    int ichannelList[MAX_CHANNEL_LIST];	//Channels list which is to be extracted
    bool bAbort;						//Flag to Send Request for Aborting
    short NoOfReadThread;				//No of threads to be created for Read
    short NoOfWriteThread;					//No of threads to be created for Write
    short ReadQSize;					//No of Nodes to be created for Read
    short WriteQSize;					//No of Nodes to be created for Write
    int BufferSize;						//Size of Each Node in a Queue

    STDatation 		stStartDatation;	// First datation of the record to Extract
    STDatation 		stEndDatation;		// Last datation of the record to Extract

    ST_SuAffinity *GrpAffinity;				//Local Reference for affinity
    short Threadno;							//Local Reference for affinity

    //Output
    string carrErrorMsg;
    bool bProcessCompleted;			//Extraction Completed
    bool bExtractionCompleted;			//Extraction Completed
    bool bWriteExtractionCompleted;			//Extraction Completed
    ST_SuCHBuffer stCH_Buffer;          //Local Reference Buffer for Channel data
    OverlappedQueue WriteEmptyQueue;	//Queue for storing the empty nodes for Writing data
    OverlappedQueue WriteQueue;			//Queue for storing the read nodes for Writing
    vector<OVERLAPPED> WriteNode;		//Nodes for Writing
    unsigned int uiProgressbarval;		//Percentage of processing completed
}ST_SuExtractChannelParameters;


typedef  struct _ST_TIME_INTERVAL
{
    STDatation StartDatation;
    STDatation EndDatation;
}ST_TIME_INTERVAL;

typedef struct ST_TaskCtrl{
    QTableWidgetItem *pSource;
    QTableWidgetItem *pDestination;
    QTableWidgetItem *pType;
    QTableWidgetItem *pTotalSize;
    QProgressBar *pProgressBar;
    QTableWidgetItem *pStatus;
    QPushButton *ppbAbort;
    QPushButton *ppbClear;
}ST_TaskCtrl;


typedef struct _ST_SuThreadStatus
{
    DWORD    nThreadId;
    bool	 bStatus;
}ST_SuThreadStatus;

/*	Structure to define the Buffer information for Full/Partial Ch10 Data Extraction	*/
typedef struct _ST_SuBuffer
{
    char** Buffers;
    int64_t* BufferSize;
}ST_SuBuffer;

//structure and functions to get system groups and processors information
#define MAXIMUM_GROUPS_LARGE 32

typedef struct {
    WORD wActiveGroupCount;                             //number of groups in the system
    DWORD dwaActiveProcsCount[MAXIMUM_GROUPS_LARGE];    //number of processors per group
} ACTIVE_GROUPS_AND_PROCS, *PACTIVE_GROUPS_AND_PROCS;



typedef struct _ST_TREE_CHANNEL_INFO_
{
    char   carChannelName[32];
    int    uChID;
    int    uDir;
    int    uSession;
    ST_SumatsInformation    stTmatsChInfo;
}ST_TREE_CHANNEL_INFO;




typedef  struct _ST_TREE_CH10_INFO_
{
    char   cpCH10FileName[512];
    char   cpTimeDuration[40];
    ST_SuStanagFileInfo *pstSuStanagFileInfo;
    ST_TIME_INTERVAL    stTimeInterval;
    vector<ST_TREE_CHANNEL_INFO> stTreeChannelInfo;
}ST_TREE_CH10_INFO;

typedef struct _ST_ThreadParam
{
    short NoOfReadThread;				//No of threads to be created for Read
    short NoOfWriteThread;				//No of threads to be created for Write
    short ReadQSize;					//No of Nodes to be created for Read
    short WriteQSize;					//No of Nodes to be created for Write
    int BufferSize;						//Size of Each Node in a Queue
}ST_ThreadParam;

/*Type to define the Processor Count information */
typedef WORD (WINAPI *PFN_GET_ACTIVE_PROCESSOR_GROUP_COUNT) (VOID);
typedef DWORD (WINAPI *PFN_GET_ACTIVE_PROCESSOR_COUNT) (WORD GroupNumber);
typedef DWORD (WINAPI *PFN_SET_THREAD_GROUP_AFFINITY) (HANDLE hThread, const GROUP_AFFINITY * pGroupAffinity, PGROUP_AFFINITY PreviousGroupAffinity);


/*Structure to define the event count*/
typedef struct _Suevent{
    uint32_t unumber            : 12;
    uint32_t uevent_count       : 16;
    uint32_t uevent_occur       :  1;
    uint32_t ureserved          :  3;
}SuEventxt;


typedef struct ST_SPATIAL_CH_INFO
{
    uint64_t data_source;
    uint64_t data_offset;
}ST_SPATIAL_CH_INFO;

typedef struct common_variables{

    map<uint16_t,ST_SPATIAL_CH_INFO> *mapSpatialCHInfo;
    uint8_t  SeqNum;
    uint64_t uTDcount;
    uint64_t uRootIndexOffsetCur;
    uint64_t uRootIndexOffsetPrev;
    uint64_t uTDPktOffsetPrev;
}cmn_variables;


/*	Structure to define the Thread and Queue Information of Channel Data Extraction	*/
typedef struct _ST_SuLocThreadParameters
{
    ST_SuExtractChannelParameters *stThreadParameter;
    ST_SuThreadStatus *stThreadStatus;
    void*  PCMSourceData;
    short NoOfReadThread;					//No of threads to be created for Read
    short NoOfWriteThread;					//No of threads to be created for Write
    short ReadQSize;						//No of Nodes to be created for Read
    short WriteQSize;						//No of Nodes to be created for Write
    bool bTimeFlag;

    bool ReadEnd;							//Flag Which will set once Read is Completed
    bool ProcessEnd;						//Flag Which will set once Process is Completed

    int BufferSize;							//Size of Each Node in a Queue
    uint64_t ReadOffset;					//Offset of the File From Where to begin the read
    uint64_t *WriteOffset;					//Local Reference for Write File offset

    LARGE_INTEGER Readsize;					//Amount Data Read
    LARGE_INTEGER Readsentsize;				//Amount Data Read
    LARGE_INTEGER FileSize;					//Amount of Data to be Read
    LARGE_INTEGER PrgFileSize;			    //Progress bar

    HANDLE *WriteHandle;					//Local Reference for Write file handle
    bool PrintHeader[MAX_CHANNEL_LIST];		//Print Header for conversion type
    DWORD nReadThreadTerminate;

    ST_SuBuffer Buf;						//Local Reference Buffer for Read

    OverlappedQueue ReadEmptyQueue;			//Queue for storing the empty nodes for reading data
    OverlappedQueue ReadQueue;				//Queue for storing the read nodes for Processing

    vector<OVERLAPPED> ReadNode;			//Nodes for Reading
    vector<ST_SumatsInformation> stCHInfo;	//Tmats info of selected channel

    OVERLAPPED *NodesToRead;
    OVERLAPPED *NodesToWrite;

    HANDLE ReadMutex;						//Mutex for Read Thread
    HANDLE WriteMutex;						//Mutex for Write Thread
    HANDLE ProcessMutex;					//Mutex for Process Thread
}ST_SuLocThreadParameters;

//Win7 kernel32.dll groups and processors exported functions
#define GET_ACTIVE_PROCESSOR_GROUP_COUNT ("GetActiveProcessorGroupCount")
#define GET_ACTIVE_PROCESSOR_COUNT ("GetActiveProcessorCount")
#define SET_THREAD_GROUP_AFFINITY ("SetThreadGroupAffinity")


Q_DECLARE_METATYPE(STReturn);
Q_DECLARE_METATYPE(STDatation);
Q_DECLARE_METATYPE(STDatation*);
Q_DECLARE_METATYPE(ST_SuPacketIndexInfo);
Q_DECLARE_METATYPE(ST_SuPacketIndexInfo*);
Q_DECLARE_METATYPE(ST_SumatsInformation);
Q_DECLARE_METATYPE(ST_SumatsInformation*);
Q_DECLARE_METATYPE(ST_SuStanagFileInfo);
Q_DECLARE_METATYPE(ST_SuStanagFileInfo*);
Q_DECLARE_METATYPE(ST_TIME_INTERVAL);
Q_DECLARE_METATYPE(ST_SuSpatialIndexInfo);
Q_DECLARE_METATYPE(ST_SuSpatialIndexInfo*);
Q_DECLARE_METATYPE(ST_SuFileInfo);
Q_DECLARE_METATYPE(ST_SuFileInfo*);
Q_DECLARE_METATYPE(ST_TaskCtrl);
Q_DECLARE_METATYPE(ST_TaskCtrl*);

//#if defined(_MSC_VER)
#pragma pack(pop)
//#endif
#endif //__GLOBAL_TYPES_H
