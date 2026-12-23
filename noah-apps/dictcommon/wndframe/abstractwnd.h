/*
 * abstractwnd.h: AbstractWnd, the base of eedic's and abbrevdic's windows. WndController
 * creates one window per T_WndFlag and switches between them with
 * SetParameter(), Activate() and Unactivate(); a window that opens another
 * one keeps a copy of its parameter to come back to.
 *
 * Reconstructed from the vendor binary (212 bytes); member names are ours.
 */
#ifndef ABSTRACTWND_H
#define ABSTRACTWND_H

#include <qlist.h>
#include <nmqwidget.h>
#include "wndglobal.h"
#include "baseparameter.h"

class AbstractWnd : public NMQWidget
{
    Q_OBJECT
public:
    AbstractWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    virtual ~AbstractWnd();

    virtual T_WndFlag Flag() const = 0;
    virtual int SetParameter(const BaseParameter *p);
    virtual int Activate();
    virtual int Unactivate();
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

protected:
    /* The four steps of a window's life; the constructors and destructors
       call their own class's version. */
    virtual int InitConstructData();
    virtual int FreeConstructData();
    virtual int InitActivateData();
    virtual int FreeActivateData();
    virtual void ProcParameter(const BaseParameter &p);
public:
    virtual void BackupCurrntParameter();       /* sic */

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

    BaseParameter *m_pParam;            /* +0xc8 */
    QList<BaseParameter> *m_pBackup;    /* +0xcc */
    bool m_bNewParam;                   /* +0xd0 SetParameter() came after the last Activate() */
};

#endif
