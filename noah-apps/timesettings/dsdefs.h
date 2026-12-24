// Shared by the calendar views; from libDateSetup.
#ifndef DSDEFS_H
#define DSDEFS_H

#include <iostream>
#include <stdlib.h>
#include <qstring.h>
#include "dstypes.h"

// RE: vendor quirk: one copy in every file that includes this
static QString I18N_DIR = QString( getenv( "OPIEDIR" ) ) + "/i18n/";
static QString I18N_NAME = "libDateSetup_";

#endif
