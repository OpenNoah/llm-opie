/*
 * lmeclistwnd.h: LmecListWnd, the word list window of 朗文双解 (longman):
 * the input line on top, the headword list on the left with its scroll bar,
 * a preview of the current entry on the right; fuzzy search.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 264); names are ours.
 */
#ifndef LMECLISTWND_H
#define LMECLISTWND_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "lmecfont.h"

class QScrollBar;
class QTimer;
class ParserBase;
class LmecDetailWnd;
struct FuzzySearchContext;

/* Private data (new'd in the constructor, 12 bytes). */
struct LmecListWndPrivate
{
    int value;                      /* +0 fuzzy mode: the scroll bar position */
    int max;                        /* +4 fuzzy mode: the scroll bar range */
    QTimer *timer;                  /* +8 the "no word found" delay */
};

class LmecListWnd : public NMQWidget
{
    Q_OBJECT
public:
    LmecListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmecListWnd();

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
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    void inputChanged(const QString &text);
    void procValueChanged(int value);
    void procWordListClicked(QListBoxItem *item);
    void procNextWord();
    void procPrevWord();
    void procNextPage();
    void procPrevPage();
    void captureFocus();
    void doFuzzySearch(const QString &text);
    void fuzzySearchScroll(int value);
    void fuzzySearchForewardOne();
    void fuzzySearchBackwardOne();
    void fuzzySearchForewardPage();
    void fuzzySearchBackwardPage();
    void procNotFound();
    void procPrevLine();
    void procNextLine();

private:
    QScrollBar *m_pScrollBar;       /* +0xc8 */
    int m_row;                      /* +0xcc */
    unsigned int m_top;             /* +0xd0 the first row's entry (page keys) */
    unsigned int m_index;           /* +0xd4 */
    NMListBox *m_pWordList;         /* +0xd8 */
    NMQTextView *m_pTextView;       /* +0xdc */
    int m_i0e0;                     /* +0xe0 never used */
    LmecDetailWnd *m_pDetail;       /* +0xe4 */
    FuzzySearchContext *m_pFuzzy;   /* +0xe8 malloc'd, filled by FuzzySearchInit */
    bool m_bFuzzy;                  /* +0xec the input has a wildcard (* or ?) */
    unsigned int m_fuzzyTotal;      /* +0xf0 largest match count seen */
    bool m_bSetting;                /* +0xf4 set while the scroll bar is moved by the code */
    LmecListWndPrivate *d;          /* +0xf8 */
    ParserBase *m_pParser;          /* +0xfc */
    NMInputWidget *m_pInput;        /* +0x100 */
    bool m_bListReady;              /* +0x104 set by procValueChanged, cleared by an Up/Down
                                       that scrolls the list */
    unsigned char m_bTextReady;     /* +0x105 set by initTextView, cleared by a scroll bar step */
};

#endif
