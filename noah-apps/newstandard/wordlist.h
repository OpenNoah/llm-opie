/*
 * wordlist.h: NKBWordList, the word list window of newstandard (新课标): the
 * input line on top, 8 headwords on the left with a scroll bar over all
 * entries, the current entry's text on the right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x1114); names are ours.
 */
#ifndef WORDLIST_H
#define WORDLIST_H

#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "nkbglobal.h"
#include "nkbengine.h"

class QScrollBar;
class QListBoxItem;

class NKBWordList : public NMQWidget
{
    Q_OBJECT
public:
    NKBWordList(const QString &text, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NKBWordList();

    void setDefInputMethods(unsigned short methods, unsigned short current);
    void createTopBar();
    void createListWidget();
    bool adjustWildcard(QString &text);
    void showSouXue();
    void AddToReview();
    void showDisplay();
    void displayWordContent(unsigned int index);
    void displayWordList(unsigned int index);
    void FuzzyDisplayWordList(unsigned int index);
    /* Never called; the vendor binary does not export its name (ours). */
    void FuzzyGetDataAndDsp(const QString &text);
    void getDataAndDsp(const QString &text);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                       QString newword) const;

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

signals:
    void signal_close();

protected slots:
    void procTextChanged(const QString &text);
    void procSelectionChanged(QListBoxItem *item);
    void procScrollValueChanged(int value);
    void procClicked(QListBoxItem *item);
    void procSetting();
    void procReview();
    void procNewWord();
    void doReview();
    void slot_displayclose();

private:
    NMInputWidget *m_pInput;        /* +0xc8 */
    NMListBox *m_pList;             /* +0xcc */
    NMQTextView *m_pView;           /* +0xd0 the current entry's text */
    QScrollBar *m_pScrollBar;       /* +0xd4 */
    int m_unusedD8;                 /* +0xd8 never used (vendor) */
    unsigned int m_dwCurrItem;      /* +0xdc the first row's entry */
    unsigned int m_dwWordCount;     /* +0xe0 */
    short m_iHighlightItem;         /* +0xe4 the current row, -1: none */
#ifdef NOAH_HOST_RESIZE
    NkbWord m_words[64];            /* NOAH_ROWS_MAX */
#else
    NkbWord m_words[8];             /* +0xe6 the rows */
#endif
    NkbEntry m_entry;               /* +0x8ee the entry on the right */
    unsigned char m_unusedFF3;      /* +0xff3 cleared, never read (vendor) */
    unsigned char m_unusedFF4;
    unsigned char m_unusedFF5;
    unsigned char m_bFound;         /* +0xff6 the first headword starts with the input */
    bool m_bFuzzyEnd;               /* +0xff7 no more matches */
    char *m_pUnused;                /* +0xff8 one byte, 0x1f (vendor) */
    unsigned char m_unusedFFC;
    FuzzySearchContext m_fuzzy;     /* +0xffd */
    unsigned char m_bNotFound;      /* +0x1112 an entry was opened by a tap though the input
                                       was not found */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
