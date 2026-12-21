/*
 * cbdetailwnd.h: CBDetailWnd, the entry window of standingdic: the entry
 * text, TTS and the text selection menu.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 240); names are ours.
 */
#ifndef CBDETAILWND_H
#define CBDETAILWND_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "cbfont.h"
#include "cbglobal.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct CBDetailSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class CBDetailWnd : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    CBDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBDetailWnd();

    void initTextView();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void tts(const char *text);
    void procTtsPressed();
    void stopTTS();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void lastButtonClicked();
    void nextButtonClicked();
    void magButtonClicked();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procSelTextSouci();
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouju();

public:
    unsigned int m_index;           /* +0xcc current entry, 1-based */
private:
    short m_fontSize;               /* +0xd0 12, 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xd4 */
    CBDetailSel *m_pSel;            /* +0xd8 */
    AutoScreen *m_pAutoScreen;      /* +0xdc */
    char *m_pBuf;                   /* +0xe0 the entry (malloc(0x480)) */
    NMQTextView *m_pView;           /* +0xe4 */
    unsigned short m_count;         /* +0xe8 STD_GetEntryCount() */
    NMWndFooter *m_pFooter;         /* +0xec */
};

#endif
