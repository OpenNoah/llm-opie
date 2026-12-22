/*
 * displaytext.h: IdiomDisplayText, idiomdic's (成语大辞典) attribute window:
 * the entry's 提示, 同反义辨析, 出处 or 典故 text from the 诺亚词霸（汉）
 * extension dictionary in a text view, with zoom and TTS title buttons and
 * the selection menu (Chinese item names, unlike the other windows').
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 248); names are ours.
 */
#ifndef DISPLAYTEXT_H
#define DISPLAYTEXT_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"

class QPopupMenu;

class IdiomDisplayText : public NMQWidget
{
    Q_OBJECT
public:
    IdiomDisplayText(QString text, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~IdiomDisplayText();

    void procZoom();
    void procSound(QString text, unsigned char mode);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();

private:
    NMQTextView *m_pView;           /* +0xc8 */
    QPopupMenu *m_pMenu;            /* +0xcc */
    unsigned short m_fontSize;      /* +0xd0 12, 16 or 24 */
    QString m_selText;              /* +0xd4 */
    QString m_text;                 /* +0xd8 the text shown */
    QString m_opieDir;              /* +0xdc $OPIEDIR */
    QRect m_selRect;                /* +0xe0 */
    QPoint m_selPos;                /* +0xf0 */
};

#endif
