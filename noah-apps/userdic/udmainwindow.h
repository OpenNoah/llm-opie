/*
 * udmainwindow.h: UDMainWindow, the word list window of userdic: the input
 * line on top, 8 words on the left with a scroll bar over all of them, the
 * current entry on the right; title bar buttons to delete, change and add a
 * word. A relative of ancientchi's GCWordList.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 232); names are ours.
 */
#ifndef UDMAINWINDOW_H
#define UDMAINWINDOW_H

#include <nmqwidget.h>

class QListBox;
class QScrollBar;
class QListBoxItem;
class NMQTextView;
class NMInputWidget;
class UDAdd;
class UDDisplay;

class UDMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    UDMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~UDMainWindow();

    void createAddWnd();
    void setDefInputMethods(unsigned short methods, unsigned short current);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString del, QString edit, QString add) const;
    void displayWordList(unsigned int index);
    void displayWordContent(unsigned int index);
    void getDataAndDsp(const QString &text);
    void proAdd();
    void proEdit();
    void proDel();
    QString proChangePhonetic(const char *phonetics);

    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void procTextChanged(const QString &text);
    void procSelectionChanged(QListBoxItem *item);
    void procValueChanged(int value);
    void procPressed(QListBoxItem *item);
    void Refersh();                     /* the vendor's spelling */

protected:
    bool event(QEvent *e);
    void showEvent(QShowEvent *e);
    void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    UDDisplay *m_pDisplay;              /* +0xc8 */
    UDAdd *m_pAdd;                      /* +0xcc */
    NMInputWidget *m_pInput;            /* +0xd0 */
    QListBox *m_pList;                  /* +0xd4 */
    NMQTextView *m_pView;               /* +0xd8 */
    QScrollBar *m_pScrollBar;           /* +0xdc */
    short m_top;                        /* +0xe0 the word in the first row */
    short m_row;                        /* +0xe2 the selected row, 0..7, or -1 */
    unsigned char m_bSelected;          /* +0xe4 */
    unsigned char m_bUserScroll;        /* +0xe5 FALSE while the program moves the scroll bar */
};

#endif
