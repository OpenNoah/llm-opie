/*
 * wordfollowwindow.h: XHSYWordFollowWindow, the word list window of
 * modernchi (现代汉语): the input line on top, 8 headwords on the left with
 * a scroll bar over all entries, the current entry's text on the right.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 244); names are ours.
 */
#ifndef WORDFOLLOWWINDOW_H
#define WORDFOLLOWWINDOW_H

#include <qobject.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nmgui.h"
#include "xhsyglobal.h"

class QScrollBar;
class QLabel;
class QListBoxItem;
class SetupDialog;
class XHSYDisplay;
class XHSYParser;

class XHSYWordFollowWindow : public NMQWidget
{
    Q_OBJECT
public:
    XHSYWordFollowWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~XHSYWordFollowWindow();

    void setDefInputMethods(unsigned short methods, unsigned short current);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString setting, QString review,
                       QString newword) const;
    void procReturnPress();
    void displayWordContent(int index);
    void displayWordList(int index);
    void procPrevLine();
    void procNextLine();
    void displayPrevPage();
    void displayNextPage();
    void prevWord();
    void nextWord();
    void getDataAndDsp(const QString &text);
    void proSetup();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void showEvent(QShowEvent *e);

public slots:
    void exitProgram();
    void captureFocus();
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
    XHSYDisplay *m_pDisplay;        /* +0xc8 the entry window, made once */
    NMInputWidget *m_pInput;        /* +0xcc */
    XHSYParser *m_pParser;          /* +0xd0 */
    NMListBox *m_pList;             /* +0xd4 */
    QLabel *m_pView;                /* +0xd8 the current entry's text */
    QScrollBar *m_pScrollBar;       /* +0xdc */
    SetupDialog *m_pSetup;          /* +0xe0 made once */
    unsigned int m_count;           /* +0xe4 the number of entries */
    unsigned int m_index;           /* +0xe8 the current entry */
    short m_row;                    /* +0xec its row, 0..7 */
    unsigned char m_bInInput;       /* +0xee the input line has the keys */
    unsigned char m_bFound;         /* +0xef the first headword starts with the input */
    unsigned char m_bKeyNav;        /* +0xf0 moved by keys (the list's selectionChanged
                                       then keeps the row) */
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent(QResizeEvent *);
#endif
};

#endif
