/*
 * nm_wnd_version.h: NM_WND_Version, abbrevdic's introduction window (关于).
 *
 * Reconstructed from the vendor binary (228 bytes); names of members and of
 * the private struct are ours.
 */
#ifndef NM_WND_VERSION_H
#define NM_WND_VERSION_H

#include <nmgui.h>
#include "abstractwnd.h"

struct VersionSel;

class NM_WND_Version : public AbstractWnd
{
    Q_OBJECT
public:
    NM_WND_Version(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~NM_WND_Version();
    virtual T_WndFlag Flag() const;
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

protected:
    virtual int InitConstructData();
    virtual int FreeConstructData();
    virtual int InitActivateData();
    virtual int FreeActivateData();
    bool event(QEvent *e);

private:
    void tts(const char *text);
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void zoom();
    void tts();
    void stopTTS();
    void procFontSizeChanged();
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();
    void procTranslate();

private:
    NMQTextView *m_pView;               /* +0xd4 */
    int m_fontSize;                     /* +0xd8 */
    VersionSel *m_pSel;                 /* +0xdc */
    T_WndFlag m_flag;                   /* +0xe0 */
};

#endif
