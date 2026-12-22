/*
 * mainwindow.h: XHSYMainWindow, the start window of modernchi (现代汉语):
 * the input line and the four main functions (new words, history,
 * settings, about). Typing (or Enter) opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "xhsyglobal.h"

class XHSYWordFollowWindow;
class XHSYDictIntroWindow;
class SetupDialog;

class XHSYMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    XHSYMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~XHSYMainWindow();

protected:
    bool event(QEvent *e);

public slots:
    void procTextChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    SetupDialog *m_pSetup;              /* +0xc8 */
    XHSYWordFollowWindow *m_pWordList;  /* +0xcc */
    NMMainfunWidget *m_pMainfun;        /* +0xd0 */
    NMInputWidget *m_pInput;            /* +0xd4 */
    XHSYDictIntroWindow *m_pDictInfo;   /* +0xd8 */
};

#endif
