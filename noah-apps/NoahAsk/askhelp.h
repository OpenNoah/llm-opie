// AskHelp: a window with a help text (RE: nothing opens it any more).

#ifndef ASKHELP_H
#define ASKHELP_H

#include <iostream>

#include <nmqdialog.h>

class QTextBrowser;

class AskHelp : public NMQDialog
{
    Q_OBJECT
public:
    AskHelp(QWidget *parent = 0, char *name = 0);
    ~AskHelp();

    void setText(const QString &text);
    static void help(const QString &text, const QString &title, QWidget *parent, char *name);

private:
    QTextBrowser *m_browser;
};

#endif
