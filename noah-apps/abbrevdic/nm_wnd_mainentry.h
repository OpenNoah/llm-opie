/*
 * nm_wnd_mainentry.h: NM_WND_MainEntry, abbrevdic's start window: the input
 * line (typing opens the word list) and the four picture buttons word book,
 * history, settings and about.
 *
 * Reconstructed from the vendor binary (228 bytes); member names are ours.
 */
#ifndef NM_WND_MAINENTRY_H
#define NM_WND_MAINENTRY_H

#include "abstractwnd.h"
#include "nmcommondefs.h"

class NMInputWidget;
class NMMainfunWidget;

/* The input method chosen last, kept from window to window (0: none yet). */
extern unsigned short g_usDefaultInputMethod;

class NM_WND_MainEntry : public AbstractWnd
{
    Q_OBJECT
public:
    NM_WND_MainEntry(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~NM_WND_MainEntry();
    virtual T_WndFlag Flag() const;

protected:
    virtual int InitConstructData();
    virtual int FreeConstructData();
    virtual int InitActivateData();
    virtual int FreeActivateData();
    virtual void ProcParameter(const BaseParameter &p);
    bool event(QEvent *e);

private:
    void showFollowList();

public slots:
    void procMainEntryClicked(E_MainfunFlag flag);
    void ChangeInputText(const QString &text);

private:
    NMInputWidget *m_pInput;            /* +0xd4 */
    NMMainfunWidget *m_pMainfun;        /* +0xd8 */
    bool m_bClearing;                   /* +0xdc InitActivateData() empties the input line */
    T_WndFlag m_flag;                   /* +0xe0 */
};

#endif
