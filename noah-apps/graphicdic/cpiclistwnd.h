/*
 * cpiclistwnd.h: CPicListWnd, the pictures of one subject by name.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 244); names are ours.
 */
#ifndef CPICLISTWND_H
#define CPICLISTWND_H

#include "cbasewnd.h"

class CShowPicWnd;
class QIconView;
class QIconViewItem;
class QLabel;

class CPicListWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CPicListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CPicListWnd();

    void ShowPicList(int classId);

public slots:
    void show();
    virtual void close();

private slots:
    void clickedAtItem(QIconViewItem *item);
    void currentChangedAtItem(QIconViewItem *item);

#ifdef NOAH_HOST_RESIZE
private slots:
    void Arrange();
#endif

protected:
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    int m_classId;                  /* +0xd0 from 1 on */
    int m_unused;                   /* +0xd4 never used (vendor) */
    QString m_picDir;               /* +0xd8 never read (vendor) */
    QLabel *m_pBanner;              /* +0xdc */
    int m_unused2;                  /* +0xe0 never used (vendor) */
    QIconView *m_pView;             /* +0xe4 */
    QIconViewItem *m_pCurItem;      /* +0xe8 the one with the hand */
    int m_unused3;                  /* +0xec never used (vendor) */
    CShowPicWnd *m_pShowPicWnd;     /* +0xf0 */
};

#endif
