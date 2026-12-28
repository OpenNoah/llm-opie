#ifndef MKDESKTOP_H
#define MKDESKTOP_H

#include <qobject.h>
#include "ideproj.h"

// Writes the desktop entry of a package and its icon
class MkDesktop : public QObject
{
public:
    MkDesktop( IdeProj proj );
    QString getDeskTopFile();
    QString iconFile();

private:
    void createIcon();

    QString m_file;
    QString m_icon;     // file name without ".png"; empty: the usual icon
    IdeProj m_proj;
};

#endif
