/*
 * necmainwnd.h: NECMainWnd, the start window of 新英汉 (newecdic): the
 * input line and the four main functions.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef NECMAINWND_H
#define NECMAINWND_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "necfont.h"

class NECListWnd;

class NECMainWnd : public NMQWidget
{
    Q_OBJECT
public:
    NECMainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NECMainWnd();
    void initLineEdit();

protected:
    bool event(QEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    int m_i0c8;                     /* +0xc8 set to -1, never read */
    NECListWnd *m_pListWnd;         /* +0xcc */
    NMInputWidget *m_pInput;        /* +0xd0 */
    NMMainfunWidget *m_pMainfun;    /* +0xd4 */
    int m_i0d8;                     /* +0xd8 never used */
};

extern unsigned short NEC_g_inputmethod;
extern QString NEC_opiepath;

#endif
