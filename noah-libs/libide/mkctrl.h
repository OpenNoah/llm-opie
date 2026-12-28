#ifndef MKCTRL_H
#define MKCTRL_H

#include <qobject.h>
#include "ideproj.h"

// Writes the file "control" of a package
class MkCtrl : public QObject
{
public:
    static QString getCtrlFile( IdeProj proj );
};

#endif
