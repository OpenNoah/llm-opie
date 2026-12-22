/*
 * querymain.h: NKBQueryMain, the start window of newstandard (新课标): the
 * input line and the four main functions (word book, history, settings,
 * about). Typing (or Enter) opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef QUERYMAIN_H
#define QUERYMAIN_H

#include <qevent.h>
#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "nkbglobal.h"

class NKBWordList;

class NKBQueryMain : public NMQWidget
{
    Q_OBJECT
public:
    NKBQueryMain(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NKBQueryMain();

    void createTopBar();
    void createInputWidget();
    void initEngine();
    void FinalEngine();
    void setDefInput();
    void showWordList(const QString &text);
    void showSetting();
    void showIntro();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);

private slots:
    void procTextChanged(const QString &text);
    void prcoWordListClose();
    void procMainEntryClicked(E_MainfunFlag flag);
    void procSetting();
    void procReview();
    void procNewWord();
    void doReview();

private:
    NMInputWidget *m_pInput;        /* +0xc8 */
    NMMainfunWidget *m_pMainfun;    /* +0xcc */
    NKBWordList *m_pWordList;       /* +0xd0 */
};

#endif
