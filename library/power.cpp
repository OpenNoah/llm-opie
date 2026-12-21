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

#include "power.h"

#if defined(QT_QWS_SL5XXX) || defined(QT_QWS_RAMSES)
#include "custom.h"
#endif

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#ifdef QT_QWS_IPAQ_NO_APM
#include <linux/h3600_ts.h>
#endif

PowerStatusManager *PowerStatusManager::powerManager = 0;
PowerStatus *PowerStatusManager::ps = 0;

static bool haveProcApm = false;

PowerStatusManager::PowerStatusManager()
{
    powerManager = this;
    ps = new PowerStatus;
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0xe8e28, 0x6c): the
       fopen("/proc/apm","r") probe is REMOVED — the device has no /proc/apm;
       power state comes from the NP1000 battery interface
       (getNp1000BattryPower / getStatus rewrite). The vendor ctor stores
       haveProcApm = FALSE explicitly (sb zero into the .bss byte). */
    haveProcApm = FALSE;
}

const PowerStatus &PowerStatusManager::readStatus()
{
    if ( !powerManager )
	(void)new PowerStatusManager;

    powerManager->getStatus();

    return *ps;
}

/*!
  \internal
  noahmobile NP1000 extension (vendor): battery status via the Ingenic
  /dev/jz-pw character device. ioctl 2 returns the raw voltage reading,
  ioctl 3 the charge state. The charge state is debounced: five
  consecutive "charging" (1) readings are required before it is
  reported. Sets `power` and returns the voltage (4200 when the device
  cannot be opened, with power=1).
*/
int getNp1000BattryPower(int& power)
{
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0xe8958, 0x11c — this
       function is a vendor addition, not vanilla): the driver reports the
       charge state THROUGH THE POINTER ARG (ioctl(fd,3,&charging) return
       value DISCARDED; the logic branches on charging, not on the ioctl
       result). volts/charging are zeroed BEFORE the open() call (decls up
       front). strikes is a static int in .bss (vendor places it directly
       AFTER the getStatus history array; this function is defined before
       getProcApmStatus so that gcc emits it, and lays out the statics, in
       the vendor's order).
       charging==0 → strikes=0,power=0; strikes<5: charging!=1 → power=0,
       charging==1 → strikes++ then power=(strikes==5)?charging:0.
       strikes==5 → power=charging (vendor disassembly
       0xe8a18-0xe8a50 — the tree had compared strikes with 0 here, which
       reported AC only on the transition read; corrected 2026-12-15, a
       behaviour fix over size). */
    int volts = 0;
    int charging = 0;
    int fd = open("/dev/jz-pw", O_RDONLY);
    if (fd < 0) {
        power = 1;
        return 4200;
    }
    ioctl(fd, 2, &volts);
    ioctl(fd, 3, &charging);
    static int strikes = 0;
    /* np1000 vendor (audit 2026-12-15, getNp1000BattryPower in libqpe @0xe8a18-0xe8a50):
       five consecutive reads with charging == 1 are needed; strikes then stays at 5 and
       power = charging (also for charging values other than 1) until a read with
       charging == 0 resets it. Shape (2026-12-21, now identical; the old +20 bytes
       were the same logic written as nested branches): the increment and the reset
       feed one strikes == 5 test. */
    if (charging == 0)
        strikes = 0;
    else if (strikes < 5 && charging == 1)
        strikes++;
    if (strikes == 5)
        power = charging;
    else
        power = 0;
    close(fd);
    return volts;
}

// Standard /proc/apm reader
bool PowerStatusManager::getProcApmStatus( int &ac, int &bs, int &bf, int &pc, int &sec )
{
    bool ok = false;

    ac = 0xff;
    bs = 0xff;
    bf = 0xff;
    pc = -1;
    sec = -1;

    FILE *f = fopen("/proc/apm", "r");
    if ( f ) {
	//I 1.13 1.2 0x02 0x00 0xff 0xff 49% 147 sec
	char u;
	fscanf(f, "%*[^ ] %*d.%*d 0x%*x 0x%x 0x%x 0x%x %d%% %i %c",
		&ac, &bs, &bf, &pc, &sec, &u);
	fclose(f);
	switch ( u ) {
	    case 'm': sec *= 60;
	    case 's': break; // ok
	    default: sec = -1; // unknown
	}

	// extract data
	switch ( bs ) {
	    case 0x00:
		ps->bs = PowerStatus::High;
		break;
	    case 0x01:
		ps->bs = PowerStatus::Low;
		break;
	    case 0x7f:
		ps->bs = PowerStatus::VeryLow;
		break;
	    case 0x02:
		ps->bs = PowerStatus::Critical;
		break;
	    case 0x03:
		ps->bs = PowerStatus::Charging;
		break;
	    case 0x04:
	    case 0xff: // 0xff is Unknown but we map to NotPresent
	    default:
		ps->bs = PowerStatus::NotPresent;
		break;
	}

	switch ( ac ) {
	    case 0x00:
		ps->ac = PowerStatus::Offline;
		break;
	    case 0x01:
		ps->ac = PowerStatus::Online;
		break;
	    case 0x02:
		ps->ac = PowerStatus::Backup;
		break;
	}

	if ( pc > 100 ) pc = 100;
	if ( pc < 0 ) pc = 0;

	ps->percentRemain = pc;
	ps->secsRemain = sec;

	ok = true;
    }

    return ok;
}

/* np1501 vendor battery state globals (decoded from libqpe.so.1.5.0
   getStatus @0xe8a74, size 0x3b4). idx lives in .data initialized to -1
   ("history not primed"); hist in .bss. */
static int np1501_battIdx = -1;
static int np1501_battHist[16];

static int np1501_cmpInt( const void *a, const void *b )
{
    return *(const int *)a - *(const int *)b;
}

/* np1501 vendor rewrite (the /proc/apm probe path is dead: the vendor
   ctor never sets haveProcApm). Algorithm decoded from the binary:
   - five debounced /dev/jz-pw voltage readings (getNp1000BattryPower),
     sorted; the middle three are averaged (sum3/3)
   - USB insertion is detected by reading the first token of
     /proc/jz/udc: "INSERT" → ac=Online, otherwise ac=Offline. When the
     file cannot be opened, the stale ps->ac is kept and only re-checked
     when it says Online.
   - power==1 (the /dev/jz-pw open failed inside the LAST
     getNp1000BattryPower call) together with ac Online → AC mode:
     bs=Np1000Ac(0x40), pct=100, and the history is reset (idx=-1).
   - otherwise a 16-entry history of the current avg is maintained
     (idx cycles 0..15; the -1 "priming" state fills the whole history
     with avg and pins slots 11..15 to {3500,4000,3500,4000,3500}).
     The reported (bs,pct) come from a trimmed mean: history[1..15]
     copied next to a 0 sentinel, sorted, and the mean of the ten
     middle entries (sorted indices 4..13) divided by ten, mapped:
       >=4001 → (High,90)  >=3900 → (High,80)  >=3750 → (Low,50)
       >=3600 → (VeryLow,20)  >=3520 → (Critical,10)  <3520 → (NotPresent,3)
     (the final else (NotPresent,0) is emitted by gcc but unreachable). */
/* (2026-12-21) not instruction-identical: the vendor duplicates the percent tail
   (divide-by-3 constant, -1/1 stores); paths were checked one by one against the vendor
   disassembly. emu.py (16 random seeds): 0 mismatching (coverage 87 %); the same run with
   pct 3 -> 4 in the last branch: 16 of 16 mismatching (negative control). */
void PowerStatusManager::getStatus()
{
    int power = 0;
    int volts[5];
    char token[32];
    int window[16];
    int i, bs, pct, sum3, avg3, sum10, avg10;
    bool checkPower;
    FILE *f;

    memset( window, 0, sizeof( window ) );
    for ( i = 0; i < 5; i++ )
	volts[i] = getNp1000BattryPower( power );
    qsort( volts, 5, sizeof( int ), np1501_cmpInt );
    sum3 = volts[1] + volts[2] + volts[3];

    f = fopen( "/proc/jz/udc", "r" );
    if ( f ) {
	fscanf( f, "%s", token );
	fclose( f );
	if ( strstr( token, "INSERT" ) ) {
	    ps->ac = PowerStatus::Online;
	    checkPower = TRUE;
	} else {
	    ps->ac = PowerStatus::Offline;
	    checkPower = FALSE;
	}
    } else {
	checkPower = ( ps->ac == PowerStatus::Online );
    }

    if ( checkPower && power == 1 ) {
	np1501_battIdx = -1;
	bs = PowerStatus::Np1000Ac;
	pct = 100;
    } else {
	avg3 = sum3 / 3;
	if ( np1501_battIdx == -1 ) {
	    for ( i = 0; i < 16; i++ )
		np1501_battHist[i] = avg3;
	    np1501_battHist[11] = 3500;
	    np1501_battHist[12] = 4000;
	    np1501_battHist[13] = 3500;
	    np1501_battHist[14] = 4000;
	    np1501_battHist[15] = 3500;
	    np1501_battIdx = 0;
	} else if ( (unsigned)np1501_battIdx >= 16 ) {
	    np1501_battIdx = 0;
	}
	np1501_battHist[np1501_battIdx] = avg3;
	np1501_battIdx++;

	for ( i = 0; i < 15; i++ )
	    window[i+1] = np1501_battHist[i+1];
	qsort( window, 16, sizeof( int ), np1501_cmpInt );
	sum10 = 0;
	for ( i = 4; i < 14; i++ )
	    sum10 += window[i];
	avg10 = sum10 / 10;

	if ( avg10 >= 4001 )      { bs = PowerStatus::High;       pct = 90; }
	else if ( avg10 >= 3900 && avg10 < 4001 ) { bs = PowerStatus::High;       pct = 80; }
	else if ( avg10 >= 3750 && avg10 < 3900 ) { bs = PowerStatus::Low;        pct = 50; }
	else if ( avg10 >= 3600 && avg10 < 3750 ) { bs = PowerStatus::VeryLow;    pct = 20; }
	else if ( avg10 >= 3520 && avg10 < 3600 ) { bs = PowerStatus::Critical;   pct = 10; }
	else if ( avg10 <  3520 ) { bs = PowerStatus::NotPresent; pct = 3;  }
	else                      { bs = PowerStatus::NotPresent; pct = 0;  }
    }

    ps->bs = (PowerStatus::BatteryStatus)bs;
    ps->percentRemain = pct;
    ps->secsRemain = -1;
    ps->percentAccurate = FALSE;
}

