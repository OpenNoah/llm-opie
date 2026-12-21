/*
 * necdictinfo.h: NECDictInfo, the "About" window of 新英汉 (newecdic):
 * the dictionary's introduction text, with selection and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 216); names are ours.
 */
#ifndef NECDICTINFO_H
#define NECDICTINFO_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "necfont.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct NECDictInfoSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class NECDictInfo : public NMQWidget
{
    Q_OBJECT
public:
    NECDictInfo(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NECDictInfo();

    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void tts(const char *text);
    void procTtsPressed();
    void magButtonClicked();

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

private:
    TranslateCanceler *m_pCanceler; /* +0xc8 */
    NECDictInfoSel *m_pSel;       /* +0xcc */
    NMQTextView *m_pView;           /* +0xd0 */
    short m_fontSize;               /* +0xd4 */
};

#endif
