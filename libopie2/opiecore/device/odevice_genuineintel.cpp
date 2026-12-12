/*
                             This file is part of the Opie Project
                             Copyright (C) 2002,2003,2004 The Opie Team <opie-devel@handhelds.org>
              =.
            .=l.
           .>+-=
 _;:,     .>    :=|.         This program is free software; you can
.> <`_,   >  .   <=          redistribute it and/or  modify it under
:`=1 )Y*s>-.--   :           the terms of the GNU Library General Public
.="- .-=="i,     .._         License as published by the Free Software
 - .   .-<_>     .<>         Foundation; either version 2 of the License,
     ._= =}       :          or (at your option) any later version.
    .%`+i>       _;_.
    .i_,=:_.      -<s.       This program is distributed in the hope that
     +  .  -:.       =       it will be useful,  but WITHOUT ANY WARRANTY;
    : ..    .:,     . . .    without even the implied warranty of
    =_        +     =;=|`    MERCHANTABILITY or FITNESS FOR A
  _.=:.       :    :=>`:     PARTICULAR PURPOSE. See the GNU
..}^=.=       =       ;      Library General Public License for more
++=   -.     .`     .:       details.
 :     =  ...= . :.=-
 -.   .:....=;==+<;          You should have received a copy of the GNU
  -_. . .   )=.  =           Library General Public License along with
    --        :-=`           this library; see the file COPYING.LIB.
                             If not, write to the Free Software Foundation,
                             Inc., 59 Temple Place - Suite 330,
                             Boston, MA 02111-1307, USA.
*/

#include "odevice_genuineintel.h"

/* QT */
#include <qapplication.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qwindowsystem_qws.h>

/* OPIE */
#include <qpe/config.h>
#include <qpe/resource.h>
#include <qpe/sound.h>
#include <qpe/qcopenvelope_qws.h>
#include <opie2/okeyfilter.h>

#ifndef QT_NO_SOUND
#include <linux/soundcard.h>
#endif

/* vendor add: NP1000 display control needs raw POSIX io */
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

/* NP1000 vendor-kernel /dev/fb ioctls - numbers recovered from vendor
 * libopiecore2.so.1.9.3 (no public header defines them):
 *   0x4688/0x4689: brightness pair (both called with the 0-100 level;
 *                  0x4689 first, return value of 0x4688 decides)
 *   0x468A:        backlight off/blank (called with 0)
 *   0x468B:        contrast (0-255)
 *   0x468C:        brightness (0-255) */
#define NP1000_IOC_SET_BRIGHTNESS   0x4689
#define NP1000_IOC_SET_BRIGHTNESS2  0x4688
#define NP1000_IOC_BLANK            0x468A
#define NP1000_IOC_SET_CONTRAST     0x468B
#define NP1000_IOC_SET_BR255        0x468C

using namespace Opie::Core;
using namespace Opie::Core::Internal;

/* vendor mod: NP1000 button map - upstream iPAQ-style F1-F6 table replaced
 * by the two physical NP1000 keys (raw hardware keycodes, not Qt::Key):
 * 0x1033 -> qcop "QPE/Application/dc" raise(), 0x1055 ("FastPlay") ->
 * "QPE/Application/qpe" raise(). Held actions unused (0/0). Table size 56 B
 * (vendor) vs 168 B (upstream) - matches the +112 sz-diff. */
struct gi_button genuineintel_buttons [] = {
    { 
    (Qt::Key) 0x1033, QT_TRANSLATE_NOOP("Button", "Mail Button"),
    "devicebuttons/ipaq_home",
    "QPE/Application/dc", "raise()",
    0, 0 },
    { 
    (Qt::Key) 0x1055, QT_TRANSLATE_NOOP("Button", "FastPlay Button"),
    "devicebuttons/ipaq_record",
    "QPE/Application/qpe", "raise()",
    0, 0 },
};

void GenuineIntel::init(const QString& model)
{
    d->m_vendorstr = "Intel";
    d->m_vendor = Vendor_GenuineIntel;

    QStringList SL = QStringList::split( " ", model );

    d->m_model = Model_GenuineIntel;
    d->m_rotation = Rot0;
}

void GenuineIntel::initButtons()
{
    if ( d->m_buttons )
        return;

    if ( isQWS( ) ) {
        addPreHandler(this);
    }

    d->m_buttons = new QValueList <ODeviceButton>;

    for ( uint i = 0; i < ( sizeof( genuineintel_buttons ) / sizeof( gi_button )); i++ ) {
        gi_button *ib = genuineintel_buttons + i;
        ODeviceButton b;

        b. setKeycode ( ib->code );
        b. setUserText ( QObject::tr ( "Button", ib->utext ));
        b. setPixmap ( Resource::loadPixmap ( ib->pix ));
        b. setFactoryPresetPressedAction ( OQCopMessage ( makeChannel ( ib->fpressedservice ), ib->fpressedaction ));
        b. setFactoryPresetHeldAction ( OQCopMessage ( makeChannel ( ib->fheldservice ), ib->fheldaction ));

        d->m_buttons->append ( b );
    }
    reloadButtonMapping();
}

QValueList <OLed> GenuineIntel::ledList() const
{
    QValueList <OLed> vl;
    return vl; //none
}

QValueList <OLedState> GenuineIntel::ledStateList ( OLed ) const
{
    QValueList <OLedState> vl;
    return vl; //  none
}

OLedState GenuineIntel::ledState ( OLed ) const
{
    return Led_Off;
}

bool GenuineIntel::setLedState ( OLed , OLedState )
{
    return false;
}


bool GenuineIntel::filter ( int /*unicode*/, int , int , bool , bool )
{
    return false;
}

/* vendor mod: NP1000 sounds route through the (empty) buzzer hook -
 * vendor playAlarmSound is a 6-insn vtable-call wrapper (24 B vs upstream
 * 392 B Sound-based body). Tones: alarm=7, key=6, touch=5. */
void GenuineIntel::playAlarmSound()
{
    buzzer( 7 );
}

void GenuineIntel::playTouchSound()
{
    buzzer( 5 );
}

void GenuineIntel::playKeySound()
{
    buzzer( 6 );
}

/* vendor add: NP1000 buzzer - empty on np1501 (no buzzer hardware hook);
 * virtual because the vendor vtable carries it (slot 38). */
void GenuineIntel::buzzer( int )
{
}

/* vendor mod: real NP1000 backlight control - clamp 0-100, open /dev/fb,
 * brightness!=0 -> ioctl(0x4689,b) then ioctl(0x4688,b) (2nd return decides);
 * brightness==0 -> ioctl(0x468A,0) (blank). Vendor body 280 B vs upstream
 * 8-B stub (the -272 sz-diff). */
bool GenuineIntel::setDisplayBrightness ( int b )
{
    if ( b > 100 ) b = 100;
    if ( b < 0 ) b = 0;
    int fd = open( "/dev/fb", O_RDWR );
    if ( fd < 0 ) return false;
    int ret;
    if ( b )
    {
        ioctl( fd, NP1000_IOC_SET_BRIGHTNESS, b );
        ret = ioctl( fd, NP1000_IOC_SET_BRIGHTNESS2, b );
    }
    else
    {
        ret = ioctl( fd, NP1000_IOC_BLANK, 0 );
    }
    close( fd );
    return ret == 0;
}

/* vendor add: raw NP1000 brightness/contrast (0-255) via /dev/fb ioctls.
 * Returns int (codegen: open-fail returns fd, success tail-calls close -
 * replica-verified; NOT the bool shape). Called from vendor qpe. */
int GenuineIntel::setNp1000Brightness( int b )
{
    if ( b > 255 ) b = 255;
    if ( b < 0 ) b = 0;
    int fd = open( "/dev/fb", O_RDWR );
    if ( fd < 0 ) return fd;
    ioctl( fd, NP1000_IOC_SET_BR255, b );
    return close( fd );
}

int GenuineIntel::setNp1000Contrast( int c )
{
    if ( c > 255 ) c = 255;
    if ( c < 0 ) c = 0;
    int fd = open( "/dev/fb", O_RDWR );
    if ( fd < 0 ) return fd;
    ioctl( fd, NP1000_IOC_SET_CONTRAST, c );
    return close( fd );
}

int GenuineIntel::displayBrightnessResolution() const
{
    return 1; // perhaps to avoid division by zero
}


bool GenuineIntel::hasLightSensor() const
{
    return false;
}

int GenuineIntel::readLightSensor()
{
    return 0;
}

int GenuineIntel::lightSensorResolution() const
{
    return 1; // see above
}
