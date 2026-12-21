/*
 * mainwindow.h: NTMainWindow, the start window of 新科技词典 (newtech):
 * the input line and the four main functions (new words, history,
 * settings, about). Typing opens the word list, English->Chinese or
 * Chinese->English by the first character.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "ntglobal.h"

class NTWordList;
class NTDictInfo;

class NTMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    NTMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NTMainWindow();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procTextChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    NTWordList *m_pWordList;        /* +0xc8 */
    NTDictInfo *m_pDictInfo;        /* +0xcc */
    QWidget *m_pUnused;             /* +0xd0 never used (vendor) */
    NMInputWidget *m_pInput;        /* +0xd4 */
    NMMainfunWidget *m_pMainfun;    /* +0xd8 */
};

#endif
