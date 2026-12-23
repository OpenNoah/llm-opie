/*
 * dmwordlistwnd.h: DMWordListWnd, the word list of cartondic: the input
 * line, eight words with a scroll bar, and the cartoon of the selected word.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 296); names are ours.
 */
#ifndef DMWORDLISTWND_H
#define DMWORDLISTWND_H

#include <nmqwidget.h>
#include "dictsetup.h"

class QGridLayout;
class QListBoxItem;
class QTimer;
class DMExplainWnd;
class DMPlayWnd;
class NMFollowList;
class NMInputWidget;
class NMListBox;

typedef int INT32;

class DMWordListWnd : public NMQWidget
{
    Q_OBJECT
public:
    DMWordListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~DMWordListWnd();

    void init(QString text, unsigned short inputMethod);
    void showAScreenWords(int index);
    void ShowExplainWnd(QListBoxItem *item);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

public slots:
    void procPrevLineOnScrollbar();
    void procNextLineOnScrollbar();
    void searchAll();
    void ReadDictSetup();
    bool CheckStrRight(QString text);
    void ShowPageData(INT32 index);
    void animate();
    void OnBtnNewWordClick();
    void OnBtnReviewClick();
    void OnBtnSetClick();
    void procFunKey(int key);
    void ChangeInputText(const QString &text);
    void ChangeListItem(QListBoxItem *item);
    void ListPreviewItem(QListBoxItem *item);
    void ListNextItem(QListBoxItem *item);
    void handlePressed(QListBoxItem *item);
    void handleScrollBarValueChanged(int value);

private:
    CDictSetup::Options m_options;  /* +0xc8 */
    QString m_unusedStr;            /* +0xdc never used (vendor) */
    QString m_picDir;               /* +0xe0 never read (vendor) */
    QTimer *m_pTimer;               /* +0xe4 single shot, 10 ms: animate */
    int m_unused[2];                /* +0xe8 never used (vendor) */
    bool m_bUnused;                 /* +0xf0 never used (vendor) */
    bool m_bDeactivated;            /* +0xf1 play the cartoon again on activation */
    QGridLayout *m_pLayout;         /* +0xf4 holds nothing (vendor) */
    NMInputWidget *m_pInput;        /* +0xf8 */
    NMFollowList *m_pFollow;        /* +0xfc the list and the cartoon with the scroll bar */
    SetupDialog *m_pSetup;          /* +0x100 */
    NMListBox *m_pList;             /* +0x104 */
    DMExplainWnd *m_pExplain;       /* +0x108 */
    int m_unused2;                  /* +0x10c never used (vendor) */
    QString m_unusedStr2;           /* +0x110 never used (vendor) */
    QString m_inputText;            /* +0x114 the input, GBK bytes as Latin-1 */
    int m_dwCurIndex;               /* +0x118 the vendor's name, from a message */
    int m_unused3;                  /* +0x11c never used (vendor) */
    unsigned short m_count;         /* +0x120 the number of words */
    bool m_bSelectFirst;            /* +0x122 select the first row although it is no match */
    DMPlayWnd *m_pPlay;             /* +0x124 */
};

#endif
