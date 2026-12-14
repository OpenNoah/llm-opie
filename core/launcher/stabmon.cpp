/**********************************************************************
** Copyright (C) 2000-2002 Trolltech AS.  All rights reserved.
**
** This file is part of the Qtopia Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/


#include "stabmon.h"

#ifdef QWS
#include <qtopia/qcopenvelope_qws.h>
#endif

#include <qfile.h>

#include <sys/stat.h>
#if defined(Q_OS_LINUX) || defined(_OS_LINUX_)
#include <unistd.h>
#endif
#include <stdlib.h>
// np1000 vendor (add77 RE): the udc-detect block needs these:
#include <stdio.h>    // fopen/fscanf/fclose
#include <string.h>   // strstr

SysFileMonitor::SysFileMonitor(QObject* parent) :
    QObject(parent)
{
    startTimer(2000);
}

const char * stab0 = "/var/run/stab";
const char * stab1 = "/var/state/pcmcia/stab";
const char * stab2 = "/var/lib/pcmcia/stab";

// np1000 vendor (add77 RE): the udc-detect state — the vendor BSS words
// @0x4d38c4-0x4d38cc (the mtabSize static below is @0x4d38c0). The state
// byte is WRITE-ONLY in the vendor: set 1 on INSERT / 0 on removal, read
// by NOTHING in qpe (both stores are sb — vendor quirk, reproduced).
// The counters rate-limit the system()+broadcast pair: each branch
// resets the OPPOSITE counter, a branch fires only while its own counter
// < 2, and system() success DOUBLE-increments it — so at most ~2
// broadcasts per state, re-armed by the next state transition. Names
// unrecoverable (vendor stripped).
static unsigned char s_udiskState;
static int s_udiskRemoveCount;
static int s_udiskInsertCount;

void SysFileMonitor::timerEvent(QTimerEvent*)
{
    // np1000 vendor (add77 RE, @0x4412e0, 1524B vs upstream 1236B): the
    // upstream stab[] stat loop (the three /var/.../stab paths + the
    // "stabChanged()" envelope) is REPLACED by /proc/jz/mmc USB-disk
    // detection. The stab0/stab1/stab2 globals SURVIVE in the vendor
    // .data @0x4d1f10-0x4d1f18 (direct string pointers, NO relocs — the
    // tab[] local static is GONE and nothing references the three
    // globals: dead data the linker kept); the strings survive, "stab-
    // Changed" does NOT exist in the vendor.
    //
    // The udc block: fopen("/proc/jz/mmc", "r") — NOT /proc/jz/udc (that
    // is BatteryMeter's node, a different file!); char buf[30] ZERO-init'd
    // (7 sw + 1 sh — the sh sits in the fscanf delay slot); fscanf("%s")
    // return UNCHECKED; fclose; strstr "INSERT". INSERT → remove-counter
    // = 0, then if insert-counter < 2 { insert-counter++; if
    // (system("/sbin/detect_udisk.sh") == 0) insert-counter++;
    // QCopEnvelope("QPE/Card", "sd_device_changed()") — EMPTY payload, the
    // dtor sends }, state = 1. Removal mirrors it (counters swapped,
    // state = 0). Both branches share the same command + envelope strings.
    FILE *f = fopen( "/proc/jz/mmc", "r" );
    if ( f ) {
        char buf[30] = { 0 };
        fscanf( f, "%s", buf );
        fclose( f );
        if ( strstr( buf, "INSERT" ) ) {
            s_udiskRemoveCount = 0;
            if ( s_udiskInsertCount < 2 ) {
                s_udiskInsertCount++;
                if ( system( "/sbin/detect_udisk.sh" ) == 0 )
                    s_udiskInsertCount++;
#ifndef QT_NO_COP
                QCopEnvelope( "QPE/Card", "sd_device_changed()" );
#endif
            }
            s_udiskState = 1;
        } else {
            s_udiskInsertCount = 0;
            if ( s_udiskRemoveCount < 2 ) {
                s_udiskRemoveCount++;
                if ( system( "/sbin/detect_udisk.sh" ) == 0 )
                    s_udiskRemoveCount++;
#ifndef QT_NO_COP
                QCopEnvelope( "QPE/Card", "sd_device_changed()" );
#endif
            }
            s_udiskState = 0;
        }
    }

    // st_size is no use, it's 0 for /proc/mounts too. Read it all.
    // (add77: the upstream #else branch — kept VERBATIM by the vendor;
    //  the mtabSize static = vendor BSS @0x4d38c0, the "mtabChanged()"
    //  envelope on "QPE/Card" @0x48aa30.)
    static int mtabSize = 0;
    QFile f2( "/proc/mounts" );
    if ( f2.open(IO_ReadOnly) ) {
#if 0
	// readAll does not work correctly on sequential devices (as eg. /proc files)
	QByteArray ba = f2.readAll();
	if ( (int)ba.size() != mtabSize ) {
	    mtabSize = (int)ba.size();
#ifndef QT_NO_COP
	    QCopEnvelope("QPE/Card", "mtabChanged()" );
#endif
	}
#else
	QString s;
	while( !f2.atEnd() ) {
	    QString tmp;
	    f2.readLine( tmp, 1024 );
	    s += tmp;
	}
	if ( (int)s.length() != mtabSize ) {
	    mtabSize = (int)s.length();
#ifndef QT_NO_COP
	    QCopEnvelope("QPE/Card", "mtabChanged()" );
#endif
	}
#endif
    }
}

