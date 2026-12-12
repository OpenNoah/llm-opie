/*
                             This file is part of the Opie Project
                             Copyright (C) The Opie Team <opie-devel@handhelds.org>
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

#ifndef ODEVICE_GENUINEINTEL
#define ODEVICE_GENUINEINTEL

#include "odevice.h"

/* QT */
#include <qwindowsystem_qws.h>

namespace Opie {
namespace Core {
namespace Internal {

class GenuineIntel : public ODevice, public QWSServer::KeyboardFilter
{

  protected:
    virtual void init(const QString&);
    virtual void initButtons();

  public:
    virtual bool setDisplayBrightness( int b );
    virtual int displayBrightnessResolution() const;

    virtual void playAlarmSound();
    virtual void playKeySound();
    virtual void playTouchSound();
    /* vendor add: NP1000 buzzer hook (virtual - vendor vtable slot 38,
     * body empty on np1501). play*Sound forward to buzzer(7/6/5). */
    virtual void buzzer( int snd );

    /* vendor add: NP1000 raw display control via /dev/fb ioctls
     * (0x468C brightness / 0x468B contrast, 0-255). Called from the
     * vendor qpe (ServerApplication::reloadNp1000_light). */
    int setNp1000Brightness( int b );
    int setNp1000Contrast( int c );

    virtual QValueList <OLed> ledList() const;
    virtual QValueList <OLedState> ledStateList( OLed led ) const;
    virtual OLedState ledState( OLed led ) const;
    virtual bool setLedState( OLed led, OLedState st );

    virtual bool hasLightSensor() const;
    virtual int readLightSensor();
    virtual int lightSensorResolution() const;
  protected:
    virtual bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );

};

struct gi_button {
    Qt::Key code;
    char *utext;
    char *pix;
    char *fpressedservice;
    char *fpressedaction;
    char *fheldservice;
    char *fheldaction;
};

}
}
}

#endif
