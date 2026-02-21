/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CChannelExtraction                                               */
/*                                                                                */
/* Description : This class is used for the channelwise extraction of data        */
/**********************************************************************************/

#ifndef CCHANNELEXTRACTION_H
#define CCHANNELEXTRACTION_H

#include <QObject>
#include <Global.h>
#include <Global_Types.h>
#include <IRIG.h>
#include <GlobalData.h>
#include "StatusTab.h"

class CChannelExtraction: public QObject
{
    Q_OBJECT
public:
    CChannelExtraction();

    char **m_pChannelName;

    int16_t nMaxCh;
    DWORD nWriteThreadTerminate;
    HANDLE WriteMutex;
    ST_SuExtractChannelParameters *m_pstsuExtractChparam;
    ST_SuThreadStatus *m_stThreadStatus;

    CGlobalData *m_pGlobalData;
    CStatusTab *m_pStatusTab;

    typedef WORD  (WINAPI *PFN_GET_ACTIVE_PROCESSOR_GROUP_COUNT) (VOID);
    typedef DWORD (WINAPI *PFN_GET_ACTIVE_PROCESSOR_COUNT) (WORD GroupNumber);
    typedef DWORD (WINAPI *PFN_SET_THREAD_GROUP_AFFINITY) (HANDLE hThread,
                                                           const GROUP_AFFINITY * pGroupAffinity,
                                                           PGROUP_AFFINITY PreviousGroupAffinity);

    static BOOL SetThreadGroupAndProcAffinity(HANDLE hThread,
                                              const GROUP_AFFINITY *pGroupAffinity,
                                              PGROUP_AFFINITY pPreviousGroupAffinity,
                                              LPVOID cookie);

    static VOID SetProcGroupMask(WORD wGroupNum, DWORD dwProcNum, GROUP_AFFINITY *pGroupAffinity);
    ULONG g_ulProcCount ; //number of CPUs present in the system
    PACTIVE_GROUPS_AND_PROCS g_pActiveGroupsAndProcs;
    /* Functions to Initialize the Affinity for the Thread used for Extraction of channel Data	*/

    void InitializeCh10(ST_SuStanagFileInfo *pSustanagFileInfo,
                        ST_SuExtractChannelParameters *pstsuExtractChparam,
                        QString pcDirPath,vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo);


    static DWORD WINAPI WriteData(LPVOID lpParam);

    bool SelChannel(const int64_t pnChNo,
                    int64_t *pchIndex);

    static void ReleaseMemory(LPVOID lpParam);


signals:
    void SigStatus(QString msg);
};

#endif // CCHANNELEXTRACTION_H
