/*
 * lmecdetailwnd.h: LmecDetailWnd, the entry window of 朗文双解 (longman):
 * the headword view ("Head") on top, the entry text ("Detail") below, the
 * footer buttons (attributes, study list), the title-bar buttons
 * (pronunciation, read-after, previous, zoom, wordbook, next) and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 456); names are ours.
 */
#ifndef LMECDETAILWND_H
#define LMECDETAILWND_H

#include <qfont.h>
#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "lmecfont.h"

class QTimer;
class QPopupMenu;
class QGridLayout;
class ParserBase;
class ReadAfter;
class StudyWordList;
class TranslateCanceler;
class LmecPropertyWnd;
struct LmecEntry;

/* The text selection state (new'd in the constructor, 32 bytes). */
struct LmecDetailSel
{
    QTimer *timer;                  /* +0 the pronunciation delay (procSoundPressed) */
    QPopupMenu *menu;               /* +4 */
    QRect rect;                     /* +8 */
    QPoint pos;                     /* +24 */
};

class LmecDetailWnd : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    LmecDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmecDetailWnd();

    void initTextView();
    void initButtonPic();
    QString markEllipsis(QString text, QFont font);
    QString MarkItalic(QString &text) const;
    void testAutoScreen();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void CaptureTts(const char *text);
    void tts(QString text, bool b);
    void GetSearchWord(char *out, char *in);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);

signals:
    void clicked();

protected slots:
    void closeEvent(QCloseEvent *e);
    void ImageClicked(unsigned int id);
    void lastButtonClicked();
    void nextButtonClicked();
    void magButtonClicked();
    void procButtonClicked(E_ButtonFlag flag, E_ButtonClickState state);
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSoundPressed();
    void procTtsPressed();
    void procRepeatPressed();
    void procFollowPressed();
    void procTranslate();
    void procUninitSound();
    void procSelTextSouci();
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouju();
    void preProImageClicked();
    bool isExtendExist();
    void extendStardy();
    void stopTTS();
    void autoScreen();
    void stopSound();

public:
    unsigned int m_index;           /* +0xcc current entry index */
    unsigned int m_savedIndex;      /* +0xd0 */
    short m_fontSize;               /* +0xd4 12, 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    LmecDetailSel *m_pSel;          /* +0xdc */
    QGridLayout *m_pLayout;         /* +0xe0 */
    NMQTextView *m_pDetail;         /* +0xe4 */
    NMQTextView *m_pHead;           /* +0xe8 */
    LmecEntry *m_pEntry;            /* +0xec */
    NMWndFooter *m_pFooter;         /* +0xf0 */
    ReadAfter *m_pReadAfter;        /* +0xf4 */
    NMIcon3Button *m_pBtnExample;   /* +0xf8 */
    NMIcon3Button *m_pBtnUsage;     /* +0xfc */
    NMIcon3Button *m_pBtnDerive;    /* +0x100 */
    NMIcon3Button *m_pBtnPhrase;    /* +0x104 */
    NMIcon3Button *m_pBtnCompare;   /* +0x108 */
    NMIcon3Button *m_pBtnSynonym;   /* +0x10c has the antonym picture */
    NMIcon3Button *m_pBtnSee;       /* +0x110 */
    NMIcon3Button *m_pBtnExtend;    /* +0x114 */
    ParserBase *m_pParser;          /* +0x118 */
    AutoScreen *m_pAutoScreen;      /* +0x11c */
    /* +0x120 the pictures in the text (preProImageClicked), two bytes each:
       the part (0 an example, 5 compare, 6 synonyms, 7 see also) and the
       number among the pictures of that part */
    unsigned char m_images[128];
    unsigned char m_bImages;        /* +0x1a0 m_images is set for this entry */
    unsigned char m_bSound;         /* +0x1a1 the entry has a recorded pronunciation */
    bool m_bTts;                    /* +0x1a2 TTS_Init succeeded */
    bool m_bSpeakword;              /* +0x1a3 Speakword_Init succeeded */
    int m_i1a4;                     /* +0x1a4 set to 0, never read */
    LmecPropertyWnd *m_pProperty;   /* +0x1a8 the word list opened last */
    StudyWordList *m_pWordList;     /* +0x1ac */
    bool m_bExtend;                 /* +0x1b0 isExtendExist() */
    QTimer *m_pTimer;               /* +0x1b4 autoScreen(), only started by stopSound() */
    bool m_b1b8;                    /* +0x1b8 set to TRUE, never read */
    bool m_bStop;                   /* +0x1b9 ends autoScreen()'s stepping */
    int m_headHeight;               /* +0x1bc the head view's height (markEllipsis) */
    int m_fontIndex;                /* +0x1c0 0, 1, 2 for m_fontSize 12, 16, 24 */
    bool m_bReadSetup;              /* +0x1c4 initTextView takes the font size from the setup */
};

extern unsigned int totalNum;
extern bool isListWnd;
extern int iFlag;
extern bool isEntryByDesktop;
extern bool isEntryByList;
extern bool g_isListWndFlag;
extern QString Lmec_opiepath;

#endif
