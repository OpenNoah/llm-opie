/*
 * wordlist.h: LmddWordList, the word list window of 朗文当代 (lmdd_dict):
 * the input line on top, the headword list on the left with its scroll
 * bar, a preview of the current entry on the right; fuzzy search.
 * newecdic's NECListWnd with 0-based entry indices and the entry window
 * opened through procWordListEnter.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 264); names are ours.
 */
#ifndef WORDLIST_H
#define WORDLIST_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "lmddglobal.h"

class QScrollBar;
class QTimer;
class ParserBase;
class SetupDialog;
class LmddDisplay;
struct FuzzySearchContext;

/* Eats the cursor keys the word list would act on (installed on the list
   box; the list window scrolls itself). */
class LmddWordListKeyEater : public QObject
{
public:
    LmddWordListKeyEater(QObject *parent) : QObject(parent) {}
protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress) {
            QKeyEvent *ke = (QKeyEvent *)e;
            if (ke->key() == Key_Prior || ke->key() == Key_Next || ke->key() == Key_Up
                || ke->key() == Key_Down)
                return TRUE;
        }
        return FALSE;
    }
};

/* Private data (new'd in the constructor, 16 bytes). */
struct LmddWordListPrivate
{
    LmddWordListKeyEater *eater;    /* +0 */
    int value;                      /* +4 fuzzy mode: the scroll bar position */
    int max;                        /* +8 fuzzy mode: the scroll bar range */
    QTimer *timer;                  /* +12 the "no word found" delay */
};

class LmddWordList : public NMQWidget
{
    Q_OBJECT
public:
    LmddWordList(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmddWordList();

    void setText(const QString &text);
    void initWordList();
    void initTextView();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procValueChanged(int value);
    void procWordListClicked(QListBoxItem *item);
    void procWordListEnter(int index);
    void procNextWord();
    void procPrevWord();
    void captureFocus();
    void doFuzzySearch(const QString &text);
    void fuzzySearchScroll(int value);
    void fuzzySearchForewardOne();
    void fuzzySearchBackwardOne();
    void fuzzySearchForewardPage();
    void fuzzySearchBackwardPage();
    void procNotFound();
    void procEnterFound();

private:
    QScrollBar *m_pScrollBar;       /* +0xc8 */
    int m_row;                      /* +0xcc */
    unsigned int m_index;           /* +0xd0 */
    NMListBox *m_pWordList;         /* +0xd4 */
    NMQTextView *m_pTextView;       /* +0xd8 */
    LmddDisplay *m_pDisplay;        /* +0xdc made once, kept */
    SetupDialog *m_pSetup;          /* +0xe0 */
    FuzzySearchContext *m_pFuzzy;   /* +0xe4 malloc'd, filled by FuzzySearchInit */
    bool m_bFuzzy;                  /* +0xe8 the input has a wildcard (* or ?) */
    unsigned int m_fuzzyTotal;      /* +0xec largest match count seen */
    bool m_bSetting;                /* +0xf0 set while the scroll bar is moved by the code */
    LmddWordListPrivate *d;         /* +0xf4 */
    ParserBase *m_pParser;          /* +0xf8 */
    NMInputWidget *m_pInput;        /* +0xfc */
    bool m_bTextReady;              /* +0x100 set by initTextView, cleared by a scroll bar step */
    unsigned int m_count;           /* +0x104 the last entry index (entry count - 1) */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
