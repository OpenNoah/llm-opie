/*
 * FileSelectWnd.h: FileSelectWnd, the list of books and ebook's first window.
 *
 * Reconstructed from the vendor binary (276 bytes); member names are ours.
 */
#ifndef FILESELECTWND_H
#define FILESELECTWND_H

#include <qstring.h>
#include "AbstractWnd.h"
#include "commonfuncs.h"

class QLabel;
class QTimer;
class NMFileBrowser;
class SearchFileNameByKeyWnd;

class FileSelectWnd : public AbstractWnd
{
    Q_OBJECT
public:
    FileSelectWnd(QWidget *parent = 0);
    ~FileSelectWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button b);
    void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void procDelete();
    void procClear();
    void procAdd();
    void procAutoAdd();
    void SearchFileNameByKey(const char *key);
    void procBack();
    void ReturnMainProg();
    void readConfigFile();
    void saveConfigFile();
    void procHelp();
    void SelectFile(QListViewItem *item);
    void procDoubleClicked(QListViewItem *item);
    void endOpenFile();
    void DealKeyWordsSearch(const QString &words);
    void procTimeOut();
    void procCreateHint();

protected:
    int InitConstructData();
    int FreeConstructData();
    int IsReady();
    T_FileInfo *CreateFileInfo(const char *path, const char *name, UINT32 id);
    void SearchFiles(char *dir);
    int LoadFiles(T_FileInfo **list);
    void SaveFiles(T_FileInfo *list);
    void ShowFiles(T_FileInfo *list);
    void DeleteFileInfo(UINT32 id);
    void RemoveIteminListView();
    void ShowReadOperationWnd(T_FileInfo *info);
    void ShowSearchFileNameByKeyWnd();
    QListViewItem *LocateListViewItem(T_FileInfo *info);
    UINT32 GetTextWidth(const char *pcFileName);
    void AdjustColumnWidth();
    void ClearList();
    void Quit();
    void RepaintTitle();
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    void closeEvent(QCloseEvent *e)
    {
        procBack();
        e->accept();
    }

private:
    int m_busy;                         /* 1: while files are searched */
    unsigned int m_id;                  /* of the next book */
    int m_count;                        /* added */
    NMFileBrowser *m_browser;
    QString m_current;                  /* the name to select at the start */
    QTimer *m_timer;
    SearchFileNameByKeyWnd *m_search;
    NMQListView *m_list;
    int m_unusedE8[4];
    QLabel *m_hint;
    int m_unusedFC[2];
    QListViewItem *m_item;              /* the opened one */
    T_FileInfo **m_files;
    T_FileInfo *m_info;                 /* the selected book */
    bool m_first;
};

#endif
