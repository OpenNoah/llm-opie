/*
 * display.h: NTDisplay, the English->Chinese entry window of newtech: the
 * headword on top ("Head"), the entry text below, an empty footer, and
 * title buttons for the next and previous entry, zoom, the word book,
 * read-after, repeated pronunciation, TTS and the pronunciation.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 288); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <qfont.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "ntglobal.h"
#include "readafter.h"

class QPopupMenu;
class QTimer;
class TranslateCanceler;

class NTDisplay : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    NTDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NTDisplay();

    void resizeView();
    QString markEllipsis(QString str, QFont font);
    void soundTTS(QString text, unsigned char mode);
    void display();
    void initData();

    virtual void playTTS(QString text, bool b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procSound();
    void procTTS();
    void procRepeat();
    void procFollow();
    void procSave();
    void procPrev();
    void procNext();
    void procZoom();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procCaptureWord();
    void procCaptureSentences();
    void proSelTextSouci();
    void proSelTextTTS();
    void procPopupMenu();
    void procPopupMenuHide();
    void procQTimerTimeout();
    void stopTTS();

private:
    NMQTextView *m_pHead;           /* +0xcc the headword */
    NMQTextView *m_pDetail;         /* +0xd0 the entry text */
    QPopupMenu *m_pMenu;            /* +0xd4 */
    AutoScreen *m_pAutoScreen;      /* +0xd8 */
    unsigned short m_fontSize;      /* +0xdc 12, 16 or 24 */
    ReadAfter *m_pReadAfter;        /* +0xe0 never deleted (vendor) */
    bool m_bZoomed;                 /* +0xe4 never read (vendor) */
    TranslateCanceler *m_pCanceler; /* +0xe8 */
    QString m_selText;              /* +0xec */
    QRect m_selRect;                /* +0xf0 */
    QPoint m_selPos;                /* +0x100 */
    QTimer *m_pTimer;               /* +0x108 never created (vendor) */
    NMWndFooter *m_pFooter;         /* +0x10c */
    char *m_pBuf;                   /* +0x110 the entry (malloc(0x2d0), never freed, vendor) */
    int m_headHeight;               /* +0x114 */
    int m_fontIndex;                /* +0x118 0: 12, 1: 16, 2: 24 points */
    bool m_bUnused;                      /* +0x11c set to TRUE, never read (vendor) */
};

#endif
