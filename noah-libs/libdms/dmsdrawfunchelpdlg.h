#ifndef DMSDRAWFUNCHELPDLG_H
#define DMSDRAWFUNCHELPDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qstring.h>

class QTextBrowser;
class QWidget;

class DMSDrawFuncHelpDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSDrawFuncHelpDlg(QString, QWidget *, const char *, int);
    virtual ~DMSDrawFuncHelpDlg();
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    void displayhelp();
    void gethome();
    void displaycommint();
    int FindFunction(char *);

public:
    QTextBrowser *          m_212;
    QString                 m_216;
    int                     m_220[25];    // not seen in use
    int                     m_320;
    QString                 m_324;
    QString                 m_328;
    bool                    m_332;
    QString                 m_336;
};

#endif
