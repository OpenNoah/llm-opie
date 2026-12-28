// NK2QInfoWindow: the registrations that were deleted, to be written down.

#ifndef NK2QINFOWINDOW_H
#define NK2QINFOWINDOW_H

#include <nmqdialog.h>
#include "askpublic.h"

class NK2QInfoWindow : public NMQDialog
{
    Q_OBJECT
public:
    NK2QInfoWindow(const char *text, QWidget *parent = 0, const char *name = 0);
};

#endif
