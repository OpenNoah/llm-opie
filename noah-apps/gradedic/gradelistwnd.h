/*
 * gradelistwnd.h: GRADEListWnd, the word list window of gradedic: the input
 * line on top, the level's headword list on the left with its scroll bar, a
 * preview of the current entry on the right; fuzzy search.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 256); names are ours.
 */
#ifndef GRADELISTWND_H
#define GRADELISTWND_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "gradefont.h"
#include "gradeglobal.h"

class QScrollBar;
class QTimer;
class GRADEDetailWnd;
struct FuzzySearchContext;

/* Private data (new'd in the constructor, 12 bytes). */
struct GRADEListWndPrivate
{
    int value;                      /* +0 */
    int max;                        /* +4 */
    QTimer *timer;                  /* +8 the "no word found" delay */
};

class GRADEListWnd : public NMQWidget
{
    Q_OBJECT
public:
    GRADEListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GRADEListWnd();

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
    void procNextLine();
    void procPrevLine();
    void captureFocus();
    void doFuzzySearch(const QString &text);
    void fuzzySearchScroll(int value);
    void fuzzySearchForewardOne();
    void fuzzySearchBackwardOne();
    void fuzzySearchForewardPage();
    void fuzzySearchBackwardPage();
    void procNotFound();

private:
    QScrollBar *m_pScrollBar;       /* +0xc8 */
    NMInputWidget *m_pInput;        /* +0xcc */
    int m_row;                      /* +0xd0 */
    unsigned int m_index;           /* +0xd4 */
    NMListBox *m_pWordList;         /* +0xd8 */
    NMQTextView *m_pTextView;       /* +0xdc */
    GRADEDetailWnd *m_pDetail;      /* +0xe0 */
    FuzzySearchContext *m_pFuzzy;   /* +0xe4 */
    bool m_bFuzzy;                  /* +0xe8 */
    unsigned int m_fuzzyTotal;      /* +0xec */
    bool m_bSetting;                /* +0xf0 */
    GRADEListWndPrivate *d;         /* +0xf4 */
    unsigned short m_max;           /* +0xf8 entries of the level - 1 */
    bool m_bTextReady;              /* +0xfa a scroll step waits for the preview */
    bool m_b0fb;                    /* +0xfb set, never read */
    char *m_pBuf;                   /* +0xfc malloc(766) */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
