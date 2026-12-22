/*
 * contentdlg.h: LmddContentDlg, the content window of 朗文当代
 * (lmdd_dict): the entry's examples (all, or the one a picture mark in
 * the entry text leads to) or its usage note, with zoom and TTS title
 * buttons and the selection menu.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours. The type name CONTENT_STATE is in the vendor's mangled
 * names; the enumerator names are ours.
 */
#ifndef CONTENTDLG_H
#define CONTENTDLG_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "lmddglobal.h"

class QPopupMenu;
class TranslateCanceler;
struct tagLmddWord;

enum CONTENT_STATE {
    CONTENT_LIJ = 0,                /* 例句 "Example" */
    CONTENT_YONGF = 1               /* 用法 "Usage" */
};

/* The font size when the last content window opened: the entry window
   takes a size changed in a content window on its close. */
extern int bakfontsize;

class LmddContentDlg : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    /* part: the example to show (from 0), -1: all of them. */
    LmddContentDlg(CONTENT_STATE state, int part, tagLmddWord *word, QWidget *parent = 0,
                   const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmddContentDlg();

    void initializeUI();
    void initialize();
    void unused();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void playTTS(QString text, bool b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouci();
    void procTranslate();

public:
    void procSoundTTS();
    void procZoom();

private:
    NMQTextView *m_pView;           /* +0xcc */
    AutoScreen *m_pAutoScreen;      /* +0xd0 */
    TranslateCanceler *m_pCanceler; /* +0xd4 */
    QPopupMenu *m_pMenu;            /* +0xd8 */
    QString m_selText;              /* +0xdc */
    QRect m_selRect;                /* +0xe0 */
    QPoint m_selPos;                /* +0xf0 */
    unsigned short m_fontSize;      /* +0xf8 12, 16 or 24 */
    int m_part;                     /* +0xfc */
    CONTENT_STATE m_state;          /* +0x100 */
    tagLmddWord *m_pWord;           /* +0x104 the entry window's entry */
};

#endif
