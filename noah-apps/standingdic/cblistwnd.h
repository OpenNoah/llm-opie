/*
 * cblistwnd.h: CBListWnd, the word list window of one standingdic list:
 * the input line on top, 8 headwords on the left with a scroll bar over
 * the list's entries (1 .. m_count), a preview of the current entry on the
 * right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 232); names are ours.
 */
#ifndef CBLISTWND_H
#define CBLISTWND_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "cbfont.h"
#include "cbglobal.h"

class QScrollBar;

class CBListWnd : public NMQWidget
{
    Q_OBJECT
    friend class CBInputWnd;
public:
    CBListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBListWnd();

    void initWordList();
    void initTextView();
    void scrollUpOne();             /* never called (vendor) */
    void scrollDownOne();           /* never called (vendor) */

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);

protected slots:
    void procValueChanged(int value);
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procWordListClicked(QListBoxItem *item);
    void procNextWord();
    void procPrevWord();
    void procEnterFound();

private:
    NMListBox *m_pWordList;         /* +0xc8 */
    NMQTextView *m_pTextView;       /* +0xcc */
    NMInputWidget *m_pInput;        /* +0xd0 */
    int m_row;                      /* +0xd4 selected row, 0..7 */
    int m_unused;                   /* +0xd8 never written or read */
    QScrollBar *m_pScrollBar;       /* +0xdc */
    unsigned int m_index;           /* +0xe0 current entry, 1-based */
    unsigned short m_count;         /* +0xe4 STD_GetEntryCount() */
    bool m_bFound;                  /* +0xe6 the first row starts with the input */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
