/*
 * display.h: NKBDisplay, the entry window of newstandard (新课标): the
 * headword and the phonetics on top, the explanation below, a bottom bar
 * with six buttons (助记, 词块, 联想, 辨析: the entry's attributes; 考题: its
 * tests; 学习: the 诺亚词霸（英） study window) and title buttons.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x840); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "nkbengine.h"

class QTimer;
class QPopupMenu;
class QButtonGroup;
class ReadAfter;
class StudyWordList;
class TranslateCanceler;
class NKBButton;
class NKBDisplayExam;
class NKBDisplayText;

class NKBDisplay : public NMQWidget
{
    Q_OBJECT
public:
    NKBDisplay(bool initEngine, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NKBDisplay();

    void initEngine();
    void FinalEngine();
    void createWidget();
    void createFollowReadWidget();
    void initTrans();
    void InitWidgetState();
    void getFontSizeFromDictSetup();
    void setFontSizeToDictSetup();
    void repaintTitleBar();
    void displayContext();
    bool getDisplayContext(unsigned int index);
    void procPressKey();
    void captureWord(const QString &word, const QRect &rect, const QPoint &pos);
    void disposeString(QString &s);
    void tts(const char *text);
    QString loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                       QString zoom, QString save, QString follow, QString repeat, QString tts,
                       QString voice) const;

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

signals:
    void signal_close();

public slots:
    void procNext();
    void procPrior();
    void procZoom();
    void procSave();
    void procFollow();
    void procRead2();
    void procTTS();
    void procSound();
    void procBottomBarClick(int id);
    void procTranslate();
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouci();
    void procSelTextSouju();
    void procDisplayTextClose();
    bool isExtendExist();
    void extendStardy();
    void GetSearchWord(char *dst, char *src);
    void initButtonPic();

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);

private:
    QPopupMenu *m_pMenu;            /* +0xc8 the menu of a selection */
    QRect m_selRect;                /* +0xcc */
    QPoint m_selPos;                /* +0xdc */
    NMQTextView *m_pDetail;         /* +0xe4 the explanation */
    NMQTextView *m_pHead;           /* +0xe8 */
    QWidget *m_pBar;                /* +0xec the bottom bar */
    QButtonGroup *m_pGroup;         /* +0xf0 */
    NKBButton *m_pMemoryBtn;        /* +0xf4 助记 */
    NKBButton *m_pBlockBtn;         /* +0xf8 词块 */
    NKBButton *m_pAssocBtn;         /* +0xfc 联想 */
    NKBButton *m_pDiscrBtn;         /* +0x100 辨析 */
    NKBButton *m_pExamBtn;          /* +0x104 考题 */
    NKBDisplayExam *m_pExam;        /* +0x108 the test window */
    NKBDisplayText *m_pText;        /* +0x10c the attribute window */
    NKBButton *m_pStudyBtn;         /* +0x110 学习 */
    NkbEntry m_entry;               /* +0x114 the entry shown */
    unsigned char m_bZoomIn;                 /* +0x819 the zoom button's picture */
    unsigned char m_bToggle;                 /* +0x81a changed by procNext(), never read (vendor) */
    bool m_bHasSound;               /* +0x81b the pronunciation is in the sound file */
    bool m_bInitEngine;             /* +0x81c the window opens and closes the engines */
    int m_unused820;                /* +0x820 never used (vendor) */
    TranslateCanceler *m_pCanceler; /* +0x824 */
    QString m_selText;              /* +0x828 */
    ReadAfter *m_pReadAfter;        /* +0x82c */
    QTimer *m_pSoundTimer;          /* +0x830 reads the headword 0.5 s after it is shown */
    unsigned int m_key;             /* +0x834 the key procPressKey() handles */
    StudyWordList *m_pStudy;        /* +0x838 */
    bool m_bExtend;                 /* +0x83c the headword is in 诺亚词霸（英） */
};

#endif
