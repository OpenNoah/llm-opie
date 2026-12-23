/*
 * lmecdetailusage.h: LmecDetailUsage, the usage window of an entry.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 224); names are ours.
 */
#ifndef LMECDETAILUSAGE_H
#define LMECDETAILUSAGE_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "lmecfont.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct LmecDetailUsageSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class LmecDetailUsage : public NMQWidget
{
    Q_OBJECT
public:
    LmecDetailUsage(unsigned int offset, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
       bool hasTaskBar = FALSE);
    ~LmecDetailUsage();

    void initTextView();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void tts(const char *text);
    void magButtonClicked();
    void procTtsPressed();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

protected slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procSelTextSouci();
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouju();

public:
    short m_fontSize;               /* +0xc6 */
    short m_baseFontSize;           /* +0xc8 the font size at construction (closeEvent) */
    NMQTextView *m_pView;           /* +0xcc */
    TranslateCanceler *m_pCanceler; /* +0xd0 */
    LmecDetailUsageSel *m_pSel;     /* +0xd4 */
    char *m_pBuf;                   /* +0xd8 the text (2048 bytes) */
    unsigned int m_offset;          /* +0xdc of the text in its part */
};

#endif
