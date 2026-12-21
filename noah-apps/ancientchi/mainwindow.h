/*
 * mainwindow.h: GCMainWindow, the start window of 古汉语词典 (ancientchi):
 * the input line and the four main functions (new words, history,
 * settings, about). Typing opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 224); names are ours.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "gcglobal.h"

class GCWordList;
class GCDictInfo;
class SetupDialog;

class GCMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    GCMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GCMainWindow();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procTextChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    GCWordList *m_pWordList;        /* +0xc8 */
    GCDictInfo *m_pDictInfo;        /* +0xcc */
    SetupDialog *m_pSetup;          /* +0xd0 */
    NMInputWidget *m_pInput;        /* +0xd4 */
    NMMainfunWidget *m_pMainfun;    /* +0xd8 */
    QObject *m_pUnused;             /* +0xdc deleted by the destructor, never set (vendor) */
};

#endif
