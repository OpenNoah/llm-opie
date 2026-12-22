/*
 * display.h: LmddDisplay, the entry window of 朗文当代 (lmdd_dict): the
 * headword view on top, the entry text below; the title buttons next,
 * previous, zoom, save, read-after, repeat, TTS and pronunciation; a
 * footer of attribute buttons (extended study, picture, explanations,
 * bilingual/Chinese/English, word root or derived words, compare,
 * antonyms, ..., usage, examples) that open the list and content windows.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 368); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <qfont.h>
#include <qvaluelist.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "lmddglobal.h"
#include "readafter.h"

class QPopupMenu;
class QTimer;
class TranslateCanceler;
class StudyWordList;
struct tagLmddWord;

class LmddDisplay : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    LmddDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmddDisplay();

    void display();
    void initData();
    void setFontSize(unsigned short size);
    void setDispPart(int part);
    char *displayPart(char *s);
    void resizeView();
    QString markEllipsis(QString str, QFont font, int width);
    void soundTTS(QString text, unsigned char mode);
    void autoSound();
    void closeTrueMp3();
    int isExtendStudyExist();

    virtual void playTTS(QString text, bool b);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);

signals:
    void pressCloseButton();

public slots:
    void procExpOp();
    void procSound();
    void procFollow();
    void procRepeat();
    void procTTS();
    void procSave();
    void procPrev();
    void procNext();
    void procZoom();
    void procPinyinShow();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void handleImageClicked(unsigned int n);
    void procTranslate();
    void procSelTextSouju();
    void procSelTextSouci();
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void timeOut();
    void procLij();
    void procYongf();
    void procPiany();
    void procFany();
    void procBij();
    void procPais();
    void procCig();
    void procShiy();
    void procStudy();
    void procIllustration();

private:
    void stopSound();               /* inline, display.cpp */

    QString m_head;                 /* +0xcc the headword as the study and 诺亚词霸
                                       look-ups take it (procLmddString) */
    NMQTextView *m_pHead;           /* +0xd0 the headword */
    NMQTextView *m_pDetail;         /* +0xd4 the entry text */
    AutoScreen *m_pAutoScreen;      /* +0xd8 */
    QTimer *m_pSoundTimer;          /* +0xdc the automatic pronunciation */
    ReadAfter *m_pReadAfter;        /* +0xe0 */
    unsigned short m_fontSize;      /* +0xe4 12, 16 or 24 */
    QString m_queryWord;            /* +0xe8 Enter: the headword for 诺亚词霸 */
    TranslateCanceler *m_pCanceler; /* +0xec */
    tagLmddWord *m_pBuf;            /* +0xf0 the entry (malloc(0x93a4)) */
    int m_unused1;                  /* +0xf4 set to -1, never read (vendor) */
    bool m_bUnused2;                /* +0xf8 set to FALSE, never read (vendor) */
    QValueList<unsigned int> m_history; /* +0xfc the entries to go back to */
    QString m_selText;              /* +0x100 */
    QRect m_selRect;                /* +0x104 */
    QPoint m_selPos;                /* +0x114 */
    bool m_bMp3;                    /* +0x11c an MP3 is open (never set, vendor) */
    QPopupMenu *m_pMenu;            /* +0x120 */
    QTimer *m_pMp3Timer;            /* +0x124 */
    NMWndFooter *m_pFooter;         /* +0x128 */
    NMIcon3Button *m_pLij;          /* +0x12c 例句 */
    NMIcon3Button *m_pYongf;        /* +0x130 用法 */
    NMIcon3Button *m_pPiany;        /* +0x134 */
    NMIcon3Button *m_pFany;         /* +0x138 反义 */
    NMIcon3Button *m_pBij;          /* +0x13c 比较 */
    NMIcon3Button *m_pExpOp;        /* +0x140 bilingual / Chinese / English */
    NMIcon3Button *m_pCig;          /* +0x144 词根, or 派生 */
    NMIcon3Button *m_pShiy;         /* +0x148 释义 */
    NMIcon3Button *m_pIllustration; /* +0x14c the picture */
    NMIcon3Button *m_pStudy;        /* +0x150 the extended study */
    int m_unused3;                  /* +0x154 set to 0, never read (vendor) */
    int m_unused4;                  /* +0x158 set to 0, never read (vendor) */
    StudyWordList *m_pStudyList;    /* +0x15c */
    int m_dispPart;                 /* +0x160 the definition from its n-th line
                                       (setDispPart); -1: all */
    int m_imageOffset;              /* +0x164 the pictures before that line */
    unsigned int m_count;           /* +0x168 */
    /* An enum, not an int: the vendor's scheduling in display() shows a
       type that does not alias the parser's int fields. */
    enum { EXP_BOTH, EXP_CHINESE, EXP_ENGLISH } m_expOp; /* +0x16c the explanations
                                       shown: bilingual, Chinese, English */
};

#endif
