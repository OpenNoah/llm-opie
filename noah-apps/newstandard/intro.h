/*
 * intro.h: NKBIntro, the about window (词典介绍) of newstandard
 * (新课标).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x10c); names are ours.
 */
#ifndef INTRO_H
#define INTRO_H

#include <qrect.h>
#include <qpoint.h>
#include <qevent.h>
#include <nmqdialog.h>
#include "nmgui.h"
#include "nmcommonwidget.h"

class QPopupMenu;
class TranslateCanceler;

class NKBIntro : public NMQDialog, public TTSPlayer
{
    Q_OBJECT
public:
    NKBIntro(const QString &text, QWidget *parent = 0, const char *name = 0);
    ~NKBIntro();

    void repaintTitleBar();
    void setFontSizeToDictSetup();
    void getFontSizeFromDictSetup();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void disposeString(QString &s);
    void initTrans();
    void tts(const char *text);
    void procTTS();
    void procZoom();
    QString loadBtnPic(WindowDecorationInterface::Button b, QString zoom, QString tts) const;
    void displayContent();
    void soundTTS(QString text, bool b);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouci();
    void procSelTextSouju();
    void procTranslate();

private:
    NMQTextView *m_pView;           /* +0xd8 */
    QString m_text;                 /* +0xdc */
    bool m_bZoomIn;                 /* +0xe0 the zoom button's picture */
    int m_unusedE4;                 /* +0xe4 never used (vendor) */
    QPopupMenu *m_pMenu;            /* +0xe8 the menu of a selection */
    QRect m_selRect;                /* +0xec */
    QPoint m_selPos;                /* +0xfc */
    QString m_selText;              /* +0x104 */
    TranslateCanceler *m_pCanceler; /* +0x108 */
};

#endif
