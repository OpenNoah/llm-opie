/*
 * neclistwnd.h: NECListWnd, the word list window of 新英汉 (newecdic):
 * the input line on top, the headword list on the left with its scroll bar,
 * a preview of the current entry on the right; fuzzy search.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 260); names are ours.
 */
#ifndef NECLISTWND_H
#define NECLISTWND_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "necfont.h"

class QScrollBar;
class QTimer;
class ParserBase;
class NECDetailWnd;
struct FuzzySearchContext;

/* Eats the cursor keys the word list would act on (installed on the list
   box; the list window scrolls itself). */
class NECWordListKeyEater : public QObject
{
public:
    NECWordListKeyEater(QObject *parent) : QObject(parent) {}
protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress) {
            QKeyEvent *ke = (QKeyEvent *)e;
            if (ke->key() == Key_Prior || ke->key() == Key_Next || ke->key() == Key_F9 || ke->key() == Key_F10
                || ke->key() == Key_Up || ke->key() == Key_Down)
                return TRUE;
        }
        return FALSE;
    }
};

/* Private data (new'd in the constructor, 20 bytes). */
struct NECListWndPrivate
{
    int unused;                     /* +0, never written */
    NECWordListKeyEater *eater;     /* +4 */
    int value;                      /* +8 fuzzy mode: the scroll bar position */
    int max;                        /* +12 fuzzy mode: the scroll bar range */
    QTimer *timer;                  /* +16 the "no word found" delay */
};

class NECListWnd : public NMQWidget
{
    Q_OBJECT
public:
    NECListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NECListWnd();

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
#ifdef NOAH_HOST_RESIZE
    int rows() const;
    void fitRows();
#endif
    QScrollBar *m_pScrollBar;       /* +0xc8 */
    int m_row;                      /* +0xcc */
    unsigned int m_index;           /* +0xd0 */
    NMListBox *m_pWordList;         /* +0xd4 */
    NMQTextView *m_pTextView;       /* +0xd8 */
    NECDetailWnd *m_pDetail;        /* +0xdc */
    FuzzySearchContext *m_pFuzzy;   /* +0xe0 malloc'd, filled by FuzzySearchInit */
    bool m_bFuzzy;                  /* +0xe4 the input has a wildcard (* or ?) */
    unsigned int m_fuzzyTotal;      /* +0xe8 largest match count seen */
    bool m_bSetting;                /* +0xec set while the scroll bar is moved by the code */
    NECListWndPrivate *d;           /* +0xf0 */
    ParserBase *m_pParser;          /* +0xf4 */
    NMInputWidget *m_pInput;        /* +0xf8 */
    unsigned char m_bAddDict;       /* +0xfc NEC_DictInit_Add result, stored truncated (no != 0) */
    bool m_bTextReady;              /* +0xfd set by initTextView, cleared by a scroll bar step */
    unsigned int m_count;           /* +0x100 entries of the main dictionary */
};

#endif
