/*
 * display.h: GCDisplay, the entry window of ancientchi: the headword on
 * top ("Head"), the entry text below ("Detail"), a footer with the
 * attribute and extension-study buttons, and title buttons for the
 * previous and next entry, zoom and the word book.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 292); names are ours.
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <qfont.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "gcglobal.h"

class QPopupMenu;
class TranslateCanceler;
class GCAttrDisplay;
class StudyWordList;

class GCDisplay : public NMQWidget
{
    Q_OBJECT
public:
    GCDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GCDisplay();

    void resizeView();
    QString markEllipsis(QString str, QFont font);
    void display();
    void initData();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procSound();
    void procTTS();
    void procSave();
    void procPrev();
    void procNext();
    void procZoom();
    void procReceiveMessage(const QString &word);
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();
    void procCaptureWord();
    void procCaptureSentences();
    void proSelTextSouci();
    void procPopupMenu();
    void ImageClicked(unsigned int index);
    void procButtonClicked(E_ButtonFlag flag, E_ButtonClickState state);
    bool isExtendExist();
    void extendStardy();
    void delSomeWord(char *s);

private:
    NMQTextView *m_pHead;           /* +0xc8 the headword */
    NMQTextView *m_pDetail;         /* +0xcc the entry text */
    GCAttrDisplay *m_pAttr;         /* +0xd0 never deleted (vendor) */
    NMWndFooter *m_pFooter;         /* +0xd4 */
    NMIcon3Button *m_pAttrBtn;      /* +0xd8 */
    QPopupMenu *m_pMenu;            /* +0xdc */
    AutoScreen *m_pAutoScreen;      /* +0xe0 */
    unsigned short m_fontSize;      /* +0xe4 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xe8 */
    QString m_selText;              /* +0xec */
    QRect m_selRect;                /* +0xf0 */
    QPoint m_selPos;                /* +0x100 */
    QString m_unused;               /* +0x108 never used (vendor) */
    StudyWordList *m_pStudy;        /* +0x10c */
    bool m_bExtend;                 /* +0x110 the word is in the extension dictionary */
    NMIcon3Button *m_pStudyBtn;     /* +0x114 */
    char *m_pBuf;                   /* +0x118 the entry (malloc(0x4e8)) */
    int m_headHeight;               /* +0x11c */
    int m_fontIndex;                /* +0x120 1: 16 points, 2: 24 points */
};

#endif
