/*
 * dmexplainwnd.h: DMExplainWnd, the entry window of cartondic: the entry
 * text on the left, the word's cartoon on the right, an empty footer, and
 * title buttons for the next and previous entry, zoom, the word book,
 * read-after, repeated pronunciation, TTS and the pronunciation.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 444); names are ours.
 */
#ifndef DMEXPLAINWND_H
#define DMEXPLAINWND_H

#include <qpoint.h>
#include <qrect.h>
#include <qtimer.h>
#include <nmqwidget.h>
#include "dictsetup.h"
#include "nmgui.h"

class QGridLayout;
class QPopupMenu;
class DMParser;
class DMPlayWnd;
class NMWndFooter;
class ReadAfter;

class DMExplainWnd : public NMQWidget, public TTSPlayer
{
    Q_OBJECT
public:
    DMExplainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~DMExplainWnd();

    void init(unsigned short index);
    void showWordDetail();
    void checkSound();
    void zoom();
    void repaintTitleBar();
    void prevWord();                /* unused (vendor); name ours */
    void prevWord2();               /* unused (vendor); name ours */
    QString TrimSoundString(QString text);
    virtual void playTTS(QString text, bool b);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    bool eventFilter(QObject *o, QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void procfinishAutoScreen();
    void CheckSoundState();
    void stopTTS();
    void ReadDictSetup();
    void SetFontSize();
    void procSound(const char *text);
    void animate();
    void OnBtnPageDownClick();
    void OnBtnPageUpClick();
    void OnBtnZoominClick();
    void OnBtnSaveClick();
    void OnBtnFollowClick();
    void OnBtnRepeatClick();
    void OnBtnTTSClick();
    void OnBtnTrueVoiceClick();
    void PlayTrueSound();
    void PlayRepeatSound();

private slots:
    void query(const QString &word);
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procSelTextCapture();
    void procSelTextTranslate();
    void procSelTextTTS();
    void procSelTextSouju();
    void procSelTextSouWord();
    void procTranslate();

private:
    CDictSetup::Options m_options;  /* +0xcc */
    QTimer *m_pTimer;               /* +0xe0 single shot, 10 ms: animate */
    QTimer m_soundTimer;            /* +0xe4 300 ms: CheckSoundState */
    QTimer m_voiceTimer;            /* +0x110 single shot, 10 ms: OnBtnTrueVoiceClick */
    QString m_picDir;               /* +0x13c never read (vendor) */
    QString m_unusedStr;            /* +0x140 never used (vendor) */
    QString m_unusedStr2;           /* +0x144 never used (vendor) */
    int m_unused;                   /* +0x148 never used (vendor) */
    DMPlayWnd *m_pPlay;             /* +0x14c */
    QGridLayout *m_pLayout;         /* +0x150 holds nothing (vendor) */
    int m_unused2;                  /* +0x154 never used (vendor) */
    NMQTextView *m_pView;           /* +0x158 */
    NMWndFooter *m_pFooter;         /* +0x15c */
    int m_unused3;                  /* +0x160 never used (vendor) */
    int m_fontSize;                 /* +0x164 12, 16 or 24 */
    bool m_bSpeak;                  /* +0x168 always TRUE after init (vendor) */
    bool m_bDeactivated;            /* +0x169 play the cartoon again on activation */
    bool m_bTTS;                    /* +0x16a the text is being read aloud */
    bool m_bHasSound;               /* +0x16b the word has a pronunciation */
    int m_repeat;                   /* +0x16c never read (vendor) */
    int m_unused4;                  /* +0x170 never used (vendor) */
    unsigned int m_dwCurIndex;      /* +0x174 the entry (the vendor's name, from a message) */
    int m_soundModel;               /* +0x178 0: speak the word on its own */
    ReadAfter *m_pReadAfter;        /* +0x17c never deleted (vendor) */
    QPopupMenu *m_pMenu;            /* +0x180 */
    QRect m_selRect;                /* +0x184 */
    QPoint m_selPos;                /* +0x194 */
    QString m_opieDir;              /* +0x19c */
    QString m_headword;             /* +0x1a0 */
    QString m_soundName;            /* +0x1a4 */
    QString m_selText;              /* +0x1a8 */
    unsigned char m_bTranslate;              /* +0x1ac not closed since "Translate" was chosen */
    unsigned int m_count;           /* +0x1b0 the number of words */
    AutoScreen *m_pAutoScreen;      /* +0x1b4 never deleted (vendor) */
    DMParser *m_pParser;            /* +0x1b8 */
};

#endif
