/*
 * copyright.h: CopyrightIntroduction, the "Copyright" window of idiomdic
 * (成语大辞典): the dictionary's copyright text in a text view, with zoom
 * and TTS title buttons and the selection menu. modernchi's about window
 * with an $OPIEDIR member.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 248); names are ours.
 */
#ifndef COPYRIGHT_H
#define COPYRIGHT_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"

class QPopupMenu;
class XHSYParser;

class CopyrightIntroduction : public NMQWidget
{
    Q_OBJECT
public:
    CopyrightIntroduction(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CopyrightIntroduction();

    void displayWidget();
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
    XHSYParser *m_pParser;          /* +0xcc modernchi's parser, for StripHeadword (vendor) */
    QPopupMenu *m_pMenu;            /* +0xd0 */
    unsigned short m_fontSize;      /* +0xd4 12, 16 or 24 */
    QString m_selText;              /* +0xd8 */
    QString m_opieDir;              /* +0xdc $OPIEDIR */
    QRect m_selRect;                /* +0xe0 */
    QPoint m_selPos;                /* +0xf0 */
};

#endif
