/*
 * cwordlistwnd.h: CWordListWnd, the word list of multinational: the input
 * line, eight words with a scroll bar, and the text of the selected word.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 512); names are ours.
 */
#ifndef CWORDLISTWND_H
#define CWORDLISTWND_H

#include "cbasewnd.h"
#include "dictsetup.h"
#include "mulengine.h"

class QGridLayout;
class QListBoxItem;
class CExplainWnd;
class CInputWnd;
class MulLangParser;
class NMFollowList;
class NMInputWidget;
class NMListBox;
class NMQTextView;

typedef int INT32;

class CWordListWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CWordListWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CWordListWnd();

    void showAScreenWords(int index);
    void showFollowWords(int index);
    void ShowExplainWnd(QListBoxItem *item);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

public slots:
    void ReadDictSetup();
    void ShowPageData(INT32 index);
    void procFunKey(int key);
    void ChangeInputText(const QString &text);
    void ChangeListItem(QListBoxItem *item);
    void ListPreviewItem(QListBoxItem *item);
    void ListNextItem(QListBoxItem *item);
    void handlePressed(QListBoxItem *item);
    void handleScrollBarValueChanged(int value);
    void OnBtnNewWordClick();
    void OnBtnReviewClick();
    void OnBtnSetClick();
    void setCommonText(QString &text);
    /* language: MulDictID */
    virtual void show(INT32 language, QString text, QString caption, UINT16 inputMethod);
    virtual void close();

signals:
    void listClose();               /* never emitted (vendor) */

private:
    QString m_unusedStr;            /* +0xd0 never used (vendor) */
    QString m_caption;              /* +0xd4 */
public:
    CInputWnd *m_pInputWnd;         /* +0xd8 set by CInputWnd after show() */
private:
    CDictSetup::Options m_options;  /* +0xdc */
    int m_unused2;                  /* +0xf0 never used (vendor) */
    QString m_picDir;               /* +0xf4 */
    QString m_inputText;            /* +0xf8 the input, GBK bytes as Latin-1 */
    MulKorWord m_korText;           /* +0xfc the input (韩汉) */
    int m_unused3;                  /* +0x1c8 never used (vendor) */
    NMQTextView *m_pView;           /* +0x1cc */
    QGridLayout *m_pLayout;         /* +0x1d0 holds nothing (vendor) */
    NMInputWidget *m_pInput;        /* +0x1d4 */
    NMFollowList *m_pFollow;        /* +0x1d8 the list and the text with the scroll bar */
    NMListBox *m_pList;             /* +0x1dc */
    CExplainWnd *m_pExplain;        /* +0x1e0 */
    SetupDialog *m_pSetup;          /* +0x1e4 */
    MulLangParser *m_pParser;       /* +0x1e8 */
    int m_fontSize;                 /* +0x1ec 16 */
    int m_language;                 /* +0x1f0 MulDictID */
    int m_dwCurIndex;               /* +0x1f4 */
    unsigned int m_count;           /* +0x1f8 the number of words */
    bool m_bScrolling;              /* +0x1fc the window itself moves the scroll bar */
    bool m_bInput;                  /* +0x1fd ChangeInputText is running */
};

#endif
