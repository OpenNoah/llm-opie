/*
 * gradedetailwnd.h: GRADEDetailWnd, the entry window of gradedic: the entry
 * text, the footer, pronunciation (recorded or TTS), read-after and the
 * text selection menu.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 264); names are ours.
 */
#ifndef GRADEDETAILWND_H
#define GRADEDETAILWND_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "gradefont.h"
#include "gradeglobal.h"

class QTimer;
class QPopupMenu;
class ReadAfter;
class TranslateCanceler;
class StudyWordList;

/* The text selection state (new'd in the constructor, 28 bytes). */
struct GRADEDetailSel
{
    QPopupMenu *menu;               /* +0 */
    QRect rect;                     /* +4 */
    QPoint pos;                     /* +20 */
};

class GRADEDetailWnd : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    GRADEDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GRADEDetailWnd();

    void initTextView();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void tts(const char *text);
    void procTtsPressed();
    void stopTTS();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void lastButtonClicked();
    void nextButtonClicked();
    void magButtonClicked();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procSelTextSouci();
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouju();
    void procSoundPressed();
    void procRepeatPressed();
    void procFollowPressed();
    void procUninitSound();
    void procButtonClicked(E_ButtonFlag flag, E_ButtonClickState state);
    bool isExtendExist();
    void extendStardy();
    void GetSearchWord(char *out, char *in);
    void initButtonPic();

public:
    int m_index;                    /* +0xcc current entry index */
    short m_fontSize;               /* +0xd0 12, 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xd4 */
    GRADEDetailSel *m_pSel;         /* +0xd8 */
    AutoScreen *m_pAutoScreen;      /* +0xdc */
    char *m_pBuf;                   /* +0xe0 the entry (766 bytes) */
    NMQTextView *m_pView;           /* +0xe4 */
    unsigned short m_count;         /* +0xe8 entries of the level */
    unsigned char m_bSound;         /* +0xea the entry has a recorded pronunciation */
    bool m_bTts;                    /* +0xeb TTS_Init succeeded */
    ReadAfter *m_pReadAfter;        /* +0xec */
    bool m_bSpeakword;              /* +0xf0 Speakword_Init succeeded */
    QTimer *m_pTimer;               /* +0xf4 */
    NMWndFooter *m_pFooter;         /* +0xf8 */
    StudyWordList *m_pWordList;     /* +0xfc the extension study list */
    bool m_bExtend;                 /* +0x100 the headword is in the extension dictionary */
    NMIcon3Button *m_pBtnExtend;    /* +0x104 */
};

#endif
