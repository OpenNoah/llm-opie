/*
 * cclasslistwnd.h: CClassListWnd, graphicdic's start window: the subjects as
 * folders, fourteen on a page.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 304); names are ours.
 */
#ifndef CCLASSLISTWND_H
#define CCLASSLISTWND_H

#include <qtimer.h>
#include "cbasewnd.h"

class CPicListWnd;
class QIconView;
class QIconViewItem;
class QLabel;
class QScrollBar;

class CClassListWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CClassListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CClassListWnd();

public slots:
    void OnScrollValueChanged(int value);
    void show();
    virtual void close();

private slots:
    void InitData();
    void clickedAtItem(QIconViewItem *item);
    void currentChangedAtItem(QIconViewItem *item);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    void ShowFolder();
#ifdef NOAH_HOST_RESIZE
    int PageFolders() const;        /* folders that fit the window */
    int LastFirst() const;          /* the largest m_first of a page */
    int m_page;                     /* PageFolders() when last shown */
#endif

    CPicListWnd *m_pPicListWnd;     /* +0xd0 made when first needed */
    QString m_picDir;               /* +0xd4 never read (vendor) */
    unsigned int m_classNum;        /* +0xd8 */
    unsigned int m_nameNum;         /* +0xdc names in m_pNames */
    unsigned int m_first;           /* +0xe0 index of the first folder shown */
    char *m_pNames;                 /* +0xe4 15 bytes each */
    QLabel *m_pBanner;              /* +0xe8 */
    int m_unused[2];                /* +0xec never used (vendor) */
    QIconView *m_pView;             /* +0xf4 */
    QScrollBar *m_pScroll;          /* +0xf8 */
    int m_unused2;                  /* +0xfc never used (vendor) */
    QTimer m_timer;                 /* +0x100 only stopped, never started (vendor) */
    bool m_bInited;                 /* +0x12c */
};

#endif
