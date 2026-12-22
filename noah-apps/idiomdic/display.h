/*
 * display.h: IdiomDisplay, the entry window of idiomdic (成语大辞典): the
 * headword on top ("Head"), the explanation below ("Detail"), a footer with
 * the 提示, 出处, 同反义辨析, 典故 and 另见 buttons (the first four show the
 * entry's attributes in the 诺亚词霸（汉） extension dictionary), and title
 * buttons for the next and previous entry, zoom, the word book and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 340); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <qfont.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "idiomglobal.h"
#include "idiomengine.h"
#include "idmparser.h"
#include "dictquery.h"

class QFrame;
class QPopupMenu;
class TranslateCanceler;
class MyButton;
class IdiomDisplayText;

class IdiomDisplay : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    IdiomDisplay(QString word, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                 bool hasTaskBar = FALSE);
    ~IdiomDisplay();

    void displayWidget(unsigned int index);
    void display();
    void repaintTitleBar();
    void testAutoScreen();
    void soundTTS(QString text, unsigned char mode);
    QString markEllipsis(QString str, QFont font);
    /* Never called; the vendor binary does not export their names (ours). */
    QString delBraces(const QString &s);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                       QString zoom, QString save, QString unused, QString tts) const;

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procFollow();
    void procSound();
    void procSave();
    void procPrev();
    void procNext();
    void procZoom();
    void procReceiveMessage(const QString &word);
    void procTranslate();
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();
    void procSeeClicked();
    void procTipClicked();
    void procDianGuClicked();
    void procSourceClicked();
    void procPhraseClicked();
    void LoadImage();
    void handleImageClicked(unsigned int index);
    void parseString(UINT32 attr);

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);

signals:
    void pressCloseButton();

private:
    void stopTTS();

    IDIOMParser *m_pParser;         /* +0xcc */
    NMQTextView *m_pHead;           /* +0xd0 */
    NMQTextView *m_pDetail;         /* +0xd4 */
    QFrame *m_pFooter;              /* +0xd8 */
    MyButton *m_pTipBtn;            /* +0xdc 提示 */
    MyButton *m_pSeeBtn;            /* +0xe0 另见 */
    MyButton *m_pDianGuBtn;         /* +0xe4 典故 */
    MyButton *m_pSourceBtn;         /* +0xe8 出处 */
    MyButton *m_pPhraseBtn;         /* +0xec 同反义辨析 */
    IdiomDisplayText *m_pText;      /* +0xf0 the attribute window */
    TranslateCanceler *m_pCanceler; /* +0xf4 */
    QPopupMenu *m_pMenu;            /* +0xf8 */
    AutoScreen *m_pAutoScreen;      /* +0xfc */
    IdiomEntry *m_pEntry;           /* +0x100 the entry shown */
    QString m_opieDir;              /* +0x104 $OPIEDIR */
    QString m_word;                 /* +0x108 the input the window was opened with */
    unsigned int m_index;           /* +0x10c the entry shown */
    unsigned int m_count;           /* +0x110 IdiomGetWordCount() */
    unsigned int m_seeFrom;         /* +0x114 the entry a 另见 jump left */
    int m_unused118;                /* +0x118 never read (vendor) */
    unsigned short m_fontSize;      /* +0x11c 12, 16 or 24 */
    int m_bSee;                     /* +0x120 showing a 另见 entry: closing returns */
    QString m_selText;              /* +0x124 */
    QRect m_selRect;                /* +0x128 */
    QPoint m_selPos;                /* +0x138 */
    CBEntry *m_pCB;                 /* +0x140 its record in the extension dictionary */
    QString m_attrText;             /* +0x144 the attribute text parseString() made */
    int m_headHeight;               /* +0x148 */
    int m_fontIndex;                /* +0x14c 0, 1, 2: 12, 16, 24 points */
    bool m_unused150;               /* +0x150 never read (vendor) */
};

#endif
