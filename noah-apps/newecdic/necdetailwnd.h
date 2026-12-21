/*
 * necdetailwnd.h: NECDetailWnd, the entry window of 新英汉 (newecdic):
 * the headword view ("Head") on top, the entry text ("Detail") below, the
 * footer buttons (attributes, pronunciation, read-after, previous, zoom,
 * wordbook, next) and TTS reading.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 324); names are ours.
 */
#ifndef NECDETAILWND_H
#define NECDETAILWND_H

#include <qfont.h>
#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "necfont.h"

class QTimer;
class QPopupMenu;
class QGridLayout;
class ParserBase;
class ReadAfter;
class StudyWordList;
class TranslateCanceler;

/* The text selection state (new'd in the constructor, 32 bytes). */
struct NECDetailSel
{
    QTimer *timer;                  /* +0 the pronunciation delay (procSoundPressed) */
    QPopupMenu *menu;               /* +4 */
    QRect rect;                     /* +8 */
    QPoint pos;                     /* +24 */
};

/* The entry's attributes (50 bytes): per attribute a "present" flag and
   its data offset. */
struct NECAttr
{
    unsigned char hasPhrase;        /* +0 */
    unsigned int phrase;            /* +1 */
    unsigned char hasDerivative;    /* +5 */
    unsigned int derivative;        /* +6 */
    unsigned char hasWordroot;      /* +10 */
    unsigned int wordroot;          /* +11 */
    unsigned char hasCompound;      /* +15 */
    unsigned int compound;          /* +16 */
    unsigned char hasSynonym;       /* +20 */
    unsigned int synonym;           /* +21 */
    unsigned char hasAntonym;       /* +25 */
    unsigned int antonym;           /* +26 */
    unsigned char hasWordBuilding;  /* +30 */
    unsigned int wordBuilding;      /* +31 */
    unsigned char hasDiscrimination;/* +35 */
    unsigned int discrimination;    /* +36 */
    unsigned char hasClassification;/* +40 */
    unsigned int classification;    /* +41 */
    unsigned char hasExample;       /* +45 */
    unsigned int example;           /* +46 */
} __attribute__((packed));

class NECDetailWnd : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    NECDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NECDetailWnd();

    void InitConstructData();
    void initTextView();
    void initButtonPic();
    QString markEllipsis(QString text, QFont font);
    void testAutoScreen();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void Tts(const char *text);
    void tts(QString text, bool b);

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
    void stopTTS();
    bool isExtendExist();
    void extendStardy();
    void GetSearchWord(char *out, char *in);

public:
    int m_index;                    /* +0xcc current entry index */
    int m_savedIndex;               /* +0xd0 */
    short m_fontSize;               /* +0xd4 12, 16 or 24 */
    unsigned char m_bSound;         /* +0xd6 the entry has a recorded pronunciation */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    NECDetailSel *m_pSel;           /* +0xdc */
    QGridLayout *m_pLayout;         /* +0xe0 */
    NMQTextView *m_pDetail;         /* +0xe4 */
    NMQTextView *m_pHead;           /* +0xe8 */
    NECAttr *m_pAttr;               /* +0xec */
    char *m_pBuf;                   /* +0xf0 the entry (3853 bytes) */
    NMWndFooter *m_pFooter;         /* +0xf4 */
    ReadAfter *m_pReadAfter;        /* +0xf8 */
    NMIcon3Button *m_pBtn1;         /* +0xfc */
    NMIcon3Button *m_pBtn3;         /* +0x100 */
    NMIcon3Button *m_pBtn14;        /* +0x104 */
    NMIcon3Button *m_pBtn15;        /* +0x108 */
    NMIcon3Button *m_pBtn16;        /* +0x10c */
    NMIcon3Button *m_pBtn17;        /* +0x110 */
    NMIcon3Button *m_pBtn18;        /* +0x114 */
    NMIcon3Button *m_pBtn7;         /* +0x118 */
    NMIcon3Button *m_pBtn5;         /* +0x11c */
    NMIcon3Button *m_pBtn6;         /* +0x120 */
    NMIcon3Button *m_pBtn8;         /* +0x124 */
    ParserBase *m_pParser;          /* +0x128 */
    AutoScreen *m_pAutoScreen;      /* +0x12c */
    StudyWordList *m_pWordList;     /* +0x130 */
    bool m_bExtend;                 /* +0x134 isExtendExist() */
    bool m_bSpeakword;              /* +0x135 Speakword_Init succeeded */
    bool m_bTts;                    /* +0x136 TTS_Init succeeded */
    int m_headHeight;               /* +0x138 the headword's text height (markEllipsis) */
    int m_fontIndex;                /* +0x13c 0, 1, 2 for m_fontSize 12, 16, 24 */
    bool m_bReadSetup;              /* +0x140 initTextView takes the font size from the setup */
};

extern unsigned int dwOffset;
extern unsigned int totalNum;
extern bool isListWnd;
extern bool isSelect;
extern int iFlag;
extern bool isEntryByDesktop;
extern bool isEntryByList;
extern bool g_isListWndFlag;
extern bool g_isAddEngineFlag;
extern QString NEC_opiepath;

#endif
