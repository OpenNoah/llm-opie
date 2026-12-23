/*
 * cddetailwnd.h: CDDetailWnd, a text of classdic with the selection menu
 * (capture, TTS, translate, search).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 224); names are ours.
 */
#ifndef CDDETAILWND_H
#define CDDETAILWND_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "cdglobal.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct CDDetailSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class CDDetailWnd : public NMQWidget
{
    Q_OBJECT
public:
    CDDetailWnd(unsigned int index, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                bool hasTaskBar = FALSE);
    ~CDDetailWnd();

    void initList();
    QString &doHeadwordReplace(QString &s) const;
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void tts(const char *text);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouju();
    void procSelTextSouci();
    void procTranslate();

private:
    int m_unused[2];                /* +0xc8 never touched */
    NMQTextView *m_pView;           /* +0xd0 */
    CDDetailSel *m_pSel;            /* +0xd4 */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    unsigned int m_index;           /* +0xdc the text */
};

#endif
