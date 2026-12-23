/*
 * cversionwnd.h: CVersionWnd, the "About" window of multinational: the
 * dictionary's introduction text, with selection, zoom and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 288); names are ours.
 */
#ifndef CVERSIONWND_H
#define CVERSIONWND_H

#include <qpoint.h>
#include <qrect.h>
#include "cbasewnd.h"
#include "dictsetup.h"
#include "nmgui.h"

class QPopupMenu;

class CVersionWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CVersionWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CVersionWnd();

    void zoom();
    void repaintTitleBar();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    /* language: MulDictID; caption is not used (vendor). */
    virtual void show(unsigned short language, QString caption);
    virtual void close();

protected:
    bool event(QEvent *e);
    void keyPressEvent(QKeyEvent *e);

public slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouWord();
    void procTranslate();
    void OnBtnZoominClick();
    void OnBtnTTSClick();
    void stopTTS();
    void ReadDictSetup();
    void SetFontSize();
    void procSound(const char *text);
    void closeEvent(QCloseEvent *e);

private:
    QString m_picDir;               /* +0xd0 never read (vendor) */
    CDictSetup::Options m_options;  /* +0xd4 */
    int m_unused;                   /* +0xe8 never used (vendor) */
    NMQTextView *m_pView;           /* +0xec */
    QPopupMenu *m_pMenu;            /* +0xf0 */
    QRect m_selRect;                /* +0xf4 */
    QPoint m_selPos;                /* +0x104 */
    int m_fontSize;                 /* +0x10c 12, 16 or 24 */
    int m_unused2;                  /* +0x110 never used (vendor) */
    QString m_about;                /* +0x114 the text */
    unsigned char m_bTranslate;     /* +0x118 a byte, not a bool: not closed since "Translate" was chosen */
    QString m_selText;              /* +0x11c */
};

#endif
