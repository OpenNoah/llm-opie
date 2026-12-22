/*
 * wordlist.h: GCWordList, the word list window of ancientchi: the input
 * line on top, 8 headwords on the left with a scroll bar over all entries
 * (0 .. GC_LAST_INDEX), the current entry on the right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 240); names are ours.
 */
#ifndef WORDLIST_H
#define WORDLIST_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "gcglobal.h"

class QScrollBar;
class QTextView;
class QListBoxItem;
class SetupDialog;
class GCDisplay;

class GCWordList : public NMQWidget
{
    Q_OBJECT
public:
    GCWordList(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GCWordList();

    void setText(const QString &text);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                       QString newword) const;
    void delSomechar(char *s);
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
    void procSelectionChanged();
    void procSliderReleased();
    void procNextLine();
    void procPrevLine();
    void procNextPage();
    void procPrevPage();
    void procSelected(int row);
    void procPressed(QListBoxItem *item);
    void launchHistory();
    void launchNewWord();

private:
    GCDisplay *m_pDisplay;          /* +0xc8 */
    SetupDialog *m_pSetup;          /* +0xcc never deleted (vendor) */
    QObject *m_pUnused;             /* +0xd0 deleted by the destructor, never set (vendor) */
    NMListBox *m_pList;             /* +0xd4 */
    QTextView *m_pView;             /* +0xd8 */
    QScrollBar *m_pScrollBar;       /* +0xdc */
    unsigned int m_index;           /* +0xe0 the entry in the first row */
    short m_row;                    /* +0xe4 the selected row, 0..7 */
    bool m_bUnused1;                /* +0xe6 set to TRUE, never read (vendor) */
    bool m_bUnused2;                /* +0xe7 set to FALSE, never read (vendor) */
    bool m_bNotFound;               /* +0xe8 the input was not found */
    NMInputWidget *m_pInput;        /* +0xec */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
