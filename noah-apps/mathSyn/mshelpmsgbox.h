#ifndef MSHELPMSGBOX_H
#define MSHELPMSGBOX_H

#include "nmqdialog.h"
#include <qstring.h>

class QTextBrowser;
class QTextView;
class QWidget;

class MSHelpMsgBox : public NMQDialog
{
    Q_OBJECT
public:
    MSHelpMsgBox(QWidget *parent = 0, const char *name = 0);
    ~MSHelpMsgBox();
    void setPromptContent(int);

public:
    QTextView *m_pView;
    QTextBrowser *m_pBrowser;
    QString m_strText;
};

#endif
