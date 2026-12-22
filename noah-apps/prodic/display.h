/*
 * display.h: NETDisplay, the entry window of prodic (专业词典): the headword
 * on top (one line, cut when it is long), the explanation below and a
 * copyright line, with seven title buttons.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0xb14); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qfont.h>
#include <qrect.h>
#include <qpoint.h>
#include <qevent.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "netengine.h"

class QPopupMenu;
class ReadAfter;
class TranslateCanceler;

class NETDisplay : public NMQWidget
{
    Q_OBJECT
public:
    NETDisplay(bool initEngine, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NETDisplay();

    void initEngine();
    void FinalEngine();
    void createWidget();
    void createFollowReadWidget();
    void initTrans();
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
                       QString zoom, QString follow, QString repeat, QString tts,
                       QString voice) const;

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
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
    void procTranslate();
    QString markEllipsis(const QString text, const QFont font);
    void GetSearchWord(char *dst, char *src);

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTTS();
    void procSelTextTranslate();
    void procSelTextSouci();
    void procSelTextSouju();

private:
    NMQTextView *m_pHead;           /* +0xc8 the headword */
    NMQTextView *m_pDetail;         /* +0xcc the explanation */
    NETEntry m_entry;               /* +0xd0 the entry shown */
    unsigned char m_bZoomIn;        /* +0xacf the zoom button's picture */
    unsigned char m_bToggle;        /* +0xad0 changed by procNext(), never read (vendor) */
    bool m_bHasSound;               /* +0xad1 always FALSE (vendor): the pronunciation
                                       functions are off */
    bool m_bInitEngine;             /* +0xad2 the window opens and closes the engines */
    int m_unusedAD4;                /* +0xad4 never used (vendor) */
    ReadAfter *m_pReadAfter;        /* +0xad8 */
    unsigned int m_key;             /* +0xadc the key procPressKey() handles */
    QPopupMenu *m_pMenu;            /* +0xae0 the menu of a selection */
    QRect m_selRect;                /* +0xae4 */
    QPoint m_selPos;                /* +0xaf4 */
    QString m_selText;              /* +0xafc */
    TranslateCanceler *m_pCanceler; /* +0xb00 */
    NMWndFooter *m_pFooter;         /* +0xb04 */
    int m_headHeight;               /* +0xb08 the headword view's height */
    int m_fontIndex;                /* +0xb0c 0, 1, 2: the font size 12, 16, 24 */
    bool m_unusedB10;               /* +0xb10 set, never read (vendor) */
    unsigned char m_bCE;            /* +0xb11 g_engine, never read (vendor) */
};

#endif
