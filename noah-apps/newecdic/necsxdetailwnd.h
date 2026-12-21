/*
 * necsxdetailwnd.h: NECSXDetailWnd, the attribute text window (examples
 * and the other text attributes of an entry).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 236); names are ours.
 */
#ifndef NECSXDETAILWND_H
#define NECSXDETAILWND_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "necfont.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct NECSXDetailSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class NECSXDetailWnd : public NMQWidget
{
    Q_OBJECT
public:
    NECSXDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NECSXDetailWnd();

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
    void paintEvent(QPaintEvent *e);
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
    int m_example;                  /* +0xc8 the example to show (iFlag -1) */
    short m_fontSize;               /* +0xcc */
    unsigned int m_count;           /* +0xd0 examples / s_buf size in 800-byte units */
    NMQTextView *m_pView;           /* +0xd4 */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    NECSXDetailSel *m_pSel;         /* +0xdc */
    int m_i0e0;                     /* +0xe0 never used */
    int m_i0e4;                     /* +0xe4 never used */
    short m_baseFontSize;           /* +0xe8 the font size at construction (closeEvent) */
};

#endif
