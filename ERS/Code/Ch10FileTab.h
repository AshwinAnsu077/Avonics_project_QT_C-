/**********************************************************************************/
/* Project Name: ERS                                                              */
/* Class Name  : CCh10FileTab                                                     */
/*                                                                                */
/* Description : This class is used to download the data from the selected        */
/*               ch10file to the selected memory device location                  */
/**********************************************************************************/

#pragma once
#ifndef CH10FILETAB_H
#define CH10FILETAB_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QTreeWidgetItem>
#include <GlobalData.h>
#include <Global.h>
#include <Global_Types.h>
#include <IRIG.h>
#include <Decode.h>
#include <QProgressBar>
#include <QPushButton>
#include <QMenu>
#include <qfiledialog.h>
#include <QMessageBox>

namespace Ui {
class CCh10FileTab;
}

class CCh10FileTab : public QWidget
{
    Q_OBJECT
private:
    explicit CCh10FileTab(QWidget *parent = nullptr);
public:
    static CCh10FileTab *Instance();
    static CCh10FileTab *pCh10FilesDlg;
    ~CCh10FileTab();

    QFont m_Font;
    int  m_FontSize;
    int m_ColWidth;
    int nTableRow;

    QString m_sPhysicalDrive;
    QString m_sSource ;
    QString m_sDestination;
    QString m_sType;
    QString m_sTotalSize;
    QString m_sActualSize;
    QString m_sStatus;

    QTreeWidgetItem *m_pTWRootNode;
    QTreeWidgetItem *m_pTWSession;
    QTreeWidgetItem *m_pTWChannel;

    QTableWidgetItem *m_pTWSourceName ;
    QTableWidgetItem *m_pTWChannelName ;
    QTableWidgetItem *m_pTWSize     ;
    QTableWidgetItem *m_pTWType;
    ST_TREE_CH10_INFO *m_pstTreeCh10Info;
    vector<ST_TREE_CH10_INFO> vstTreeCH10FileInfo;

    QTreeWidgetItem *  AddRootNode(const QString & name);
    QTreeWidgetItem *  AddSession(QTreeWidgetItem *parent,const QString & name);
    QTreeWidgetItem *  AddChannel(QTreeWidgetItem *parent,const QString & name, int type);
    void SetChannelIcon(QTreeWidgetItem *&pTwChannel, int64_t type);
    uint64_t GetChannelSize(ST_SuStanagFileInfo *pSuStanagFileInfo,  uint32_t pChId);
    void SetChannelListColSize();

    void InitSplitter();
    void InitButtonToolTip();
    void InitListFont();
    void InitTree();
    void DefaultAircraftInfo();
    void InitListChannel();
    void DefaultChannelHeader();
    int GetListColCount();
    void HideExtractionButton();
    void DefaultTreeItemSelected();

    bool Search_Ch10File(char *pCH10File);

    void OnChannelExtraction(QString sSource, QString sDestination, QString sType,QString sTotalSize, QString sStatus,ST_SuExtractChannelParameters *pStExtractChannelParam, ST_SuStanagFileInfo *pstSuStanagFileInfo,vector<ST_TREE_CHANNEL_INFO> pvstTreeChannelInfo);

    int GetStanagCh10FileInfo(char_t *pcPhysicalDrive,ST_SuStanagFileInfo *&pstStanagFileInfo);
    void AddCh10File(char *pPhysicalNumber, ST_SuStanagFileInfo *pstSuStanagFileInfo);

    int GetChannelType(ST_SumatsInformation *stSumatsInformation);

    void SetDefault();
    void ShowExtractionButton(int pState);

    void DisplayChannels(ST_SuStanagFileInfo *pSuStanagFileInfo, QTreeWidgetItem *ppTWCH10File, QTreeWidgetItem *ppTWCurItem);

    void SetTaskCtrlRef( ST_TaskCtrl  *&pstTaskCtrlRef);

    ST_SuStanagFileInfo *GetTreeCH10FileInfo(QString pCh10file);

    ST_TREE_CH10_INFO *&GetTreeCH10Info(QString pCh10file);
    void RemoveTreeCH10FileInfo(QString pCh10file);
    void SetTimeInterval(QString pSessionName,ST_TREE_CH10_INFO *&pstTreeCH10Info);
    ST_Channel_Selection SetChannelTypeOnSelection(QString DiskName, QTreeWidgetItem *pTreeSession);

private:
    CGlobalData *m_pGlobalData;

    QList<CDecode*> ObjDecodelist;
    ST_TaskCtrl *pTaskTableCtrlsRef;
private slots:
    void on_LoadCH10File_clicked();
    void on_ExtractChannel_clicked();
    void on_RemoveCh10File_clicked();
    void on_treeWidget_itemClicked(QTreeWidgetItem *item, int column);

signals:
    void SigCreateTask(QString Source,QString Destination, QString TotalSize,QString ActualSize,QString status);
    void SigStatus(QString msg);
private:
    Ui::CCh10FileTab *ui;
};

#endif // CH10FILESDLG_H
