/*
 * cbdictinfo.h: CBDictInfo, the "About" window of standingdic: the
 * dictionary's introduction text, with selection and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 216); names are ours.
 */
#ifndef CBDICTINFO_H
#define CBDICTINFO_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "cbfont.h"
#include "cbglobal.h"

class QPopupMenu;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct CBDictInfoSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class CBDictInfo : public NMQWidget
{
    Q_OBJECT
public:
    CBDictInfo(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBDictInfo();

    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void tts(const char *text);
    void procTtsPressed();
    void stopTTS();
    void magButtonClicked();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);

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
    NMQTextView *m_pView;           /* +0xc8 */
    short m_fontSize;               /* +0xcc */
    TranslateCanceler *m_pCanceler; /* +0xd0 */
    CBDictInfoSel *m_pSel;       /* +0xd4 */
};

#endif
