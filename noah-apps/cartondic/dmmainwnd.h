/*
 * dmmainwnd.h: DMMainWnd, the start window of cartondic: the input line and
 * the four main functions (new words, history, settings, about). Typing
 * opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 260); names are ours.
 */
#ifndef DMMAINWND_H
#define DMMAINWND_H

#include <nmqwidget.h>
#include "nmcommondefs.h"

class DMVersionWnd;
class DMWordListWnd;
class NMInputWidget;
class NMMainfunWidget;
class SetupDialog;

class DMMainWnd : public NMQWidget
{
    Q_OBJECT
public:
    DMMainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~DMMainWnd();

protected:
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    bool CheckStrRight(QString text);
    void OnBtnFOneClick();
    void OnBtnFTwoClick();
    void OnBtnFThreeClick();
    void OnBtnFFourClick();
    void OnEdtInputChange(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);
    void procFunKey(int key);

protected slots:
    void closeEvent(QCloseEvent *e);
    bool event(QEvent *e);

private:
    QString m_picDir;               /* +0xc8 never read (vendor) */
    unsigned short m_inputMethod;   /* +0xcc handed to the word list */
    int m_unused[8];                /* +0xd0 never used (vendor) */
    DMWordListWnd *m_pWordList;     /* +0xf0 */
    DMVersionWnd *m_pVersion;       /* +0xf4 */
    NMInputWidget *m_pInput;        /* +0xf8 */
    NMMainfunWidget *m_pMainfun;    /* +0xfc */
    SetupDialog *m_pSetup;          /* +0x100 */
};

#endif
