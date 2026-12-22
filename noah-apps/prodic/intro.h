/*
 * intro.h: NETIntro, the about window (词典介绍) of prodic
 * (专业词典).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x108); names are ours.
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

class NETIntro : public NMQDialog
{
    Q_OBJECT
public:
    NETIntro(const QString &text, QWidget *parent = 0, const char *name = 0);
    ~NETIntro();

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

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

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
    NMQTextView *m_pView;           /* +0xd4 */
    QString m_text;                 /* +0xd8 */
    bool m_bZoomIn;                 /* +0xdc the zoom button's picture */
    int m_unusedE0;                 /* +0xe0 never used (vendor) */
    QPopupMenu *m_pMenu;            /* +0xe4 the menu of a selection */
    QRect m_selRect;                /* +0xe8 */
    QPoint m_selPos;                /* +0xf8 */
    QString m_selText;              /* +0x100 */
    TranslateCanceler *m_pCanceler; /* +0x104 */
};

#endif
