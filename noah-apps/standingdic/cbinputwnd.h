/*
 * cbinputwnd.h: CBInputWnd, the input window of one standingdic list:
 * the input line and the four main functions.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 216); names are ours.
 */
#ifndef CBINPUTWND_H
#define CBINPUTWND_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "cbfont.h"
#include "cbglobal.h"

class CBListWnd;

class CBInputWnd : public NMQWidget
{
    Q_OBJECT
public:
    CBInputWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBInputWnd();

    void resetInput();              /* never called (vendor) */

protected:
    bool event(QEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    int m_unused;                   /* +0xc8 never written or read */
    NMInputWidget *m_pInput;        /* +0xcc */
    NMMainfunWidget *m_pMainfun;    /* +0xd0 */
    CBListWnd *m_pListWnd;          /* +0xd4 */
};

#endif
