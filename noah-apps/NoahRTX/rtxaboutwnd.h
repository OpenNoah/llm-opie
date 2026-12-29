// The version of the program
#ifndef RTXABOUTWND_H
#define RTXABOUTWND_H

#include "nk2dialog.h"

class RTXAboutWnd : public NK2Dialog
{
    Q_OBJECT
public:
    RTXAboutWnd(QWidget *parent = 0, const char *name = 0);

private slots:
    void procOpenHome();
};

#endif
