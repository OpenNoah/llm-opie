/*
 * uddisplay.h: UDDisplay, the entry window of userdic: the word on top, its
 * phonetics and explanation below; title bar buttons for the previous and
 * next word and the font size. A relative of prodic's NETDisplay.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 232); names are ours.
 */
#ifndef UDDISPLAY_H
#define UDDISPLAY_H

#include <qfont.h>
#include <nmqwidget.h>

class CDictSetup;
class NMQTextView;
class NMWndFooter;

class UDDisplay : public NMQWidget
{
    Q_OBJECT
public:
    UDDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~UDDisplay();

    void display();
    QString markEllipsis(const QString text, const QFont font);
    QString proChangePhonetic(const char *phonetics);
    void unused();

    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void procSound();                   /* these three and procFollow, procRepeat are empty */
    void procPrev();
    void procNext();
    void procPageUp();
    void procPageDown();
    void procZoom();
    void procFollow();
    void procRepeat();

protected:
    bool event(QEvent *e);
    void showEvent(QShowEvent *e);
    void paintEvent(QPaintEvent *e);

private:
    NMQTextView *m_pText;               /* +0xc8 */
    NMQTextView *m_pHead;               /* +0xcc */
    NMWndFooter *m_pFooter;             /* +0xd0 */
    CDictSetup *m_pSetup;               /* +0xd4 */
    unsigned short m_fontSize;          /* +0xd8 12, 16 or 24 */
    int m_headHeight;                   /* +0xdc */
    int m_fontIndex;                    /* +0xe0 0..2 */
    bool m_bUnused;                     /* +0xe4 set to TRUE, never read */
};

#endif
