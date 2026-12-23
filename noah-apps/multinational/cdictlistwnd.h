/*
 * cdictlistwnd.h: CDictListWnd, the start window of multinational: the list
 * of the installed dictionaries (*.lan). The list is kept in
 * Settings/muldict.ini; the title button searches the disk and the card again.
 * MulLabel is the "Cancel" box shown during the search.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 4344); names are ours unless noted.
 */
#ifndef CDICTLISTWND_H
#define CDICTLISTWND_H

#include <qlabel.h>
#include <qmap.h>
#include "cbasewnd.h"

class QListBoxItem;
class QTimer;
class CInputWnd;
class DICTListBox;

/* A dictionary, and a record of muldict.ini (516 bytes; the struct's name is
   the vendor's). Packed: the vendor reads and writes the id unaligned. */
struct tagMulDictList {
    int id;                         /* MulDictID */
    char name[256];                 /* GBK */
    char path[256];
} __attribute__((packed));

class MulLabel : public QLabel
{
    Q_OBJECT
public:
    MulLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0) : QLabel(parent, name, f) {}

    /* Vendor quirk: other events skip QLabel's and QFrame's event(). */
    bool event(QEvent *e)
    {
        if (e->type() == QEvent::MouseButtonRelease)
            emit clicked();
        return QWidget::event(e);
    }

signals:
    void clicked();
};

class CDictListWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CDictListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CDictListWnd();

    void ShowDictList();
    void SaveFileNameToIniFile(char *file);
    void RecursionSearch(char *dir, char *ext);
    void SaveFileNameToStruct(char *file);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

public slots:
    void ChangeAllowFlag();
    void StartSearch();
    void OnBtnSearchClick();
    void show();
    virtual void close();

private slots:
    void OnClickedAtLabel();
    void OnClickedAtItem(QListBoxItem *item);
    void ClickedListTopUpKey(QListBoxItem *item);
    void ClickedListBottomDownKey(QListBoxItem *item);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    int m_unused;                   /* +0xd0 never used (vendor) */
    MulLabel *m_pLabel;             /* +0xd4 */
    DICTListBox *m_pList;           /* +0xd8 */
    CInputWnd *m_pInputWnd;         /* +0xdc */
    int m_unused2;                  /* +0xe0 never used (vendor) */
    QTimer *m_pTimer;               /* +0xe4 StartSearch; never started (vendor) */
    QMap<int, tagMulDictList *> *m_pDicts;  /* +0xe8 by the row of the list */
    QString m_picDir;               /* +0xec never read (vendor) */
    bool m_bStop;                   /* +0xf0 stops the search; no search is running */
    bool m_bAllow;                  /* +0xf1 a click opens a dictionary */
    bool m_bFirst;                  /* +0xf2 the list has not been shown yet */
    int m_count;                    /* +0xf4 found dictionaries; never read (vendor) */
    char m_iniFile[4096];           /* +0xf8 */
};

#endif
