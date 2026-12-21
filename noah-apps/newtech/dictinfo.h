/*
 * dictinfo.h: NTDictInfo, the "About" window of newtech: the
 * dictionary's introduction text, with selection, zoom and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 252); names are ours.
 */
#ifndef DICTINFO_H
#define DICTINFO_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "ntglobal.h"

class QPopupMenu;
class TranslateCanceler;

class NTDictInfo : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    NTDictInfo(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NTDictInfo();

    void soundTTS(QString text, unsigned char mode);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procTTS();
    void procZoom();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procCaptureWord();
    void procCaptureSentences();
    void proSelTextSouci();
    void proSelTextTTS();
    void procPopupMenu();
    void stopTTS();

private:
    NMQTextView *m_pView;           /* +0xcc */
    QPopupMenu *m_pMenu;            /* +0xd0 */
    AutoScreen *m_pAutoScreen;      /* +0xd4 */
    unsigned short m_fontSize;      /* +0xd8 12, 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xdc */
    QString m_selText;              /* +0xe0 */
    QRect m_selRect;                /* +0xe4 */
    QPoint m_selPos;                /* +0xf4 */
};

#endif
