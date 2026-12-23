/*
 * lmecmainwnd.h: LmecMainWnd, the start window of 朗文双解 (longman): the
 * input line and the four main functions.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef LMECMAINWND_H
#define LMECMAINWND_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "lmecfont.h"

class LmecListWnd;

class LmecMainWnd : public NMQWidget
{
    Q_OBJECT
public:
    LmecMainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmecMainWnd();
    void initLineEdit();

protected:
    bool event(QEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    int m_i0c8;                     /* +0xc8 set to -1, never read */
    unsigned short m_s0cc;          /* +0xcc set to 0, never read */
    LmecListWnd *m_pListWnd;        /* +0xd0 */
    NMInputWidget *m_pInput;        /* +0xd4 */
    NMMainfunWidget *m_pMainfun;    /* +0xd8 */
};

extern unsigned short Lmec_g_inputmethod;
extern QString Lmec_opiepath;

#endif
