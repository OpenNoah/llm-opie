/*
 * displaytext.h: NKBDisplayText, the window newstandard (新课标) shows an attribute
 * of an entry (助记, 词块, 联想, 辨析) or the analysis of a test in.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x108); names are ours.
 */
#ifndef DISPLAYTEXT_H
#define DISPLAYTEXT_H

#include <qrect.h>
#include <qpoint.h>
#include <qevent.h>
#include <nmqdialog.h>
#include "nmgui.h"
#include "nmcommonwidget.h"

class QPopupMenu;
class TranslateCanceler;

class NKBDisplayText : public NMQDialog
{
    Q_OBJECT
public:
    NKBDisplayText(QString text, QWidget *parent = 0, const char *name = 0);
    ~NKBDisplayText();

    void repaintTitleBar();
    void setFontSizeToDictSetup();
    /* Never called; the vendor binary does not export its name (ours, as in
       NKBDisplay). */
    void getFontSizeFromDictSetup();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void disposeString(QString &s);
    void initTrans();
    void tts(const char *text);
    void procTTS();
    void procZoom();
    QString loadBtnPic(WindowDecorationInterface::Button b, QString zoom, QString tts) const;
    void createWidget();
    void parseAndShow();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

signals:
    void sgl_close();

private slots:
    void procTranslate();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouci();
    void procSelTextSouju();

private:
    QPopupMenu *m_pMenu;            /* +0xd4 the menu of a selection */
    QRect m_selRect;                /* +0xd8 */
    QPoint m_selPos;                /* +0xe8 */
    QString m_selText;              /* +0xf0 */
    QString m_text;                 /* +0xf4 */
    NMQTextView *m_pView;           /* +0xf8 */
    int m_unusedFC;                 /* +0xfc never used (vendor) */
    TranslateCanceler *m_pCanceler; /* +0x100 */
    bool m_bZoomIn;                 /* +0x104 the zoom button's picture */
};

#endif
