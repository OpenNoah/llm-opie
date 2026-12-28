#ifndef MSINFOPAD_H
#define MSINFOPAD_H

#include "nmqdialog.h"

class QTextBrowser;

class MSInfoPad : public NMQDialog
{
public:
    MSInfoPad(QWidget *parent = 0, const char *name = 0);
    ~MSInfoPad();
    void setSize(int, int);
    void setText(QString);

    QTextBrowser *m_pView;
};

#endif
