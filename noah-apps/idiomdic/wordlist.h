/*
 * wordlist.h: IdiomWordList, the word list window of idiomdic (成语大辞典):
 * the input line on top, 8 headwords on the left with a scroll bar over
 * all entries, the current entry's text on the right.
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
#include "idiomglobal.h"

class QScrollBar;
class QLabel;
class QListBoxItem;
class SetupDialog;
class IdiomDisplay;
class IDIOMParser;

class IdiomWordList : public NMQWidget
{
    Q_OBJECT
public:
    IdiomWordList(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~IdiomWordList();

    void setInputMethods(unsigned short method);
    void initTextView();
    void initScrollBar();
    void initListBox();
    void initLineEdit();
    QString loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                       QString newword) const;
    void displayWordContent(unsigned int index);
    void displayWordList(unsigned int index);
    void procPrevLine();
    void procNextLine();
    void displayPrevPage();
    void displayNextPage();
    void prevWord();
    void nextWord();
    void getDataAndDsp(const QString &text);
    void show(QString text);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void exitProgram();
    void captureFocus();
    void displayWidget();
    void procReturnPress();
    void procTextChanged(const QString &text);
    void procSelected(QListBoxItem *item);
    void procSelectionChanged(QListBoxItem *item);
    void procValueChanged(int value);
    void procNextWord();
    void procPrevWord();
    void procNextPage();
    void procPrevPage();
    void procSliderReleased();
    void procSliderMoved(int value);
    void procFunKey(int key);
    void proReview();
    void proNewWord();

private:
    IDIOMParser *m_pParser;         /* +0xc8 */
    NMInputWidget *m_pInput;        /* +0xcc */
    IdiomDisplay *m_pDisplay;       /* +0xd0 the entry window, made once */
    NMListBox *m_pList;             /* +0xd4 */
    QScrollBar *m_pScrollBar;       /* +0xd8 */
    QLabel *m_pView;                /* +0xdc the current entry's text */
    SetupDialog *m_pSetup;          /* +0xe0 made once */
    char *m_pContent;               /* +0xe4 the current entry's record */
    QString m_text;                 /* +0xe8 the text handed over by show() */
    QString m_opieDir;              /* +0xec $OPIEDIR */
    unsigned int m_index;           /* +0xf0 the current entry */
    unsigned int m_count;           /* +0xf4 the number of entries */
    int m_unusedF8[2];              /* +0xf8 never used (vendor) */
    short m_row;                    /* +0x100 the current entry's row, 0..7 */
    unsigned char m_bInInput;       /* +0x102 the input line has the keys */
    unsigned char m_bFound;         /* +0x103 the first headword starts with the input */
    unsigned char m_bKeyNav;        /* +0x104 moved by keys (the list's selectionChanged
                                       then keeps the row) */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
