/*
 * hydcdsxdetailwnd.h: HYDCDSXDetailWnd, the attribute window of an entry
 * (examples and compounds, opened from the entry window's attribute
 * images).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 240); names are ours.
 */
#ifndef HYDCDSXDETAILWND_H
#define HYDCDSXDETAILWND_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"

class QPopupMenu;
class LmceParser;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct HYDCDSXDetailSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class HYDCDSXDetailWnd : public NMQWidget
{
    Q_OBJECT
public:
    HYDCDSXDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~HYDCDSXDetailWnd();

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
    int m_example;                  /* +0xc8 the example shown for g_AttrIndex -1 (1-based) */
    short m_fontSize;               /* +0xcc */
    unsigned int m_count;           /* +0xd0 examples (g_AttrIndex 0/-1); 25 for compounds */
    NMQTextView *m_pView;           /* +0xd4 */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    HYDCDSXDetailSel *m_pSel;       /* +0xdc */
    QString m_text;                 /* +0xe0 */
    LmceParser *m_pParser;          /* +0xe4 */
    int m_i0e8;                     /* +0xe8 */
    int m_i0ec;                     /* +0xec */
};

#endif
