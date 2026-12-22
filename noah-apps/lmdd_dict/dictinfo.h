/*
 * dictinfo.h: CHSDictInfo, the about window of 朗文当代 (lmdd_dict): the
 * dictionary's introduction in a text view, with zoom and TTS title
 * buttons and the selection menu.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef DICTINFO_H
#define DICTINFO_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "lmddglobal.h"

class QPopupMenu;
class TranslateCanceler;

class CHSDictInfo : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    CHSDictInfo(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CHSDictInfo();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void procTTS();
    void procZoom();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();
    void procTranslate();

private:
    NMQTextView *m_pView;           /* +0xcc */
    AutoScreen *m_pAutoScreen;      /* +0xd0 */
    unsigned short m_fontSize;      /* +0xd4 12, 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    QPopupMenu *m_pMenu;            /* +0xdc */
    QString m_selText;              /* +0xe0 */
    QRect m_selRect;                /* +0xe4 */
    QPoint m_selPos;                /* +0xf4 */
};

#endif
