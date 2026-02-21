/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CGlobalData                                                      */
/*                                                                                */
/* Description : This class is used to reuse the methods in other classes         */
/*                                                                                */
/*               It is also used to scan the device connected to computer         */
/*                                                                                */
/* Created On:   06-07-2023                                                       */
/**********************************************************************************/
/*            Modification History                                                */
/**********************************************************************************/
/* SL NO  | Rev No    | Modified Date| Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/

#include "GlobalData.h"
//#include "ConfigXML.h"

// initialize the m_pDataManagementTab variable
CGlobalData *CGlobalData::pGlobalData=nullptr;

/**********************************************************************************/
/* Method Name : CGlobalData                                                      */
/* Purpose     : This function is used to initialize of CGlobalData object        */
/* Parameters  : NIL                                                              */
/* Return Value: NIL                                                              */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CGlobalData::CGlobalData()
{

}

/**********************************************************************************/
/* Method Name : ~CGlobalData                                                     */
/* Purpose     : This function is used to release of CGlobalData object           */
/* Parameters  : NIL                                                              */
/* Return Value: NIL                                                              */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CGlobalData::~CGlobalData()
{

}

/**********************************************************************************/
/* Method Name : Instance                                                         */
/* Purpose     : This function is used to return CGlobalData object               */
/* Parameters  : NIL                                                              */
/* Return Value: CGlobalData *                                                    */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
CGlobalData *CGlobalData::Instance()
{
    if(pGlobalData==nullptr)
    {
        pGlobalData = new CGlobalData;
    }
    return pGlobalData;
}



/**********************************************************************************/
/* Method Name : GetCH10Size                                                      */
/* Purpose     : This function is used to return Maximum size of Ch10 file        */
/* Parameters  : 1. Parameter - pstTreeCH10Info (input)                           */
/*                  Type - ST_TREE_CH10_INFO *                                    */
/*                  Passed - pass by Reference                                    */
/* Return Value: uint64_t                                                         */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
uint64_t CGlobalData::GetCH10Size(ST_TREE_CH10_INFO *pstTreeCH10Info)
{
    uint64_t uTotalSize = 0;
    uTotalSize = pstTreeCH10Info->pstSuStanagFileInfo->uFileBlkCnt * 512;
    return uTotalSize;
}



/**********************************************************************************/
/* Method Name : GetDataSize                                                      */
/* Purpose     : This function is used to convert byte to memory format gb,kb,mb  */
/*               depending on the byte size.                                      */
/* Parameters  : 1. Parameter - pSize (input)                                     */
/*                  Type - uint64_t                                               */
/*                  Passed - pass by value                                        */
/* Return Value: QString                                                          */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
QString CGlobalData::GetDataSize(uint64_t pSize)
{
    double fDataSize = pSize;

    if(fDataSize >= static_cast<double>(CONST_GB))
    {
        sSize = QString().asprintf("%.5f GB",static_cast<double>(fDataSize /static_cast<double>(CONST_GB)));
    }
    else if(fDataSize >= static_cast<double>(CONST_MB))
    {
        sSize = QString().asprintf("%.5f MB",static_cast<double>(fDataSize /static_cast<double>(CONST_MB)));
    }
    else if(fDataSize >= static_cast<double>(CONST_KB))
    {
        sSize = QString().asprintf("%.5f KB",static_cast<double>(fDataSize / static_cast<double>(CONST_KB)));
    }
    else
    {
        sSize = QString().asprintf("%.5f bytes",fDataSize );
    }
    return sSize;
}


/**********************************************************************************/
/* Method Name :  isCartridge                                                     */
/* Purpose     : This function is used to return true if source is cartridge      */
/*               else return false.                                               */
/* Parameters  : 1. Parameter - pcSource (input)                                  */
/*                  Type - char_t *                                               */
/*                  Passed - pass by value                                        */
/* Return Value: bool                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
bool CGlobalData::isCartridge(char_t *pcSource)
{
    bool bFlag = false;
    int nColen=0;
    int nBkSlash=0;

    QString sSource = pcSource;

    nColen = sSource.indexOf(":");

    nBkSlash = sSource.indexOf("\\\\.\\");

    // check for :
    if(nColen>=0)
    {
        sSource= sSource.mid(nColen);
        bFlag = false;
    }
    else //if((nColen==0) && (nBkSlash>0))
    {
        sSource= sSource.mid(nBkSlash);
        bFlag = true;
    }

    return bFlag;
}

/**********************************************************************************/
/* Method Name :  isPhysicalDrive                                                 */
/* Purpose     : This function is used to return true if source is not cartridge  */
/*               else return false.                                               */
/* Parameters  : 1. Parameter - pcSource (input)                                  */
/*                  Type - char_t *                                               */
/*                  Passed - pass by value                                        */
/* Return Value: bool                                                             */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
bool CGlobalData::isPhysicalDrive(char_t * pcSource)
{
    bool bFlag = false;
    int nColen=0;
    int nBkSlash=0;

    QString sSource = pcSource;

    nColen = sSource.indexOf(":");

    nBkSlash = sSource.indexOf("\\\\.\\");

    // check for :
    if(nColen>=0)
    {
        sSource= sSource.mid(nColen);
        bFlag = true;
    }
    else //if((nColen==0) && (nBkSlash>0))
    {
        sSource= sSource.mid(nBkSlash);
        bFlag = false;
    }

    return bFlag;
}





/**********************************************************************************/
/* Method Name : GetDatationtoString                                              */
/* Purpose     : This function is used to return formated datation in string format*/
/* Parameters  : 1. Parameter - stDatation (input)                                */
/*                  Type - STDatation                                             */
/*                  Passed - pass by value                                        */
/* Return Value: QString                                                          */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
QString CGlobalData::GetDatationtoString(STDatation stDatation)
{
    QString sTime;

    if( stDatation.DayOfYear ==0 &&
            stDatation.Hour == 0 &&
            stDatation.Minute == 0 &&
            stDatation.Second == 0 &&
            stDatation.MilliSecond == 0)
    {
        sTime = QString().asprintf("----");
    }
    else
    {
        sTime = QString().asprintf("%03d.%02d:%02d:%02d.%03d", stDatation.DayOfYear,
                                   stDatation.Hour,
                                   stDatation.Minute,
                                   stDatation.Second,
                                   stDatation.MilliSecond);
    }
    return sTime;
}

/**********************************************************************************/
/* Method Name : GetDateTimetoString                                              */
/* Purpose     : This function is used to format create date and create time in   */
/*               string format and returns same                                   */
/* Parameters  : 1. Parameter - puCreateDate (input)                              */
/*                  Type - uint8_t*                                               */
/*                  Passed - pass by Reference                                    */
/*               2. Parameter - puCreateTime (input)                              */
/*                  Type - uint8_t*                                               */
/*                  Passed - pass by Reference                                    */
/* Return Value: QString                                                          */
/*                                                                                */
/**********************************************************************************/
/*                          Modification History                                  */
/**********************************************************************************/
/* SL NO  | VER No    | REV DATE     | Author     | Breif Desc                    */
/**********************************************************************************/
/*   1    |   1.0     |  06-07-2023  | Praveen P  | Initial                       */
/**********************************************************************************/
QString CGlobalData::GetDateTimetoString(uint8_t *puCreateDate, uint8_t *puCreateTime)
{
    QString sDateTime;
    sDateTime = QString().asprintf("%c%c/%c%c/%c%c%c%c %c%c:%c%c:%c%c.%c%c",
                                   puCreateDate[0],
            puCreateDate[1],
            puCreateDate[2],
            puCreateDate[3],
            puCreateDate[4],
            puCreateDate[5],
            puCreateDate[6],
            puCreateDate[7],
            puCreateTime[0],
            puCreateTime[1],
            puCreateTime[2],
            puCreateTime[3],
            puCreateTime[4],
            puCreateTime[5],
            puCreateTime[6],
            puCreateTime[7]
            );
    return sDateTime;
}


