/*
 * hydcddetailwnd.h: HYDCDDetailWnd, the entry window of 汉英大辞典 (cedict):
 * the headword view ("Head") on top, the entry text ("Detail") below, the
 * footer buttons (previous, zoom, wordbook, next) and TTS reading.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 288); names are ours.
 */
#ifndef HYDCDDETAILWND_H
#define HYDCDDETAILWND_H

#include <qfont.h>
#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"

class QTimer;
class QPopupMenu;
class LmceParser;
class StudyWordList;
class TranslateCanceler;

/* The attribute block of an entry (15 bytes, packed: the engine stores it
   at offset 128 of the entry buffer). The offsets go to g_dwOffset for the
   attribute windows. */
struct HYDCDAttr
{
    unsigned char hasSeeAlso;       /* +0 */
    unsigned int seeAlso;           /* +1 */
    unsigned char hasCompound;      /* +5 */
    unsigned int compound;          /* +6 */
    unsigned char hasExample;       /* +10 */
    unsigned int example;           /* +11 */
} __attribute__((packed));

class HYDCDPropertyWnd;

/* The text selection state (new'd in the constructor, 32 bytes). */
struct HYDCDDetailSel
{
    QTimer *timer;                  /* +0 */
    QPopupMenu *menu;               /* +4 */
    QRect rect;                     /* +8 */
    QPoint pos;                     /* +24 */
};

class HYDCDDetailWnd : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    HYDCDDetailWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~HYDCDDetailWnd();

    void InitConstructData();
    void initTextView();
    void initButtonPic();
    void recorverCoordinate();
    QString markEllipsis(QString text, QFont font, int width);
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
    void keyPressEvent(QKeyEvent *e);

signals:
    void clicked();

protected slots:
    void changeflag() { m_bKeyBusy = FALSE; }
    void SetTTSStateFlag();
    void closeEvent(QCloseEvent *e);
    void ImageClicked(unsigned int id);
    void lastButtonClicked();
    void nextButtonClicked();
    void magButtonClicked();
    void procButtonClicked(E_ButtonFlag flag, E_ButtonClickState state);
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTtsPressed();
    void procTranslate();
    void procUninitSound();
    void procSelTextSouci();
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouju();
    bool isExtendExist();
    void extendStardy();

public:
    int m_index;                    /* +0xcc current entry index */
    int m_savedIndex;               /* +0xd0 */
    bool m_bKeyBusy;                /* +0xd4 cleared by changeflag() */
    short m_fontSize;               /* +0xd6 */
    TranslateCanceler *m_pCanceler; /* +0xd8 */
    HYDCDDetailSel *m_pSel;         /* +0xdc */
    NMQTextView *m_pDetail;         /* +0xe0 */
    NMQTextView *m_pHead;           /* +0xe4 */
    HYDCDAttr *m_pAttr;             /* +0xe8 attributes of the entry */
    char *m_pBuf;                   /* +0xec the entry (5207 bytes) */
    NMWndFooter *m_pFooter;         /* +0xf0 */
    HYDCDPropertyWnd *m_pProperty;  /* +0xf4 the "see also" list, while open */
    NMIcon3Button *m_pExampleBtn;   /* +0xf8 */
    NMIcon3Button *m_pSeeAlsoBtn;   /* +0xfc */
    NMIcon3Button *m_pCompoundBtn;  /* +0x100 */
    LmceParser *m_pParser;          /* +0x104 */
    AutoScreen *m_pAutoScreen;      /* +0x108 */
    StudyWordList *m_pWordList;     /* +0x10c the extension study list */
    bool m_bExtend;                 /* +0x110 the headword is in the extension dictionary */
    NMIcon3Button *m_pExtendBtn;    /* +0x114 */
    int m_contentsX;                /* +0x118 */
    int m_contentsY;                /* +0x11c */
};

extern unsigned int g_dwOffset;
extern bool g_bListWnd;
extern bool g_bSelect;
extern short g_AttrIndex;
extern bool g_bEntryByDesktop;
extern bool g_bEntryByList;

#endif
