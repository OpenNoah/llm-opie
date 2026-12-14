
#include "screensaver.h"

#include <qpe/config.h>
#include <qpe/network.h>

#include <opie2/odevice.h>
#include <opie2/odebug.h>

// np1000 vendor (add58): save()'s np1000 tails — the ServerApplication
// usb-dialog gates (this==qApp), AppLauncher::me()->isRunning chains,
// the NMQShutDown auto-powerdown dialog, the /dev/dsp probe.
#include "serverapp.h"
#include "applauncher.h"
#include "nmqshutdown.h"
// save()'s usb-dialog gates static_cast the member dialog pointers to
// QWidget* — the complete types (serverapp.cpp:41/44 pattern).
#include "nm/nmmessagedialog.h"
#include "nmqusbmsgbox.h"
#include <fcntl.h>
#include <unistd.h>

// np1000 vendor (add46/add58): the desktop-sound flag — defined in
// launcher.cpp; the /dev/dsp probe below reads it.
extern char B_IS_SXC_DESKTOP_SOUND_OPENG;

// np1000 vendor (add58): the /dev/dsp probe — vendor local FUN @0x46f26c:
// open("/dev/dsp", O_WRONLY); if it fails, the desktop-sound flag decides
// (blocked while the flag is OFF); otherwise close and report available.
// save()'s np1000 tails act when this returns false.
static bool np1000_dspBlocked()
{
    int fd = ::open( "/dev/dsp", O_WRONLY );
    if ( fd < 0 )
        return !B_IS_SXC_DESKTOP_SOUND_OPENG;
    ::close( fd );
    return false;
}


using namespace Opie::Core;



OpieScreenSaver::OpieScreenSaver ( )
        : QObject ( 0, "screensaver" ), QWSScreenSaver ( )
{
    m_disable_suspend = 100;
    m_enable_dim = false;
    m_enable_lightoff = false;
    m_enable_suspend = false;
    m_onlylcdoff = false;

    m_enable_dim_ac = false;
    m_enable_lightoff_ac = false;
    m_enable_suspend_ac = false;
    m_onlylcdoff_ac = false;

    m_use_light_sensor = false;
    m_backlight_sensor = -1;
    ::memset ( m_sensordata, 0xff, LS_Count * sizeof( m_sensordata [0] ));

    m_lcd_status = true;

    m_backlight_normal = -1;
    m_backlight_current = -1;
    m_backlight_forcedoff = false;

    m_on_ac = false;

    m_level = -1;

    // np1000 vendor (add58): vendor ctor stores m_level=-1 (sw s1,100)
    // then m_np1000ShutDown=0 (sw zero,104 @0x46fdd4)
    m_np1000ShutDown = 0;

    // Make sure the LCD is in fact on, (if opie was killed while the LCD is off it would still be off)
    ODevice::inst ( )-> setDisplayStatus ( true );
    setBacklight ( -1 );
}


/**
 * Stops the screen saver
 */
void OpieScreenSaver::restore()
{
    m_level = -1;

    if ( !m_lcd_status ) {    // We must have turned it off
        ODevice::inst ( ) -> setDisplayStatus ( true );
        m_lcd_status = true;
    }

    setBacklightInternal ( -1 );

    // np1000 vendor (add58): the auto-powerdown dialog — hide it when
    // it is showing (the vendor's visible gate = widget_state bit 2 —
    // the powerChange idiom), then delete + clear (vendor codegen
    // @0x46f4a4: the hide is a VIRTUAL slot-40 call — NMQShutDown::hide
    // overrides QWidget::hide; the delete's null-check is the reload +
    // beqz the vendor shows).
    if ( m_np1000ShutDown && m_np1000ShutDown->testWState( 4 ) ) {
        m_np1000ShutDown->hide();
        delete m_np1000ShutDown;
        m_np1000ShutDown = 0;
    }
}


/**
 * Starts the screen saver
 *
 * @param level what level of screen saving should happen (0=lowest non-off, 1=off,
 * 2=suspend whole machine)
 * @returns true on success
 */
bool OpieScreenSaver::save( int level )
{
    m_level = level;

    // np1000 vendor (add58 RE): the vendor REWROTE save() — upstream's
    // case-0/case-1 dim/lightoff logic is GONE; only case 2 keeps the
    // upstream shape. Vendor structure (decomp @0x470410, 1963 lines):
    // level==1 first, then else { level==2, else-if level==0 }. The two
    // ~50-deep isRunning chains are the bulk. Member layout CONFIRMED
    // via setIntervals (0x2c=(dim>0), 0x2d=(lightoff>0), 0x2e=(suspend
    // >0), 0x2f=LcdOffOnly) — the tree's header order == the vendor's.
    if ( level == 1 ) {
        if ( !m_enable_dim )
            return true;

        // the auto-powerdown dialog of a previous pass — delete it
        if ( m_np1000ShutDown ) {
            delete m_np1000ShutDown;
            m_np1000ShutDown = 0;
        }

        // the vendor's idle-detection chain: if ANY of these ~50 apps
        // is running, skip everything (the vendor's flag: every level
        // sets it on a hit; the innermost assigns isRunning directly —
        // the compiler's boolean-identity fold of the same if/else).
        AppLauncher* al = AppLauncher::me();
        bool anyRunning = false;
        if ( !al->isRunning( "cinema" ) ) {
            if ( !al->isRunning( "recorder" ) ) {
                if ( !al->isRunning( "nflash" ) ) {
                    if ( !al->isRunning( "flash" ) ) {
                        if ( !al->isRunning( "NEClassical" ) ) {
                            if ( !al->isRunning( "Studysync_Word" ) ) {
                                if ( !al->isRunning( "Studysync_Assist" ) ) {
                                    if ( !al->isRunning( "Studysync_Text" ) ) {
                                        if ( !al->isRunning( "Studysync_Integ" ) ) {
                                            if ( !al->isRunning( "Studysync_Other" ) ) {
                                                if ( !al->isRunning( "Examaid_Eng" ) ) {
                                                    if ( !al->isRunning( "Examaid_Chi" ) ) {
                                                        if ( !al->isRunning( "Examaid_Math" ) ) {
                                                            if ( !al->isRunning( "Examaid_Phy" ) ) {
                                                                if ( !al->isRunning( "Examaid_Chy" ) ) {
                                                                    if ( !al->isRunning( "Examaid_Pol" ) ) {
                                                                        if ( !al->isRunning( "Examaid_Bio" ) ) {
                                                                            if ( !al->isRunning( "Examaid_His" ) ) {
                                                                                if ( !al->isRunning( "Examaid_Geo" ) ) {
                                                                                    if ( !al->isRunning( "Examaid_Other" ) ) {
                                                                                        if ( !al->isRunning( "Videoteach_Eng" ) ) {
                                                                                            if ( !al->isRunning( "Videoteach_Chi" ) ) {
                                                                                                if ( !al->isRunning( "Videoteach_Math" ) ) {
                                                                                                    if ( !al->isRunning( "Videoteach_Phy" ) ) {
                                                                                                        if ( !al->isRunning( "Videoteach_Chy" ) ) {
                                                                                                            if ( !al->isRunning( "Videoteach_Pol" ) ) {
                                                                                                                if ( !al->isRunning( "Videoteach_Bio" ) ) {
                                                                                                                    if ( !al->isRunning( "Videoteach_His" ) ) {
                                                                                                                        if ( !al->isRunning( "Videoteach_Geo" ) ) {
                                                                                                                            if ( !al->isRunning( "Videoteach_Other" ) ) {
                                                                                                                                if ( !al->isRunning( "Testroom_Eng" ) ) {
                                                                                                                                    if ( !al->isRunning( "Testroom_Chi" ) ) {
                                                                                                                                        if ( !al->isRunning( "Testroom_Math" ) ) {
                                                                                                                                            if ( !al->isRunning( "Testroom_Phy" ) ) {
                                                                                                                                                if ( !al->isRunning( "Testroom_Chy" ) ) {
                                                                                                                                                    if ( !al->isRunning( "Testroom_Pol" ) ) {
                                                                                                                                                        if ( !al->isRunning( "Testroom_Bio" ) ) {
                                                                                                                                                            if ( !al->isRunning( "Testroom_His" ) ) {
                                                                                                                                                                if ( !al->isRunning( "Testroom_Geo" ) ) {
                                                                                                                                                                    if ( !al->isRunning( "Testroom_Other" ) ) {
                                                                                                                                                                        if ( !al->isRunning( "tshow" ) ) {
                                                                                                                                                                            if ( !al->isRunning( "seehear" ) ) {
                                                                                                                                                                                if ( !al->isRunning( "conversation" ) ) {
                                                                                                                                                                                    if ( !al->isRunning( "vainteract" ) ) {
                                                                                                                                                                                        if ( !al->isRunning( "neplayer" ) ) {
                                                                                                                                                                                            if ( !al->isRunning( "ebook" ) ) {
                                                                                                                                                                                                if ( !al->isRunning( "dc" ) ) {
                                                                                                                                                                                                    if ( !al->isRunning( "dv" ) ) {
                                                                                                                                                                                                        if ( !al->isRunning( "rmanager" ) ) {
                                                                                                                                                                                                            if ( !al->isRunning( "engspirit" ) ) {
                                                                                                                                                                                                                anyRunning = false;
                                                                                                                                                                                                            }
                                                                                                                                                                                                            else
                                                                                                                                                                                                                anyRunning = true;
                                                                                                                                                                                                        }
                                                                                                                                                                                                        else
                                                                                                                                                                                                            anyRunning = true;
                                                                                                                                                                                                    }
                                                                                                                                                                                                    else
                                                                                                                                                                                                        anyRunning = true;
                                                                                                                                                                                                }
                                                                                                                                                                                                else
                                                                                                                                                                                                    anyRunning = true;
                                                                                                                                                                                            }
                                                                                                                                                                                            else
                                                                                                                                                                                                anyRunning = true;
                                                                                                                                                                                        }
                                                                                                                                                                                        else
                                                                                                                                                                                            anyRunning = true;
                                                                                                                                                                                    }
                                                                                                                                                                                    else
                                                                                                                                                                                        anyRunning = true;
                                                                                                                                                                                }
                                                                                                                                                                                else
                                                                                                                                                                                    anyRunning = true;
                                                                                                                                                                            }
                                                                                                                                                                            else
                                                                                                                                                                                anyRunning = true;
                                                                                                                                                                        }
                                                                                                                                                                        else
                                                                                                                                                                            anyRunning = true;
                                                                                                                                                                    }
                                                                                                                                                                    else
                                                                                                                                                                        anyRunning = true;
                                                                                                                                                                }
                                                                                                                                                                else
                                                                                                                                                                    anyRunning = true;
                                                                                                                                                            }
                                                                                                                                                            else
                                                                                                                                                                anyRunning = true;
                                                                                                                                                        }
                                                                                                                                                        else
                                                                                                                                                            anyRunning = true;
                                                                                                                                                    }
                                                                                                                                                    else
                                                                                                                                                        anyRunning = true;
                                                                                                                                                }
                                                                                                                                                else
                                                                                                                                                    anyRunning = true;
                                                                                                                                            }
                                                                                                                                            else
                                                                                                                                                anyRunning = true;
                                                                                                                                        }
                                                                                                                                        else
                                                                                                                                            anyRunning = true;
                                                                                                                                    }
                                                                                                                                    else
                                                                                                                                        anyRunning = true;
                                                                                                                                }
                                                                                                                                else
                                                                                                                                    anyRunning = true;
                                                                                                                            }
                                                                                                                            else
                                                                                                                                anyRunning = true;
                                                                                                                        }
                                                                                                                        else
                                                                                                                            anyRunning = true;
                                                                                                                    }
                                                                                                                    else
                                                                                                                        anyRunning = true;
                                                                                                                }
                                                                                                                else
                                                                                                                    anyRunning = true;
                                                                                                            }
                                                                                                            else
                                                                                                                anyRunning = true;
                                                                                                        }
                                                                                                        else
                                                                                                            anyRunning = true;
                                                                                                    }
                                                                                                    else
                                                                                                        anyRunning = true;
                                                                                                }
                                                                                                else
                                                                                                    anyRunning = true;
                                                                                            }
                                                                                            else
                                                                                                anyRunning = true;
                                                                                        }
                                                                                        else
                                                                                            anyRunning = true;
                                                                                    }
                                                                                    else
                                                                                        anyRunning = true;
                                                                                }
                                                                                else
                                                                                    anyRunning = true;
                                                                            }
                                                                            else
                                                                                anyRunning = true;
                                                                        }
                                                                        else
                                                                            anyRunning = true;
                                                                    }
                                                                    else
                                                                        anyRunning = true;
                                                                }
                                                                else
                                                                    anyRunning = true;
                                                            }
                                                            else
                                                                anyRunning = true;
                                                        }
                                                        else
                                                            anyRunning = true;
                                                    }
                                                    else
                                                        anyRunning = true;
                                                }
                                                else
                                                    anyRunning = true;
                                            }
                                            else
                                                anyRunning = true;
                                        }
                                        else
                                            anyRunning = true;
                                    }
                                    else
                                        anyRunning = true;
                                }
                                else
                                    anyRunning = true;
                            }
                            else
                                anyRunning = true;
                        }
                        else
                            anyRunning = true;
                    }
                    else
                        anyRunning = true;
                }
                else
                    anyRunning = true;
            }
            else
                anyRunning = true;
        }
        else
            anyRunning = true;

        if ( anyRunning )
            return true;

        // the usb-dialog gates — qApp IS the ServerApplication
        // (this==qApp; m_usbMsgBox@0x68 / m_usbDlg1@0x64, the
        // widget_state bit-2 visible test — the powerChange idiom)
        ServerApplication* sa = static_cast<ServerApplication*>( qApp );
        QWidget* w1 = static_cast<QWidget*>( sa->m_usbMsgBox );
        if ( w1 && w1->testWState( 4 ) )
            return true;
        QWidget* w2 = static_cast<QWidget*>( sa->m_usbDlg1 );
        if ( w2 && w2->testWState( 4 ) )
            return true;

        if ( !np1000_dspBlocked() ) {
            setBacklightInternal( -1 );   // back to normal brightness
            m_np1000ShutDown = new NMQShutDown( 0, "auto-powerdown", 0 );
            m_np1000ShutDown->showFullScreen();
        }
        return true;
    }
    else if ( level == 2 ) {
        // == upstream case 2 (verified identical to the vendor: the
        // suspend-enable gate, the LcdOffOnly path, the F34 key event;
        // the vendor reorders m_disable_suspend<3 as an early return —
        // same truth table)
        if (( m_on_ac && !m_enable_suspend_ac ) ||
                ( !m_on_ac && !m_enable_suspend )) {
            return true;
        }

        if (( m_on_ac && m_onlylcdoff_ac ) ||
                ( !m_on_ac && m_onlylcdoff )) {
            ODevice::inst ( ) -> setDisplayStatus ( false );
            m_lcd_status = false;
            return true;
        }

        // We're going to suspend the whole machine

        if (( m_disable_suspend > 2 ) && !Network::networkOnline ( )) {
            // TODO: why is this key F34 hard coded?  -- schurig
            // Does this now only work an devices with a ODevice::filter?
            QWSServer::sendKeyEvent( 0xffff, Qt::Key_F34, FALSE, TRUE, FALSE );
            return true;
        }
    }
    else if ( level == 0 ) {
        // the vendor gates case 0 on m_enable_lightoff (@0x2d) and case
        // 1 on m_enable_dim (@0x2c) — the reverse of the upstream
        // semantics; reproduced exactly.
        if ( m_enable_lightoff ) {
            AppLauncher* al = AppLauncher::me();
            bool anyRunning = false;
            if ( !al->isRunning( "cinema" ) ) {
                if ( !al->isRunning( "NEClassical" ) ) {
                    if ( !al->isRunning( "Studysync_Word" ) ) {
                        if ( !al->isRunning( "Studysync_Assist" ) ) {
                            if ( !al->isRunning( "Studysync_Text" ) ) {
                                if ( !al->isRunning( "Studysync_Integ" ) ) {
                                    if ( !al->isRunning( "Studysync_Other" ) ) {
                                        if ( !al->isRunning( "Examaid_Eng" ) ) {
                                            if ( !al->isRunning( "Examaid_Chi" ) ) {
                                                if ( !al->isRunning( "Examaid_Math" ) ) {
                                                    if ( !al->isRunning( "Examaid_Phy" ) ) {
                                                        if ( !al->isRunning( "Examaid_Chy" ) ) {
                                                            if ( !al->isRunning( "Examaid_Pol" ) ) {
                                                                if ( !al->isRunning( "Examaid_Bio" ) ) {
                                                                    if ( !al->isRunning( "Examaid_His" ) ) {
                                                                        if ( !al->isRunning( "Examaid_Geo" ) ) {
                                                                            if ( !al->isRunning( "Examaid_Other" ) ) {
                                                                                if ( !al->isRunning( "Videoteach_Eng" ) ) {
                                                                                    if ( !al->isRunning( "Videoteach_Chi" ) ) {
                                                                                        if ( !al->isRunning( "Videoteach_Math" ) ) {
                                                                                            if ( !al->isRunning( "Videoteach_Phy" ) ) {
                                                                                                if ( !al->isRunning( "Videoteach_Chy" ) ) {
                                                                                                    if ( !al->isRunning( "Videoteach_Pol" ) ) {
                                                                                                        if ( !al->isRunning( "Videoteach_Bio" ) ) {
                                                                                                            if ( !al->isRunning( "Videoteach_His" ) ) {
                                                                                                                if ( !al->isRunning( "Videoteach_Geo" ) ) {
                                                                                                                    if ( !al->isRunning( "Videoteach_Other" ) ) {
                                                                                                                        if ( !al->isRunning( "Testroom_Eng" ) ) {
                                                                                                                            if ( !al->isRunning( "Testroom_Chi" ) ) {
                                                                                                                                if ( !al->isRunning( "Testroom_Math" ) ) {
                                                                                                                                    if ( !al->isRunning( "Testroom_Phy" ) ) {
                                                                                                                                        if ( !al->isRunning( "Testroom_Chy" ) ) {
                                                                                                                                            if ( !al->isRunning( "Testroom_Pol" ) ) {
                                                                                                                                                if ( !al->isRunning( "Testroom_Bio" ) ) {
                                                                                                                                                    if ( !al->isRunning( "Testroom_His" ) ) {
                                                                                                                                                        if ( !al->isRunning( "Testroom_Geo" ) ) {
                                                                                                                                                            if ( !al->isRunning( "Testroom_Other" ) ) {
                                                                                                                                                                if ( !al->isRunning( "vainteract" ) ) {
                                                                                                                                                                    if ( !al->isRunning( "nflash" ) ) {
                                                                                                                                                                        if ( !al->isRunning( "flash" ) ) {
                                                                                                                                                                            if ( !al->isRunning( "neplayer" ) ) {
                                                                                                                                                                                if ( !al->isRunning( "tshow" ) ) {
                                                                                                                                                                                    if ( !al->isRunning( "seehear" ) ) {
                                                                                                                                                                                        if ( !al->isRunning( "conversation" ) ) {
                                                                                                                                                                                            if ( !al->isRunning( "recorder" ) ) {
                                                                                                                                                                                                if ( !al->isRunning( "ebook" ) ) {
                                                                                                                                                                                                    if ( !al->isRunning( "photo" ) ) {
                                                                                                                                                                                                        if ( !al->isRunning( "dc" ) ) {
                                                                                                                                                                                                            if ( !al->isRunning( "dv" ) ) {
                                                                                                                                                                                                                if ( !al->isRunning( "engspirit" ) ) {
                                                                                                                                                                                                                    anyRunning = false;
                                                                                                                                                                                                                }
                                                                                                                                                                                                                else
                                                                                                                                                                                                                    anyRunning = true;
                                                                                                                                                                                                            }
                                                                                                                                                                                                            else
                                                                                                                                                                                                                anyRunning = true;
                                                                                                                                                                                                        }
                                                                                                                                                                                                        else
                                                                                                                                                                                                            anyRunning = true;
                                                                                                                                                                                                    }
                                                                                                                                                                                                    else
                                                                                                                                                                                                        anyRunning = true;
                                                                                                                                                                                                }
                                                                                                                                                                                                else
                                                                                                                                                                                                    anyRunning = true;
                                                                                                                                                                                            }
                                                                                                                                                                                            else
                                                                                                                                                                                                anyRunning = true;
                                                                                                                                                                                        }
                                                                                                                                                                                        else
                                                                                                                                                                                            anyRunning = true;
                                                                                                                                                                                    }
                                                                                                                                                                                    else
                                                                                                                                                                                        anyRunning = true;
                                                                                                                                                                                }
                                                                                                                                                                                else
                                                                                                                                                                                    anyRunning = true;
                                                                                                                                                                            }
                                                                                                                                                                            else
                                                                                                                                                                                anyRunning = true;
                                                                                                                                                                        }
                                                                                                                                                                        else
                                                                                                                                                                            anyRunning = true;
                                                                                                                                                                    }
                                                                                                                                                                    else
                                                                                                                                                                        anyRunning = true;
                                                                                                                                                                }
                                                                                                                                                                else
                                                                                                                                                                    anyRunning = true;
                                                                                                                                                            }
                                                                                                                                                            else
                                                                                                                                                                anyRunning = true;
                                                                                                                                                        }
                                                                                                                                                        else
                                                                                                                                                            anyRunning = true;
                                                                                                                                                    }
                                                                                                                                                    else
                                                                                                                                                        anyRunning = true;
                                                                                                                                                }
                                                                                                                                                else
                                                                                                                                                    anyRunning = true;
                                                                                                                                            }
                                                                                                                                            else
                                                                                                                                                anyRunning = true;
                                                                                                                                        }
                                                                                                                                        else
                                                                                                                                            anyRunning = true;
                                                                                                                                    }
                                                                                                                                    else
                                                                                                                                        anyRunning = true;
                                                                                                                                }
                                                                                                                                else
                                                                                                                                    anyRunning = true;
                                                                                                                            }
                                                                                                                            else
                                                                                                                                anyRunning = true;
                                                                                                                        }
                                                                                                                        else
                                                                                                                            anyRunning = true;
                                                                                                                    }
                                                                                                                    else
                                                                                                                        anyRunning = true;
                                                                                                                }
                                                                                                                else
                                                                                                                    anyRunning = true;
                                                                                                            }
                                                                                                            else
                                                                                                                anyRunning = true;
                                                                                                        }
                                                                                                        else
                                                                                                            anyRunning = true;
                                                                                                    }
                                                                                                    else
                                                                                                        anyRunning = true;
                                                                                                }
                                                                                                else
                                                                                                    anyRunning = true;
                                                                                            }
                                                                                            else
                                                                                                anyRunning = true;
                                                                                        }
                                                                                        else
                                                                                            anyRunning = true;
                                                                                    }
                                                                                    else
                                                                                        anyRunning = true;
                                                                                }
                                                                                else
                                                                                    anyRunning = true;
                                                                            }
                                                                            else
                                                                                anyRunning = true;
                                                                        }
                                                                        else
                                                                            anyRunning = true;
                                                                    }
                                                                    else
                                                                        anyRunning = true;
                                                                }
                                                                else
                                                                    anyRunning = true;
                                                            }
                                                            else
                                                                anyRunning = true;
                                                        }
                                                        else
                                                            anyRunning = true;
                                                    }
                                                    else
                                                        anyRunning = true;
                                                }
                                                else
                                                    anyRunning = true;
                                            }
                                            else
                                                anyRunning = true;
                                        }
                                        else
                                            anyRunning = true;
                                    }
                                    else
                                        anyRunning = true;
                                }
                                else
                                    anyRunning = true;
                            }
                            else
                                anyRunning = true;
                        }
                        else
                            anyRunning = true;
                    }
                    else
                        anyRunning = true;
                }
                else
                    anyRunning = true;
            }
            else
                anyRunning = true;

            if ( anyRunning )
                return true;

            // the usb-dialog gates — qApp IS the ServerApplication
            // (this==qApp; m_usbMsgBox@0x68 / m_usbDlg1@0x64, the
            // widget_state bit-2 visible test — the powerChange idiom)
            ServerApplication* sa = static_cast<ServerApplication*>( qApp );
            QWidget* w1 = static_cast<QWidget*>( sa->m_usbMsgBox );
            if ( w1 && w1->testWState( 4 ) )
                return true;
            QWidget* w2 = static_cast<QWidget*>( sa->m_usbDlg1 );
            if ( w2 && w2->testWState( 4 ) )
                return true;

            if ( !np1000_dspBlocked() ) {
                setBacklightInternal( 0 );
                return true;
            }
        }
        return true;
    }
    return false;
}


/**
 * Set intervals in seconds for automatic dimming, light off and suspend
 *
 * This function also sets the member variables m_m_enable_dim[_ac],
 * m_enable_lightoff[_ac], m_enable_suspend[_ac], m_onlylcdoff[_ac]
 *
 * @param dim      time in seconds to dim, -1 to read value from config file,
 *                 0 to disable
 * @param lightoff time in seconds to turn LCD backlight off, -1 to
 *                 read value from config file, 0 to disable
 * @param suspend  time in seconds to do an APM suspend, -1 to
 *                 read value from config file, 0 to disable
 */
void OpieScreenSaver::setIntervals ( int dim, int lightoff, int suspend )
{
    // np1000 vendor (add59 RE, vendor @0x46ff14): the vendor REWROTE
    // setIntervals:
    //   - FLAT writes to m_enable_dim/lightoff/suspend + m_onlylcdoff
    //     (0x2c-0x2f) — NO AC-variant writes at all (m_enable_*_ac /
    //     m_onlylcdoff_ac stay false from the ctor forever);
    //   - config defaults are flat 600/150/0 (upstream: AC-dependent
    //     60:30 / 120:20 / 0:60);
    //   - the intervals array is {lightoff, dim} SWAPPED and 0-
    //     terminated at v[2] — the suspend term is GONE — and the call
    //     is the 2-ARG overload with eventBlockLevel 0 (upstream:
    //     1-arg = -1). The callee scans the 0-terminated list
    //     (qwindowsystem_qws.cpp:3283: while (*t++) n++ ... memcpy).
    Config config ( "apm" );
    config. setGroup ( m_on_ac ? "AC" : "Battery" );

    if ( dim < 0 )
        dim = config. readNumEntry ( "Dim", 600 );
    if ( lightoff < 0 )
        lightoff = config. readNumEntry ( "LightOff", 150 );
    if ( suspend < 0 )
        suspend = config. readNumEntry ( "Suspend", 0 );

    m_enable_dim = ( dim > 0 );
    m_enable_lightoff = ( lightoff > 0 );
    m_enable_suspend = ( suspend > 0 );
    m_onlylcdoff = config.readBoolEntry ( "LcdOffOnly", false );

    //odebug << "screen saver intervals: " << dim << " " << lightoff << " " << suspend << "" << oendl;

    int v[ 3 ];
    v [ 0 ] = QMAX( 1000 * lightoff, 100 );
    v [ 1 ] = QMAX( 1000 * dim, 100 );
    v [ 2 ] = 0;

    if ( !dim && !lightoff )
        QWSServer::setScreenSaverInterval( 0 );
    else
        QWSServer::setScreenSaverIntervals( v, 0 );
}


/**
 * Set suspend time. Will read the dim and lcd-off times from the config file.
 *
 * @param interval time in seconds to go into APM suspend, -1 to
 *                 read value from config file, 0 to disable
 */
void OpieScreenSaver::setInterval ( int interval )
{
    setIntervals ( -1, -1, interval );
}


void OpieScreenSaver::setMode ( int mode )
{
    if ( mode > m_disable_suspend )
        setInterval ( -1 );
    m_disable_suspend = mode;
}


/**
 * Set display brightness
 *
 * Get's default values for backlight, contrast and light sensor from config file.
 *
 * @param bright desired brighness (-1 to use automatic sensor data or value
 *               from config file, -2 to toggle backlight on and off, -3 to
 *               force backlight off)
 */
void OpieScreenSaver::setBacklight ( int bright )
{
    // Read from config
    Config config ( "apm" );
    config. setGroup ( m_on_ac ? "AC" : "Battery" );
    m_backlight_normal = config. readNumEntry ( "Brightness", m_on_ac ? 255 : 127 );
    int contrast = config. readNumEntry ( "Contrast", 127);
    m_use_light_sensor = config. readBoolEntry ( "LightSensor", false );

    //odebug << "setBacklight: " << bright << " (norm: " << m_backlight_normal << ") (ls: "
    //       << ( m_use_light_sensor ? 1 : 0 ) << ")" << oendl;

    killTimers ( );
    if (( bright < 0 ) && m_use_light_sensor ) {
        QStringList sl = config. readListEntry ( "LightSensorData", ';' );

        m_sensordata [LS_SensorMin] = 40;
        m_sensordata [LS_SensorMax] = 215;
        m_sensordata [LS_LightMin] = 1;
        m_sensordata [LS_LightMax] = 255;
        m_sensordata [LS_Steps] = 12;
        m_sensordata [LS_Interval] = 2000;

        for ( uint i = 0; i < LS_Count; i++ ) {
            if ( i < sl. count ( ))
                m_sensordata [i] = sl [i]. toInt ( );
        }
        if ( m_sensordata [LS_Steps] < 2 ) // sanity check to avoid SIGFPE
            m_sensordata [LS_Steps] = 2;

        timerEvent ( 0 );
        startTimer ( m_sensordata [LS_Interval] );
    }

    setBacklightInternal ( bright );
    ODevice::inst ( )-> setDisplayContrast(contrast);
}


/**
 * Internal brightness setting method
 *
 * Get's default values for backlight and light sensor from config file.
 *
 * @param bright desired brighness (-1 to use automatic sensor data or value
 *               from config file, -2 to toggle backlight on and off, -3 to
 *               force backlight off)
 */
void OpieScreenSaver::setBacklightInternal ( int bright )
{
    if ( bright == -3 ) {
        // Forced on
        m_backlight_forcedoff = false;
        bright = -1;
    }
    if ( m_backlight_forcedoff && bright != -2 )
        return ;
    if ( bright == -2 ) {
        // Toggle between off and on
        bright = m_backlight_current ? 0 : -1;
        m_backlight_forcedoff = !bright;
    }
    if ( bright == -1 )
        bright = m_use_light_sensor ? m_backlight_sensor : m_backlight_normal;

    if ( bright != m_backlight_current ) {
        ODevice::inst ( )-> setDisplayBrightness ( bright );
        m_backlight_current = bright;
    }
}


/**
 * Timer event used for automatic setting the backlight according to a light sensor
 * and to set the default brightness
 */
void OpieScreenSaver::timerEvent ( QTimerEvent * )
{
    int s = ODevice::inst ( )-> readLightSensor ( ) * 256 / ODevice::inst ( )-> lightSensorResolution ( );

    if ( s < m_sensordata [LS_SensorMin] )
        m_backlight_sensor = m_sensordata [LS_LightMax];
    else if ( s >= m_sensordata [LS_SensorMax] )
        m_backlight_sensor = m_sensordata [LS_LightMin];
    else {
        int dx = m_sensordata [LS_SensorMax] - m_sensordata [LS_SensorMin];
        int dy = m_sensordata [LS_LightMax] - m_sensordata [LS_LightMin];

        int stepno = ( s - m_sensordata [LS_SensorMin] ) * m_sensordata [LS_Steps] / dx; // dx is never 0

        m_backlight_sensor = m_sensordata [LS_LightMax] - dy * stepno / ( m_sensordata [LS_Steps] - 1 );
    }

    odebug << "f(" << s << ") = " << m_backlight_sensor << " [" << m_sensordata [LS_SensorMin]
           << " - " << m_sensordata [LS_SensorMax] << " ] -> [" << m_sensordata [LS_LightMin]
           << " - " << m_sensordata [LS_LightMax] << "] / " << m_sensordata [LS_Steps] << oendl;

    if ( m_level <= 0 )
        setBacklightInternal ( -1 );
}


/**
 * Like ODevice::setDisplayStatus(), but keep current state in m_lcd_status.
 */
void OpieScreenSaver::setDisplayState ( bool on )
{
    if ( m_lcd_status != on ) {
        ODevice::inst ( ) -> setDisplayStatus ( on );
        m_lcd_status = on;
    }
}


/**
 * Set display to default ac/battery settings when power status changed.
 */
void OpieScreenSaver::powerStatusChanged ( PowerStatus ps )
{
    // np1000 vendor (add75 RE, @0x46f100, 16B vs upstream 148B): the
    // vendor EMPTIES the body — the 16B is pure by-value-struct ABI
    // residue: this toolchain's O32 passes PowerStatus's 6 int fields
    // split across a1/a2/a3 + stack 16/20/24(sp) (the apmTimeout caller
    // is codegen-identical to the tree's, verified instruction-for-
    // instruction @0x466758/0x46ec90), and the callee reassembles the
    // register-passed fields into the contiguous area at 4(sp)..28(sp):
    // [sw a1,4(sp); sw a2,8(sp); jr ra; sw a3,12(sp)] — fields 3-5 are
    // already in place as the incoming stack args, and the stores alias
    // the caller's frame so gcc keeps them even though the empty body
    // never reads ps. The upstream acStatus-comparison + m_on_ac +
    // setInterval/setBacklight/restore flow is GONE — np1000 handles
    // power-state changes in apmTimeout's own flows (add10:
    // NMMessageDialog warnings + np1100_Shutdown auto-shutdown).
}
