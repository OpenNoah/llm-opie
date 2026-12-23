/*
 * nm_wnd_ee_detail.h: NM_WND_EE_Detail, eedic's entry window: the headword,
 * the entry, the footer with the extension button (the 诺亚词霸 study list
 * of the headword) and eight title-bar buttons (next, previous, zoom, save
 * to the word book, read-after, repeat, TTS, pronunciation).
 *
 * Reconstructed from the vendor binary (2664 bytes); names of members and of
 * the private struct are ours.
 */
#ifndef NM_WND_EE_DETAIL_H
#define NM_WND_EE_DETAIL_H

#include <nmgui.h>
#include "abstractwnd.h"
#include "nmcommondefs.h"
#include "eeengine.h"

class NMIcon3Button;
class StudyWordList;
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
    void procButtonClicked(E_ButtonFlag flag, E_ButtonClickState state);
    bool isExtendExist();
    void extendStardy();                /* sic */
    void GetSearchWord(char *out, char *in);
    void initButtonPic();

private:
    EEEntry m_entry;                    /* +0xd8 */
    DetailPrivate *d;                   /* +0xa58 */
    StudyWordList *m_pWordList;         /* +0xa5c */
    bool m_bExtend;                     /* +0xa60 the headword is in the extension dictionary */
    NMIcon3Button *m_pBtnExtend;        /* +0xa64 */
};

#endif
