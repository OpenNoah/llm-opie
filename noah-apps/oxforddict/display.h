/*
 * display.h: OXDisplay, the entry window of oxforddict: the headword on
 * top (rich text, its height from the number of lines) and the entry
 * below; title buttons for the next and previous entry, zoom and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 268); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <qfont.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "oxglobal.h"

class QPopupMenu;
class QTimer;
class TranslateCanceler;

class OXDisplay : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    OXDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~OXDisplay();

    QString markEllipsis(QString str, QFont font, int width);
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
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void SetTTSStateFlag();
    void procTTS();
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
    void autogonext();
    void stopgonext();

private:
    NMQTextView *m_pHead;           /* +0xcc the headword */
    NMQTextView *m_pDetail;         /* +0xd0 the entry */
    QPopupMenu *m_pMenu;            /* +0xd4 */
    AutoScreen *m_pAutoScreen;      /* +0xd8 */
    unsigned short m_fontSize;      /* +0xdc 12, 16 or 24 */
    bool m_bZoomed;                 /* +0xde display() after a zoom: no timer start */
    TranslateCanceler *m_pCanceler; /* +0xe0 */
    QString m_selText;              /* +0xe4 */
    QRect m_selRect;                /* +0xe8 */
    QPoint m_selPos;                /* +0xf8 */
    QTimer *m_pTimer;               /* +0x100 started by display(); its slot does nothing */
    QTimer *m_pNextTimer;           /* +0x104 never created (vendor; autogonext and
                                       stopgonext, connected to nothing, use it) */
    bool m_bAutoNext;               /* +0x108 never read (vendor) */
};

#endif
