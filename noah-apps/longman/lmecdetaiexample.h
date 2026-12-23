/*
 * lmecdetaiexample.h: LmecDetaiExample, the example window of an entry (the
 * spelling is the vendor's).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 248); names are ours.
 */
#ifndef LMECDETAIEXAMPLE_H
#define LMECDETAIEXAMPLE_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "lmecfont.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct LmecDetaiExampleSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class LmecDetaiExample : public NMQWidget
{
    Q_OBJECT
public:
    LmecDetaiExample(unsigned int offset, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
       bool hasTaskBar = FALSE);
    ~LmecDetaiExample();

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
    int m_i0c8;                     /* +0xc8 never used */
    unsigned int m_count;           /* +0xcc the number of examples */
    unsigned int m_example;         /* +0xd0 the one to show when not m_bAll */
    bool m_bAll;                    /* +0xd4 */
    short m_fontSize;               /* +0xd6 */
    NMQTextView *m_pView;           /* +0xd8 */
    TranslateCanceler *m_pCanceler; /* +0xdc */
    LmecDetaiExampleSel *m_pSel;    /* +0xe0 */
    char *m_pBuf;                   /* +0xe4 one example (m_count * 832 bytes) */
    int m_i0e8;                     /* +0xe8 never used */
    unsigned int m_offset;          /* +0xec of the examples in their part */
    QString m_text;                 /* +0xf0 */
    short m_baseFontSize;           /* +0xf4 the font size at construction (closeEvent) */
};

#endif
