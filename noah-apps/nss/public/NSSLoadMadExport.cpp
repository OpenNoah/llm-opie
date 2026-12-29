#include <dlfcn.h>
#include <qtimer.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSLoadMadExport.h"
#include "NSSPublic.h"

int     NSSPLayMp3::refcount = 0;
void   *NSSPLayMp3::sohandle = 0;
bool    NSSPLayMp3::initMp3Ok = false;
QTimer *NSSPLayMp3::m_chechTimer = 0;
int     NSSPLayMp3::state = NSSPLayMp3::STOPPED;

NSSPLayMp3::NSSPLayMp3()
{
    if ( !m_chechTimer ) {
        m_chechTimer = new QTimer();
        connect( m_chechTimer, SIGNAL( timeout() ), this, SLOT( playover() ) );
    }
    if ( !sohandle ) {
        sohandle = dlopen( "libmadplayer.so", RTLD_LAZY );
        if ( !sohandle ) {
            NSSLOG( 50, ( "open so file: %s failed;error :%s", "libmadplayer.so", dlerror() ) )
            return;
        }
        int ( *init )() = ( int ( * )() )dlsym( sohandle, "InitMp3" );
        if ( !init ) {
            NSSLOG( 59, ( "get function: %s failed;error :%s", "InitMp3", dlerror() ) )
            return;
        }
        initMp3Ok = init();
    }
}

NSSPLayMp3::~NSSPLayMp3()
{
}

void NSSPLayMp3::addRef()
{
    refcount++;
}

void NSSPLayMp3::removeRef()
{
    if ( refcount > 0 ) {
        refcount--;
        if ( refcount == 0 ) {
            if ( m_chechTimer )
                delete m_chechTimer;
            m_chechTimer = 0;
            if ( sohandle ) {
                if ( !isOnIdle() )
                    stopmp3();
                destorymp3();
                dlclose( sohandle );
                sohandle = 0;
                initMp3Ok = false;
                state = STOPPED;
            }
        }
    }
}

void NSSPLayMp3::stopmp3()
{
    if ( sohandle && initMp3Ok ) {
        int ( *stop )() = ( int ( * )() )dlsym( sohandle, "StopMp3" );
        if ( !stop ) {
            NSSLOG( 117, ( "get function: %s failed;error :%s", "StopMp3", dlerror() ) )
            return;
        }
        if ( stop() ) {
            printf( "----------------stop  mp3  -------------------\n" );
            state = STOPPED;
        }
    }
}

void NSSPLayMp3::destorymp3()
{
    if ( sohandle && initMp3Ok ) {
        int ( *destroy )() = ( int ( * )() )dlsym( sohandle, "DestroyMp3" );
        if ( !destroy ) {
            NSSLOG( 138, ( "get function: %s failed;error :%s", "DestroyMp3", dlerror() ) )
            return;
        }
        if ( destroy() ) {
            printf( "----------------destroy  mp3 -------------------\n" );
            state = DESTROYED;
        }
    }
}

bool NSSPLayMp3::isOnIdle()
{
    if ( !sohandle )
        return true;
    int ( *idle )() = ( int ( * )() )dlsym( sohandle, "IsMp3OnIdle" );
    if ( !idle ) {
        NSSLOG( 153, ( "get function: %s failed;error :%s", "IsMp3OnIdle", dlerror() ) )
        return true;
    }
    return idle();
}

// Another recording is stopped.
void NSSPLayMp3::playmp3( const QString &file, int times )
{
    if ( sohandle && initMp3Ok ) {
        if ( !isOnIdle() ) {
            stopmp3();
            emit otherplay();
        }
        int ( *play )( const char *, int ) = ( int ( * )( const char *, int ) )dlsym( sohandle, "repeatPlaymp3" );
        if ( !play ) {
            NSSLOG( 181, ( "get function: %s failed;error :%s", "repeatPlaymp3", dlerror() ) )
            return;
        }
        if ( play( NOAH_PATH_C( file.latin1() ), times ) == 0 ) {
            printf( "----------------play mp3 :%s -------------------\n", file.latin1() );
            state = PLAYING;
            m_chechTimer->start( 1000, true );
        }
    }
}

void NSSPLayMp3::pausemp3()
{
    if ( sohandle && initMp3Ok ) {
        if ( !isOnIdle() ) {
            int ( *pause )() = ( int ( * )() )dlsym( sohandle, "PauseMp3Play" );
            if ( !pause ) {
                NSSLOG( 200, ( "get function: %s failed;error :%s", "PauseMp3Play", dlerror() ) )
                return;
            }
            if ( pause() ) {
                printf( "----------------pause  mp3  -------------------\n" );
                state = PAUSED;
            }
        }
    }
}

void NSSPLayMp3::continuemp3()
{
    if ( sohandle && initMp3Ok ) {
        if ( !isOnIdle() ) {
            int ( *cont )() = ( int ( * )() )dlsym( sohandle, "ContinueMp3Play" );
            if ( !cont ) {
                NSSLOG( 218, ( "get function: %s failed;error :%s", "ContinueMp3Play", dlerror() ) )
                return;
            }
            if ( cont() ) {
                printf( "----------------continue over  mp3  -------------------\n" );
                state = PLAYING;
            }
        }
    }
}

// Looks ten times a second whether the recording is over.
void NSSPLayMp3::playover()
{
    if ( isOnIdle() && initMp3Ok ) {
        emit mp3playover();
        printf( "----------------play over  mp3  -------------------\n" );
        state = STOPPED;
    }
    else
        m_chechTimer->start( 100, true );
}

// RE: nothing calls the rest of the file.
void *NSSLoadMadExport::m_handle = 0;
bool  NSSLoadMadExport::m_ok = false;

bool NSSLoadMadExport::openMadExportHandle()
{
    if ( !m_handle ) {
        m_handle = dlopen( "libmadplayer.so", RTLD_LAZY );
        if ( !m_handle ) {
            NSSLOG( 247, ( "open so file: %s failed;error :%s", "libmadplayer.so", dlerror() ) )
            return false;
        }
        m_ok = InitMp3();
    }
    return m_ok;
}

bool NSSLoadMadExport::InitMp3()
{
    if ( !m_handle )
        return false;
    int ( *init )() = ( int ( * )() )dlsym( m_handle, "InitMp3" );
    if ( !init ) {
        NSSLOG( 265, ( "get function: %s failed;error :%s", "InitMp3", dlerror() ) )
        return false;
    }
    return init();
}

int NSSLoadMadExport::StopMp3()
{
    if ( !openMadExportHandle() )
        return 2;
    int ( *stop )() = ( int ( * )() )dlsym( m_handle, "StopMp3" );
    if ( !stop ) {
        NSSLOG( 281, ( "get function: %s failed;error :%s", "StopMp3", dlerror() ) )
        return 2;
    }
    return stop();
}

int NSSLoadMadExport::IsMp3OnIdle()
{
    if ( !openMadExportHandle() )
        return 2;
    int ( *idle )() = ( int ( * )() )dlsym( m_handle, "IsMp3OnIdle" );
    if ( !idle ) {
        NSSLOG( 297, ( "get function: %s failed;error :%s", "IsMp3OnIdle", dlerror() ) )
        return 2;
    }
    return idle();
}

int NSSLoadMadExport::repeatPlaymp3( const char *file, int times )
{
    if ( !openMadExportHandle() )
        return 2;
    int ( *play )( const char *, int ) = ( int ( * )( const char *, int ) )dlsym( m_handle, "repeatPlaymp3" );
    if ( !play ) {
        NSSLOG( 313, ( "get function: %s failed;error :%s", "repeatPlaymp3", dlerror() ) )
        return 2;
    }
    return play( file, times );
}

int NSSLoadMadExport::DestroyMp3()
{
    int ret = 2;
    if ( m_handle ) {
        StopMp3();
        int ( *destroy )() = ( int ( * )() )dlsym( m_handle, "DestroyMp3" );
        if ( !destroy ) {
            ret = 0;
            NSSLOG( 331, ( "get function: %s failed;error :%s", "DestroyMp3", dlerror() ) )
        }
        else
            ret = destroy();
        dlclose( m_handle );
        m_handle = 0;
        m_ok = false;
    }
    return ret;
}

int NSSLoadMadExport::PauseMp3Play()
{
    if ( !openMadExportHandle() )
        return 0;
    int ( *pause )() = ( int ( * )() )dlsym( m_handle, "PauseMp3Play" );
    if ( !pause ) {
        NSSLOG( 352, ( "get function: %s failed;error :%s", "PauseMp3Play", dlerror() ) )
        return 0;
    }
    return pause();
}

int NSSLoadMadExport::ContinueMp3Play()
{
    if ( !openMadExportHandle() )
        return 0;
    int ( *cont )() = ( int ( * )() )dlsym( m_handle, "ContinueMp3Play" );
    if ( !cont ) {
        NSSLOG( 367, ( "get function: %s failed;error :%s", "ContinueMp3Play", dlerror() ) )
        return 0;
    }
    return cont();
}
