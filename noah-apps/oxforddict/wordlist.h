/*
 * wordlist.h: OXWordList, the word list window of oxforddict: the input
 * line on top, 8 headwords on the left with a scroll bar over all entries,
 * the current entry on the right; fuzzy search ('*' and '?').
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 276); names are ours.
 */
#ifndef WORDLIST_H
#define WORDLIST_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "dictengine.h"
#include "oxglobal.h"

class QScrollBar;
class QListBoxItem;
class OXDisplay;
class OXParser;

class OXWordList : public NMQWidget
{
    Q_OBJECT
public:
    OXWordList(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~OXWordList();

    int IsSubString(QString input, QString headword);
    void fuzzySearchBackwardPage();
    void fuzzySearchForewardPage();
    void fuzzySearchScroll(unsigned int value);
    void fuzzySearchBackwardOne();
    void fuzzySearchForewardOne();
    void displayWordList(unsigned int index);
    void displayWordContent(unsigned int index);
    void doFuzzySearch(const QString &text);
    void prevPage();
    void nextPage();
    void nextWord();
    void prevWord();
    void getDataAndDsp(const QString &text);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procTextChanged(const QString &text);
    void procValueChanged(int value);
    void procSliderReleased();
    void procNextLine();
    void procPrevLine();
    void procNextPage();
    void procPrevPage();
    void procSelected(int row);
    void procSelectionChanged();
    void procPressed(QListBoxItem *item);

private:
    OXDisplay *m_pDisplay;          /* +0xc8 the entry window, created once */
    int m_unused1;                  /* +0xcc never used (vendor) */
    NMInputWidget *m_pInput;        /* +0xd0 */
    QWidget *m_pUnused;             /* +0xd4 0, deleted by the destructor (vendor) */
    NMListBox *m_pList;             /* +0xd8 */
    NMQTextView *m_pView;           /* +0xdc */
    QScrollBar *m_pScrollBar;       /* +0xe0 */
    int m_unused2;                  /* +0xe4 never used (vendor) */
    unsigned int m_index;           /* +0xe8 the entry in the first row */
    short m_row;                    /* +0xec the selected row, 0..7 */
    unsigned int m_count;           /* +0xf0 the number of entries */
    unsigned char m_bUnused1;       /* +0xf4 set to TRUE, never read (vendor) */
    unsigned char m_bUnused2;       /* +0xf5 set to FALSE, never read (vendor) */
    unsigned char m_bNotFound;      /* +0xf6 the input was not found */
    OXParser *m_pParser;            /* +0xf8 */
    FuzzySearchContext *m_pFuzzy;   /* +0xfc malloc'd, filled by FuzzySearchInit */
    bool m_bFuzzy;                  /* +0x100 the input has a wildcard */
    unsigned int m_fuzzyTotal;      /* +0x104 the largest match count seen */
    bool m_bSetting;                /* +0x108 set while the code moves the scroll bar */
    unsigned int m_fuzzyValue;      /* +0x10c fuzzy mode: the scroll bar position */
    unsigned int m_fuzzyMax;        /* +0x110 fuzzy mode: the scroll bar range */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
