/*
 * hydcdlistwnd.h: HYDCDListWnd, the word list window of 汉英大辞典 (cedict):
 * the input line on top, the headword list on the left with its scroll bar,
 * a preview of the current entry on the right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 244); names are ours.
 */
#ifndef HYDCDLISTWND_H
#define HYDCDLISTWND_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"

class QScrollBar;
class QTimer;
class LmceParser;
class HYDCDDetailWnd;

/* Eats the cursor keys the word list would act on (installed on the list
 * box; the list window scrolls itself). */
class HYDCDWordListKeyEater : public QObject
{
public:
    HYDCDWordListKeyEater(QObject *parent) : QObject(parent) {}
protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress) {
            QKeyEvent *ke = (QKeyEvent *)e;
            if (ke->key() == Key_Prior || ke->key() == Key_Next || ke->key() == Key_Up || ke->key() == Key_Down)
                return TRUE;
        }
        return FALSE;
    }
};

/* Private data (new'd in the constructor, 20 bytes). */
struct HYDCDListWndPrivate
{
    int unused;                     /* +0, never written */
    HYDCDWordListKeyEater *eater;   /* +4 */
    int first;                      /* +8 zeroed, never read */
    int second;                     /* +12 zeroed, never read */
    QTimer *timer;                  /* +16 the "no word found" delay */
};

class HYDCDListWnd : public NMQWidget
{
    Q_OBJECT
public:
    HYDCDListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~HYDCDListWnd();

    void setText(const QString &text);
    void initWordList();
    void initTextView();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procValueChanged(int value);
    void procWordListClicked(QListBoxItem *item);
    void procNextWord();
    void procPrevWord();
    void captureFocus();
    void changeflag() { m_bKeyBusy = FALSE; }
    void procNotFound();

private:
    bool m_bKeyBusy;                /* +0xc6 (in NMQWidget's tail padding) set by Up/Down,
                                       cleared 100 ms later by changeflag() */
    QScrollBar *m_pScrollBar;       /* +0xc8 */
    int m_row;                      /* +0xcc selected row of the list (0..7, -1: none) */
    unsigned int m_index;           /* +0xd0 entry index of the selected row */
    NMListBox *m_pWordList;         /* +0xd4 */
    NMQTextView *m_pTextView;       /* +0xd8 */
    int m_unused0dc;                /* +0xdc */
    NMInputWidget *m_pInput;        /* +0xe0 */
    HYDCDDetailWnd *m_pDetail;      /* +0xe4 */
    bool m_bSetting;                /* +0xe8 set while the scroll bar is moved by the code */
    HYDCDListWndPrivate *d;         /* +0xec */
    LmceParser *m_pParser;          /* +0xf0 */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

extern unsigned int g_totalNum;

#endif
