/*
 * wordlist.h: NTWordList, the word list window of newtech: the input
 * line on top, 8 headwords on the left with a scroll bar over all entries
 * of the direction (English->Chinese or Chinese->English, from the start
 * window), the current entry on the right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 244); names are ours.
 */
#ifndef WORDLIST_H
#define WORDLIST_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "ntglobal.h"

class QScrollBar;
class QTextView;
class QListBoxItem;
class SetupDialog;
class NTDisplay;
class NTCEDisplay;
class NTListBox;

class NTWordList : public NMQWidget
{
    Q_OBJECT
public:
    NTWordList(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NTWordList();

    void setText(const QString &text);
    int IsSubString(QString input, QString headword);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                       QString newword) const;
    void displayWordContent(unsigned int index);
    void displayWordList(unsigned int index);
    void prevPage();
    void nextPage();
    void nextWord();
    void prevWord();
    void getDataAndDsp(const QString &text);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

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
    void launchHistory();
    void launchNewWord();

private:
    NTDisplay *m_pDisplay;          /* +0xc8 the English->Chinese entry window */
    NTCEDisplay *m_pCEDisplay;      /* +0xcc the Chinese->English entry window */
    SetupDialog *m_pSetup;          /* +0xd0 */
    NTListBox *m_pList;             /* +0xd4 */
    QTextView *m_pView;             /* +0xd8 */
    QScrollBar *m_pScrollBar;       /* +0xdc */
    unsigned int m_index;           /* +0xe0 the entry in the first row */
    short m_row;                    /* +0xe4 the selected row, 0..7 */
    unsigned int m_count;           /* +0xe8 the number of entries of the direction */
    unsigned char m_bUnused1;               /* +0xec set to TRUE, never read (vendor) */
    unsigned char m_bUnused2;               /* +0xed set to FALSE, never read (vendor) */
    unsigned char m_bNotFound;             /* +0xee the input was not found */
    NMInputWidget *m_pInput;        /* +0xf0 */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
