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

#ifndef CGLOBALDATA_H
#define CGLOBALDATA_H

#include <Global.h>
#include <Global_Types.h>
#include <IRIG.h>

#include <qstring.h>


class CGlobalData
{
private:
    CGlobalData();
    QString sSize;
public:

    static CGlobalData *Instance();
    static CGlobalData *pGlobalData;
    ~CGlobalData();

    //uint64_t GetMaxStanagSize(ST_SuStanagDrive *pstSuStanagDrive);
   // uint64_t GetsuSessionSize(ST_SuStanagDrive *pstSuStanagDrive, uint16_t pDir, uint16_t pSession);
    QString GetDataSize(uint64_t pSize);

    bool isCartridge(char_t * pcSource);
    bool isPhysicalDrive(char_t * pcSource);


    QString GetDatationtoString(STDatation stDatation);
    QString GetDateTimetoString( uint8_t *puCreateDate, uint8_t *puCreateTime);

    int GetDiskBlockSize(char_t *pDestinationFile);

    //void InitReadThreadArrtibute(QString Source, ST_ThreadParam *&pstThreadParam);
    //void InitWriteThreadArrtibute(QString sDestination, ST_ThreadParam *&pstThreadParam);

    //uint64_t GetSessionSize(ST_SuStanagDrive *pstSuStanagDrive, ST_TREE_SESSION_INFO pstTreeSessionInfo);
    uint64_t GetCH10Size(ST_TREE_CH10_INFO *pstTreeCH10Info);
};

#endif // CGLOBALDATA_H
