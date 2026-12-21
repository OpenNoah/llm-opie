/*
 * hydcdmainwnd.h: HYDCDMainWnd, the start window of 汉英大辞典 (cedict): the
 * input line and the picture menu (new words, history, settings, about).
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 216); names are ours.
 */
#ifndef HYDCDMAINWND_H
#define HYDCDMAINWND_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"

class HYDCDListWnd;

class HYDCDMainWnd : public NMQWidget
{
    Q_OBJECT
public:
    HYDCDMainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~HYDCDMainWnd();

protected:
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void closeEvent(QCloseEvent *e);
    void inputChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    NMInputWidget *m_pInput;        /* +0xc8 */
    NMMainfunWidget *m_pMainfun;    /* +0xcc */
    HYDCDListWnd *m_pListWnd;       /* +0xd0 */
    int m_unused0d4;                /* +0xd4 */
};

extern unsigned short g_HYDCD_inputmethod;

#endif
