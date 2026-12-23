/*
 * dmversionwnd.h: DMVersionWnd, the "About" window of cartondic: the
 * dictionary's introduction text, with selection, zoom and TTS.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 272); names are ours.
 */
#ifndef DMVERSIONWND_H
#define DMVERSIONWND_H

#include <qpoint.h>
#include <qrect.h>
#include <nmqwidget.h>
#include "dictsetup.h"
#include "nmgui.h"

class QPopupMenu;

class DMVersionWnd : public NMQWidget
{
    Q_OBJECT
public:
    DMVersionWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~DMVersionWnd();

    void show();
    void zoom();
    void repaintTitleBar();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual void close();

protected:
    bool event(QEvent *e);
    void keyPressEvent(QKeyEvent *e);

public slots:
    void OnBtnZoominClick();
    void OnBtnTTSClick();
    void stopTTS();
    void ReadDictSetup();
    void SetFontSize();
    void procSound(const char *text);
    void closeEvent(QCloseEvent *e);

private slots:
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouWord();
    void procTranslate();

private:
    QString m_picDir;               /* +0xc8 never read (vendor) */
    CDictSetup::Options m_options;  /* +0xcc */
    int m_unused;                   /* +0xe0 never used (vendor) */
    NMQTextView *m_pView;           /* +0xe4 */
    QPopupMenu *m_pMenu;            /* +0xe8 */
    QRect m_selRect;                /* +0xec */
    QPoint m_selPos;                /* +0xfc */
    int m_fontSize;                 /* +0x104 12, 16 or 24 */
    bool m_bTTS;                    /* +0x108 the text is being read aloud */
    unsigned char m_bTranslate;              /* +0x109 not closed since "Translate" was chosen */
    QString m_selText;              /* +0x10c */
};

#endif
