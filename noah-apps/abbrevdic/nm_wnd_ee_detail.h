/*
 * nm_wnd_ee_detail.h: NM_WND_EE_Detail, abbrevdic's entry window: the headword,
 * the entry, an empty footer and eight title-bar buttons (next, previous,
 * zoom, save to the word book, read-after, repeat, TTS, pronunciation). There
 * are no recorded pronunciations: read-after, repeat and pronunciation are
 * always disabled.
 *
 * Reconstructed from the vendor binary (2652 bytes); names of members and of
 * the private struct are ours.
 */
#ifndef NM_WND_EE_DETAIL_H
#define NM_WND_EE_DETAIL_H

#include <nmgui.h>
#include "abstractwnd.h"
#include "nmcommondefs.h"
#include "abbrevengine.h"

struct DetailPrivate;

/* The point size of the entry and the introduction, shared by both. */
extern int gs_LongmanPointSize;

class NM_WND_EE_Detail : public AbstractWnd, public TTSPlayer
{
    Q_OBJECT
public:
    NM_WND_EE_Detail(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~NM_WND_EE_Detail();
    virtual T_WndFlag Flag() const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool withHead);

protected:
    virtual int InitConstructData();
    virtual int FreeConstructData();
    virtual int InitActivateData();
    virtual int FreeActivateData();
    virtual void ProcParameter(const BaseParameter &p);
    bool event(QEvent *e);

private:
    void showWordDetail();
    void nextWord();
    void prevWord();
    void zoom();
    void addToWorkbook();               /* sic */
    void follow();
    void repeat();
    void speakword();
    void tts();
    void tts(const char *text);
    void stopTTS();
    void checkSound();
    void repaintTitleBar();
    void universalDictSearch();
    QString markEllipsis(QString text, QFont font, int width);
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);

private slots:
    void procSpeakwordInited();
    void procTTSInited();
    void procTranslate();
    void procFontSizeChanged(bool save);
    void autoSound();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();
    void StrToLower(char *s);

private:
    DetailPrivate *d;                   /* +0xd8 */
    AbbEntry m_entry;                   /* +0xdc */
    char m_word[128];                   /* +0x9dc the word to pronounce; never set (vendor) */
};

#endif
