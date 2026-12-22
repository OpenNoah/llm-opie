/*
 * wordlist.h: NETWordList, the word list window of prodic (专业词典): the
 * input line on top, 8 headwords on the left with a scroll bar over all
 * entries, the current entry's text on the right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x1414); names are ours, except m_dwCurrItem and m_iHighlightItem
 * (from its debug output).
 */
#ifndef WORDLIST_H
#define WORDLIST_H

#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "netglobal.h"
#include "netengine.h"

#define NET_PAGE_NUM_MAX 7      /* the last row (vendor's name, from its debug output) */

class QScrollBar;
class QListBoxItem;
class NETDisplay;

/* What a list row shows: the engine's record, with the index as the prodic
   vendor code reads it (a short; the low 16 bits of the entry's index). */
struct NETWord {
    unsigned short index;
    char word[NET_WORDLIST_HEADWORD_SIZE];
} __attribute__((packed));

class NETWordList : public NMQWidget
{
    Q_OBJECT
public:
    NETWordList(const QString &text, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NETWordList();

    void createTopBar();
    void createListWidget();
    bool adjustWildcard(QString &text);
    void showSouXue();
    void showDisplay();
    void displayWordList(unsigned int index);
    void initTextView();
    void getDataAndDsp(const QString &text);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                       QString newword) const;

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

signals:
    void signal_close();

protected slots:
    void procSelectionChanged(QListBoxItem *item);
    void procSetting();
    void procReview();
    void procNewWord();
    void doReview();
    void slot_displayclose();
    void procPrevLine();
    void procNextLine();
    void procTextChanged(const QString &text);
    void procValueChanged(int value);
    void procWordListClicked(QListBoxItem *item);
    void procNextWord();
    void procPrevWord();
    void procNextPage();
    void procPrevPage();

private:
    NMInputWidget *m_pInput;        /* +0xc8 */
    NMListBox *m_pList;             /* +0xcc */
    NMQTextView *m_pView;           /* +0xd0 the current entry's text */
    QScrollBar *m_pScrollBar;       /* +0xd4 */
    int m_unusedD8;                 /* +0xd8 never used (vendor) */
    unsigned int m_dwCurrItem;      /* +0xdc the current entry */
    short m_iHighlightItem;         /* +0xe0 the current row, -1: none */
#ifdef NOAH_HOST_RESIZE
    NETWord m_words[64];            /* NOAH_ROWS_MAX */
#else
    NETWord m_words[8];             /* +0xe2 the rows */
#endif
    NETEntry m_entry;               /* +0x8ea the entry on the right */
    bool m_unused12E9;              /* +0x12e9 set, never read (vendor) */
    bool m_unused12EA;              /* +0x12ea the same */
    bool m_unused12EB;              /* +0x12eb the same */
    bool m_bFound;                  /* +0x12ec a row is current */
    bool m_bNoEnter;                /* +0x12ed Enter does nothing; always FALSE (vendor) */
    bool m_unused12EE;              /* +0x12ee set, never read (vendor) */
    char *m_pUnused;                /* +0x12f0 one byte, 0x1f (vendor) */
    char m_unused12F4[280];         /* +0x12f4 never used (vendor); newstandard has its
                                       wildcard search's state here */
    NETDisplay *m_pDisplay;         /* +0x140c the entry window */
    bool m_bWordReady;              /* +0x1410 the scroll bar has handled the last
                                       procNextWord() / procPrevWord() */
    bool m_bLineReady;              /* +0x1411 the same for procNextLine() / procPrevLine() */
    bool m_bNoScroll;               /* +0x1412 procValueChanged() does nothing */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
