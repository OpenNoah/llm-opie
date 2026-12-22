/*
 * mainwindow.h: LmddMainWindow, the start window of 朗文当代 (lmdd_dict):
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
#include "lmddglobal.h"

class LmddWordList;

class LmddMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    LmddMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~LmddMainWindow();

protected:
    bool event(QEvent *e);

public slots:
    void closeEvent(QCloseEvent *e);   /* a slot in the vendor's meta object */
    void procTextChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    NMInputWidget *m_pInput;        /* +0xc8 */
    NMMainfunWidget *m_pMainfun;    /* +0xcc */
    LmddWordList *m_pWordList;      /* +0xd0 deleted before the next one is made */
};

#endif
