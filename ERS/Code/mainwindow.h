#pragma once
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QTabWidget>

#include "Ch10FileTab.h"
#include "StatusTab.h"
#include "TaskTab.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    CCh10FileTab *pCh10FileTab;
    CStatusTab *pStatusTab;
    CTaskTab *pTaskTab;
    QString m_sStatusTab;
    int m_MaxCol;


    void InitTabObject();
    void InitOperationTabCtrl();
    void InitStatusTabCtrl();
private:
    Ui::MainWindow *ui;
signals:
    void SigListTaskColSize();
private slots:
    void on_statustab_currentChanged(int index);
};
#endif // MAINWINDOW_H
