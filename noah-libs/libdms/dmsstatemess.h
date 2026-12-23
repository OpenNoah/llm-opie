#ifndef DMSSTATEMESS_H
#define DMSSTATEMESS_H

#include "nmqdialog.h"
#include <qstring.h>

class QWidget;

class DMSStateMess : public NMQDialog
{
    Q_OBJECT
public:
    DMSStateMess(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStateMess();
    static void setExplain(QString);
};

#endif
