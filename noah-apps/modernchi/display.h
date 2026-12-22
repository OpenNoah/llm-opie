/*
 * display.h: XHSYDisplay, the entry window of modernchi (现代汉语): the
 * headword on top ("Head"), the explanation below ("Detail"), a footer with
 * the extension (诺亚词霸 word list), bilingual/Chinese, synonym, antonym
 * and see-also buttons, and title buttons for the next and previous entry,
 * zoom, the word book and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 356); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "xhsyglobal.h"
#include "xhsyengine.h"
#include "xhparser.h"

class QPopupMenu;
class TranslateCanceler;
class XHSYReferToDialog;
class StudyWordList;

class XHSYDisplay : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    XHSYDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~XHSYDisplay();

    void displayWidget(unsigned int index);
    void display();
    void repaintTitleBar();
    void testAutoScreen();
    void soundTTS(QString text, unsigned char mode);
    /* Empty and never called; the vendor binary does not export its name
       (ours). */
    void unused();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void reDisplay(INT32 index);
    void procSound();
    void procSave();
    void procPrev();
    void procNext();
    void procZoom();
    void procFollow();
    void procRepeat();
    void procButtonClicked(E_ButtonFlag flag, E_ButtonClickState state);
    void DoubleExplainClicked(E_ButtonFlag flag, E_ButtonClickState state);
    void procTranslate();
    void procSame();
    void procFanYi();
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();
    void stopTTS();
    bool isExtendExist();
    void extendStardy();

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void handleImageClicked(unsigned int index);
    void PreProcWordHead(char *word);

signals:
    void pressCloseButton();

public:
    /* (XHSYReferToDialog::closeEvent sets the one from the other) */
    unsigned int m_listIndex;       /* +0xcc the entry the window was opened on (follows
                                       next/prev unless reDisplay()ed) */
    unsigned int m_index;           /* +0xd0 the entry shown */
private:
    NMQTextView *m_pHead;           /* +0xd4 */
    NMQTextView *m_pDetail;         /* +0xd8 */
    NMWndFooter *m_pFooter;         /* +0xdc */
    NMIcon3Button *m_pSeeAlsoBtn;   /* +0xe0 */
    NMIcon3Button *m_pSynonymBtn;   /* +0xe4 */
    NMIcon3Button *m_pAntonymBtn;   /* +0xe8 */
    NMIcon3Button *m_pBilingualBtn; /* +0xec */
    NMIcon3Button *m_pChineseBtn;   /* +0xf0 */
    XHSYParser *m_pParser;          /* +0xf4 */
    XHSYReferToDialog *m_pReferDlg; /* +0xf8 */
    TranslateCanceler *m_pCanceler; /* +0xfc */
    QPopupMenu *m_pMenu;            /* +0x100 */
    AutoScreen *m_pAutoScreen;      /* +0x104 */
    QString m_unused108;            /* +0x108 never used (vendor) */
    unsigned int m_count;           /* +0x10c XH_GetWordCount() */
    unsigned short m_fontSize;      /* +0x110 12, 16 or 24 */
    int m_unused114;                /* +0x114 never used (vendor) */
    bool m_unused118;               /* +0x118 never used (vendor) */
    unsigned char m_bBilingual;     /* +0x119 the bilingual text is shown */
    int m_synoNum;                  /* +0x11c */
    int m_synoAddr;                 /* +0x120 */
    int m_reveNum;                  /* +0x124 */
    int m_reveAddr;                 /* +0x128 */
    int m_seeNum;                   /* +0x12c */
    int m_seeAddr;                  /* +0x130 */
    int m_bReDisplayed;             /* +0x134 an entry opened from a list of this window:
                                       closing returns to the list */
    QString m_selText;              /* +0x138 */
    QRect m_selRect;                /* +0x13c */
    QPoint m_selPos;                /* +0x14c */
    StudyWordList *m_pStudyList;    /* +0x154 */
    bool m_bExtend;                 /* +0x158 the headword is in the extension dictionary */
    NMIcon3Button *m_pExtendBtn;    /* +0x15c */
    char *m_pEntry;                 /* +0x160 an XHEntry */
};

#endif
