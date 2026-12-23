/*
 * cinputwnd.h: CInputWnd, the main window of a dictionary of multinational:
 * the input line and the four main functions (new words, history, settings,
 * about). Typing opens the word list.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 248); names are ours unless noted.
 */
#ifndef CINPUTWND_H
#define CINPUTWND_H

#include "cbasewnd.h"
#include "nmcommondefs.h"

class CVersionWnd;
class CWordListWnd;
class NMInputWidget;
class NMMainfunWidget;
class SetupDialog;

/* The input methods of the dictionary's language, for CInputWnd and
   CWordListWnd (the vendor's names, exported). */
extern unsigned short usGroup;      /* mask of the methods offered */
extern unsigned short usDefVal;     /* the method selected at first */

typedef int INT32;

class CInputWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CInputWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CInputWnd();

public slots:
    void AfreshWindow();
    void procMainEntryClicked(E_MainfunFlag flag);
    void procFunKey(int key);
    void OnEdtInputChange(const QString &text);
    void initLineedit();
    /* Opens the data file path; language: MulDictID. */
    virtual void show(QString path, INT32 language, QString caption);
    virtual void close();

protected slots:
    void keyReleaseEvent(QKeyEvent *e);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    int m_unused;                   /* +0xd0 never used (vendor) */
    NMInputWidget *m_pInput;        /* +0xd4 */
    NMMainfunWidget *m_pMainfun;    /* +0xd8 */
    CWordListWnd *m_pWordList;      /* +0xdc */
    CVersionWnd *m_pVersion;        /* +0xe0 */
    SetupDialog *m_pSetup;          /* +0xe4 */
    QString m_picDir;               /* +0xe8 */
    QString m_caption;              /* +0xec */
    int m_language;                 /* +0xf0 MulDictID */
    bool m_bEnter;                  /* +0xf4 OnEdtInputChange was called by Enter */
};

#endif
