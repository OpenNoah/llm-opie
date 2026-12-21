/*
 * gradeinputwnd.h: GRADEInputWnd, the input window of one gradedic level:
 * the input line and the four main functions.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 216); names are ours.
 */
#ifndef GRADEINPUTWND_H
#define GRADEINPUTWND_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "gradefont.h"
#include "gradeglobal.h"

class GRADEListWnd;

class GRADEInputWnd : public NMQWidget
{
    Q_OBJECT
public:
    GRADEInputWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GRADEInputWnd();

    void resetInput();              /* never called (vendor) */

protected:
    bool event(QEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    int m_i0c8;                     /* +0xc8 set to -1 */
    GRADEListWnd *m_pListWnd;       /* +0xcc */
    NMInputWidget *m_pInput;        /* +0xd0 */
    NMMainfunWidget *m_pMainfun;    /* +0xd4 */
};

#endif
