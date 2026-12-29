#include <fstream>
#include <qpe/noahrootfs.h>
#include "ideglobal.h"
#include "mkctrl.h"
// RE: the vendor's package text names a member of its staff with a mail address. It is not in this source;
// vendorkeys.h takes it from the firmware (empty without it).
#include "vendorkeys.h"

using namespace std;

QString MkCtrl::getCtrlFile( IdeProj proj )
{
    QString file = proj.getPath() + "/control";
    ofstream out( NOAH_PATH_C(GBK->fromUnicode( file )) );
    if ( out.fail() )
        return QString::null;
    out << "Package: " << GBK->fromUnicode( proj.getName() ) << "\n";
    out << "Priority: " << "optional" << "\n";
    out << "Version: " << GBK->fromUnicode( proj.getVersion() ) << "\n";
    out << "Architecture: " << "all" << "\n";
    out << "Maintainer: " << IDE_MAINTAINER << "\n";
    out << "Source: " << "www.noahedu.com" << "\n";
    out << "Section: " << "noah" << "\n";
    out << "Depends: " << "\n";
    out << "Description: " << "user application" << "\n";
    out.close();
    return file;
}
