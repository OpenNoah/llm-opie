/*
 * mainwindow.h: IdiomMainWindow, the start window of idiomdic (成语大辞典):
 * the input line and the four main functions (new words, history,
 * settings, about). Typing (or Enter) opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 228); names are ours.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <nmqwidget.h>
#include "nmcommonwidget.h"
#include "idiomglobal.h"

class IdiomWordList;
class CopyrightIntroduction;
class SetupDialog;

class IdiomMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    IdiomMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~IdiomMainWindow();

    void procReturnPressed();

protected:
    bool event(QEvent *e);

public slots:
    void closeEvent(QCloseEvent *e);
    void procTextChanged(const QString &text);
    void procMainEntryClicked(E_MainfunFlag flag);

private:
    SetupDialog *m_pSetup;              /* +0xc8 */
    CopyrightIntroduction *m_pAbout;    /* +0xcc */
    IdiomWordList *m_pWordList;         /* +0xd0 */
    NMMainfunWidget *m_pMainfun;        /* +0xd4 */
    NMInputWidget *m_pInput;            /* +0xd8 */
    QString m_opieDir;                  /* +0xdc $OPIEDIR, never read */
    QString m_text;                     /* +0xe0 the input handed to the list */
};

#endif
