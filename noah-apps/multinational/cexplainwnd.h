/*
 * cexplainwnd.h: CExplainWnd, the entry window of multinational: the headword,
 * a banner, the entry text, and title buttons for the next and previous entry
 * and the pronunciation.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 328); names are ours.
 */
#ifndef CEXPLAINWND_H
#define CEXPLAINWND_H

#include <qtimer.h>
#include "cbasewnd.h"
#include "dictsetup.h"

class QLabel;
class NMQTextView;

typedef int INT32;

class CExplainWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CExplainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CExplainWnd();

    void showWordDetail();
    void zoom();
    void repaintTitleBar();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void ReadDictSetup();
    void SetFontSize();
    void procSound(char *text);
    void OnBtnPageDownClick();
    void OnBtnPageUpClick();
    void OnBtnZoominClick();
    void OnBtnSaveClick();
    void OnBtnFollowClick();
    void OnBtnRepeatClick();
    void OnBtnTTSClick();
    void OnBtnTrueVoiceClick();
    /* language: MulDictID */
    virtual void show(INT32 index, INT32 language);
    virtual void close();

private:
    CDictSetup::Options m_options;  /* +0xd0 */
    int m_unused;                   /* +0xe4 never used (vendor) */
    int m_fontSize;                 /* +0xe8 16 */
    int m_unused2;                  /* +0xec never used (vendor) */
    QTimer m_voiceTimer;            /* +0xf0 single shot, 500 ms: OnBtnTrueVoiceClick */
    int m_unused3;                  /* +0x11c never used (vendor) */
    NMQTextView *m_pHeadView;       /* +0x120 */
    QLabel *m_pBanner;              /* +0x124 */
    NMQTextView *m_pView;           /* +0x128 */
    QString m_picDir;               /* +0x12c */
    unsigned int m_dwCurIndex;      /* +0x130 */
    int m_language;                 /* +0x134 MulDictID */
    unsigned int m_count;           /* +0x138 the number of words */
    int m_soundModel;               /* +0x13c 0: speak the word on its own */
    bool m_bHasSound;               /* +0x140 a dictionary into Chinese */
    int m_headHeight;               /* +0x144 */
};

#endif
