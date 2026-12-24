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
*/
#define QTOPIA_INTERNAL_LANGLIST
#include <stdlib.h>
#include <qgroupbox.h>	// not used here; matches gcc's declaration numbering
#include <unistd.h>
#ifndef Q_OS_MACX
#include <linux/limits.h> // needed for some toolchains (PATH_MAX)
#endif
#include <qfile.h>
#include <qqueue.h>
#ifdef Q_WS_QWS
#ifndef QT_NO_COP
#if QT_VERSION <= 231
#define private public
#define sendLocally processEvent
#include "qcopenvelope_qws.h"
#undef private
#else
#include "qcopenvelope_qws.h"
#endif
#endif
#include <qwindowsystem_qws.h>
#endif
#include <qtextstream.h>
#include <qpalette.h>
#include <qbuffer.h>
#include <qregexp.h>
#include <qdir.h>
#include <qlabel.h>
#include <qdialog.h>
#include <qdragobject.h>
#include <qtextcodec.h>
#include <qevent.h>
#include <qtooltip.h>
#include <qsignal.h>
#include <qmainwindow.h>
#include <qwidgetlist.h>
#include <qpixmapcache.h>

#if defined(Q_WS_QWS) && !defined(QT_NO_COP)
#define QTOPIA_INTERNAL_INITAPP
#include "qpeapplication.h"
#include "qpestyle.h"
#include "styleinterface.h"
#if QT_VERSION >= 0x030000
#include <qstylefactory.h>
#else
#include <qplatinumstyle.h>
#include <qwindowsstyle.h>
#include <qmotifstyle.h>
#include <qmotifplusstyle.h>
#include "lightstyle.h"

#include <qpe/qlibrary.h>
#include <qptrdict.h> // vendor NP1000 input-method dict
#endif
#include "global.h"
#include "resource.h"
#if QT_VERSION <= 230 && defined(QT_NO_CODECS)
#include "qutfcodec.h"
#endif
#include "config.h"
#include "network.h"
#ifdef QWS
#include "fontmanager.h"
#include "fontdatabase.h"
#endif

#include "alarmserver.h"
#ifdef NOAH_HOST_PORT
extern bool noah_alarm_server;  // alarmserver.cpp
#endif
#include "applnk.h"
#include "qpemenubar.h"
#include "textcodecinterface.h"
#include "imagecodecinterface.h"
#include <qtopia/qpeglobal.h>

#include <unistd.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#ifndef QT_NO_SOUND
#include <sys/soundcard.h>
#endif

#include <backend/rohfeedback.h>


static bool useBigPixmaps = 0;

class HackWidget : public QWidget
{
public:
    bool needsOk()
    { return (getWState() & WState_Reserved1 ); }

    QRect normalGeometry()
    { return topData()->normalGeometry; };
};

/* Placement (2026-12-21): defined here, before QPEApplicationData,
   rather than before the QPEApplication ctor as upstream. With the
   vendor's exappDir() fallback below, this position gives the closest
   codegen for the rest of the unit (systemMessage instruction-identical
   again; loadTextCodecs and qwsEventFilter keep a register-allocation
   difference at every position tried; notes 06). Placement changes no
   behaviour. */
#ifndef QT_NO_TRANSLATION
static void qtopia_loadTranslations( const QStringList& qms )
{
    QStringList langs = Global::languageList();

    for (QStringList::ConstIterator it = langs.begin(); it!=langs.end(); ++it) {
        QString lang = *it;

        QTranslator * trans;
        QString tfn;

        for (QStringList::ConstIterator qmit = qms.begin(); qmit!=qms.end(); ++qmit) {
            trans = new QTranslator(qApp);
            tfn = QPEApplication::qpeDir() + "i18n/" + lang + "/" + *qmit + ".qm";
            if ( trans->load( tfn ))
                qApp->installTranslator( trans );
            else {
                /* np1501 vendor (decoded from libqpe.so.1.5.0 @0x91f5c,
                   0xecc; static, so not in the exported-function sweeps):
                   when the qpeDir() file does not load, the same
                   translator is tried with the extension-application
                   directory, exappDir() + "i18n/<lang>/<name>.qm", and only
                   deleted when that fails too. */
                tfn = QPEApplication::exappDir() + "i18n/" + lang + "/" + *qmit + ".qm";
                if ( trans->load( tfn ))
                    qApp->installTranslator( trans );
                else
                    delete trans;
            }
        }
    }
}

#endif

class QPEApplicationData
{
public:
    QPEApplicationData ( ) :
          presstimer( 0 ), presswidget( 0 ), rightpressed( false ), kbgrabbed( false ),
          notbusysent( false ), preloaded( false ), forceshow( false ), nomaximize( false ),
          keep_running( true ), qcopQok( false ),
          fontFamily( "Vera" ), fontSize( 10 ), smallIconSize( 14 ),
          bigIconSize( 32 ), qpe_main_widget( 0 )
    {
        Config cfg( "qpe" );
        cfg.setGroup( "Appearance" );
        useBigPixmaps = cfg.readBoolEntry( "useBigPixmaps", false );
        fontFamily = cfg.readEntry( "FontFamily", "Vera" );
        fontSize = cfg.readNumEntry( "FontSize", 10 );
        smallIconSize = cfg.readNumEntry( "SmallIconSize", 14 );
        bigIconSize = cfg.readNumEntry( "BigIconSize", 32 );
#ifdef OPIE_WITHROHFEEDBACK
        RoH = 0;
#endif
    }

    int presstimer;
    QWidget* presswidget;
    QPoint presspos;
#ifdef OPIE_WITHROHFEEDBACK
    Opie::Internal::RoHFeedback *RoH;
#endif

    bool rightpressed : 1;
    bool kbgrabbed    : 1;
    bool notbusysent  : 1;
    bool preloaded    : 1;
    bool forceshow    : 1;
    bool nomaximize   : 1;
    bool keep_running : 1;
    bool qcopQok      : 1;

    QCString fontFamily;
    int fontSize;
    int smallIconSize;
    int bigIconSize;

    QString appName;
    struct QCopRec
    {
        QCopRec( const QCString &ch, const QCString &msg,
                 const QByteArray &d ) :
                channel( ch ), message( msg ), data( d )
        { }

        QCString channel;
        QCString message;
        QByteArray data;
    };
    QGuardedPtr<QWidget> qpe_main_widget;
        QGuardedPtr<QWidget> lastraised;
    QQueue<QCopRec> qcopq;
        QString styleName;
    QString decorationName;

    void enqueueQCop( const QCString &ch, const QCString &msg,
                      const QByteArray &data )
    {
        qcopq.enqueue( new QCopRec( ch, msg, data ) );
    }
    void sendQCopQ()
    {
            if (!qcopQok )
                return;

        QCopRec * r;

           while((r=qcopq.dequeue())) {
               // remove from queue before sending...
               // event loop can come around again before getting
               // back from sendLocally
#ifndef QT_NO_COP
               QCopChannel::sendLocally( r->channel, r->message, r->data );
#endif

           delete r;
           }
    }

    static void show_mx(QWidget* mw, bool nomaximize, QString &strName) {
        if ( mw->inherits("QMainWindow") || mw->isA("QMainWindow") )
        {
            ( (  QMainWindow* ) mw )->setUsesBigPixmaps( useBigPixmaps );
        }
        QPoint p;
        QSize s;
        bool max;

        if ( mw->isVisible() ) {
            if ( read_widget_rect(strName, max, p, s) && validate_widget_size(mw, p, s) ) {
                mw->resize(s);
                mw->move(p);
            }
            mw->raise();
        } else {

            if ( mw->layout() && mw->inherits("QDialog") ) {
                if ( read_widget_rect(strName, max, p, s) && validate_widget_size(mw, p, s) ) {
                    mw->resize(s);
                    mw->move(p);

                    if ( max && !nomaximize ) {
                        mw->showMaximized();
                    } else {
                        mw->show();
                    }
                } else {
                    QPEApplication::showDialog((QDialog*)mw,nomaximize);
                }
            } else {
                if ( read_widget_rect(strName, max, p, s) && validate_widget_size(mw, p, s) ) {
                    mw->resize(s);
                    mw->move(p);
                } else {    //no stored rectangle, make an estimation
                    int x = (qApp->desktop()->width()-mw->frameGeometry().width())/2;
                    int y = (qApp->desktop()->height()-mw->frameGeometry().height())/2;
                    mw->move( QMAX(x,0), QMAX(y,0) );
#ifdef Q_WS_QWS
                    if ( !nomaximize )
                        mw->showMaximized();
#endif
                }
                if ( max && !nomaximize )
                    mw->showMaximized();
                else
                    mw->show();
            }
        }
    }

    static bool read_widget_rect(const QString &app, bool &maximized, QPoint &p, QSize &s)
    {
#ifndef OPIE_NO_WINDOWED
    maximized = TRUE;
    // 350 is the trigger in qwsdefaultdecoration for providing a resize button
    if ( qApp->desktop()->width() <= 350 )
        return FALSE;

    Config cfg( "qpe" );
    cfg.setGroup("ApplicationPositions");
    QString str = cfg.readEntry( app, QString::null );
    QStringList l = QStringList::split(",", str);

    if ( l.count() == 5) {
        p.setX( l[0].toInt() );
        p.setY( l[1].toInt() );

        s.setWidth( l[2].toInt() );
        s.setHeight( l[3].toInt() );

        maximized = l[4].toInt();

        return TRUE;
    }
#endif
    return FALSE;
    }


        static bool validate_widget_size(const QWidget *w, QPoint &p, QSize &s)
    {
#ifndef Q_WS_QWS
    QRect qt_maxWindowRect = qApp->desktop()->geometry();
#endif
    int maxX = qt_maxWindowRect.width();
    int maxY = qt_maxWindowRect.height();
    int wWidth = s.width() + ( w->frameGeometry().width() - w->geometry().width() );
    int wHeight = s.height() + ( w->frameGeometry().height() - w->geometry().height() );

    // total window size is not allowed to be larger than desktop window size
    if ( ( wWidth >= maxX ) && ( wHeight >= maxY ) )
        return FALSE;

    if ( wWidth > maxX ) {
        s.setWidth( maxX - (w->frameGeometry().width() - w->geometry().width() ) );
        wWidth = maxX;
    }

    if ( wHeight > maxY ) {
        s.setHeight( maxY - (w->frameGeometry().height() - w->geometry().height() ) );
        wHeight = maxY;
    }

    // any smaller than this and the maximize/close/help buttons will be overlapping
    if ( wWidth < 80 || wHeight < 60 )
        return FALSE;

    if ( p.x() < 0 )
        p.setX(0);
    if ( p.y() < 0 )
        p.setY(0);

    if ( p.x() + wWidth > maxX )
        p.setX( maxX - wWidth );
    if ( p.y() + wHeight > maxY )
        p.setY( maxY - wHeight );

    return TRUE;
    }

    static void store_widget_rect(QWidget *w, QString &app)
    {
    if( !w )
    return;
#ifndef OPIE_NO_WINDOWED
    // 350 is the trigger in qwsdefaultdecoration for providing a resize button
    if ( qApp->desktop()->width() <= 350 )
        return;
    // we use these to map the offset of geometry and pos.  ( we can only use normalGeometry to
    // get the non-maximized version, so we have to do it the hard way )
    int offsetX = w->x() - w->geometry().left();
    int offsetY = w->y() - w->geometry().top();

    QRect r;
    if ( w->isMaximized() )
        r = ( (HackWidget *) w)->normalGeometry();
    else
        r = w->geometry();

    // Stores the window placement as pos(), size()  (due to the offset mapping)
    Config cfg( "qpe" );
    cfg.setGroup("ApplicationPositions");
    QString s;
    s.sprintf("%d,%d,%d,%d,%d", r.left() + offsetX, r.top() + offsetY, r.width(), r.height(), w->isMaximized() );
    cfg.writeEntry( app, s );
#endif
    }

    static bool setWidgetCaptionFromAppName( QWidget* /*mw*/, const QString& /*appName*/, const QString& /*appsPath*/ )
    {
        /*
        // This works but disable it for now until it is safe to apply
        // What is does is scan the .desktop files of all the apps for
        // the applnk that has the corresponding argv[0] as this program
        // then it uses the name stored in the .desktop file as the caption
        // for the main widget. This saves duplicating translations for
        // the app name in the program and in the .desktop files.

        AppLnkSet apps( appsPath );

        QList<AppLnk> appsList = apps.children();
        for ( QListIterator<AppLnk> it(appsList); it.current(); ++it ) {
          if ( (*it)->exec() == appName ) {
        mw->setCaption( (*it)->name() );
        return TRUE;
          }
        }
        */
        return FALSE;
    }


    void show(QWidget* mw, bool nomax)
    {
        setWidgetCaptionFromAppName( mw, appName, QPEApplication::qpeDir() + "apps" );
        nomaximize = nomax;
        qpe_main_widget = mw;
                qcopQok = TRUE;
#ifndef QT_NO_COP

        sendQCopQ();
#endif

        if ( preloaded ) {
            if (forceshow)
                show_mx(mw, nomax, appName);
        }
        else if ( keep_running ) {
            show_mx(mw, nomax, appName);
        }
    }

    void loadTextCodecs()
    {
        QString path = QPEApplication::qpeDir() + "plugins/textcodecs";
#ifdef Q_OS_MACX
        QDir dir( path, "lib*.dylib" );
#else
        QDir dir( path, "lib*.so" );
#endif
        QStringList list;
        if ( dir. exists ( ))
            list = dir.entryList();
        QStringList::Iterator it;
        for ( it = list.begin(); it != list.end(); ++it ) {
            TextCodecInterface *iface = 0;
            QLibrary *lib = new QLibrary( path + "/" + *it );
            if ( lib->queryInterface( IID_QtopiaTextCodec, (QUnknownInterface**)&iface ) == QS_OK && iface ) {
                QValueList<int> mibs = iface->mibEnums();
                for (QValueList<int>::ConstIterator i = mibs.begin(); i != mibs.end(); ++i) {
                    (void)iface->createForMib(*i);
                    // ### it exists now; need to remember if we can delete it
                }
            }
            else {
                lib->unload();
                delete lib;
            }
        }
    }

    void loadImageCodecs()
    {
        QString path = QPEApplication::qpeDir() + "plugins/imagecodecs";
#ifdef Q_OS_MACX
        QDir dir( path, "lib*.dylib" );
#else
        QDir dir( path, "lib*.so" );
#endif
        QStringList list;
        if ( dir. exists ( ))
            list = dir.entryList();
        QStringList::Iterator it;
        for ( it = list.begin(); it != list.end(); ++it ) {
            ImageCodecInterface *iface = 0;
            QLibrary *lib = new QLibrary( path + "/" + *it );
            if ( lib->queryInterface( IID_QtopiaImageCodec, (QUnknownInterface**)&iface ) == QS_OK && iface ) {
                QStringList formats = iface->keys();
                for (QStringList::ConstIterator i = formats.begin(); i != formats.end(); ++i) {
                    (void)iface->installIOHandler(*i);
                    // ### it exists now; need to remember if we can delete it
                }
            }
            else {
                lib->unload();
                delete lib;
            }
        }
    }

};

class ResourceMimeFactory : public QMimeSourceFactory
{
public:
        ResourceMimeFactory() : resImage( 0 )
    {
        setFilePath( Global::helpPath() );
        setExtensionType( "html", "text/html;charset=UTF-8" );
    }
        ~ResourceMimeFactory() {
            delete resImage;
        }

    const QMimeSource* data( const QString& abs_name ) const
    {
        const QMimeSource * r = QMimeSourceFactory::data( abs_name );
        if ( !r ) {
            int sl = abs_name.length();
            do {
                sl = abs_name.findRev( '/', sl - 1 );
                QString name = sl >= 0 ? abs_name.mid( sl + 1 ) : abs_name;
                int dot = name.findRev( '.' );
                if ( dot >= 0 )
                    name = name.left( dot );
                QImage img = Resource::loadImage( name );
                if ( !img.isNull() ) {
                                    delete resImage;
                                    resImage = new QImageDrag( img );
                                    r = resImage;
                                }
            }
            while ( !r && sl > 0 );
        }
        return r;
    }
private:
    mutable QImageDrag *resImage;
};

static int& hack(int& i)
{
#if QT_VERSION <= 230 && defined(QT_NO_CODECS)
    // These should be created, but aren't in Qt 2.3.0
    (void)new QUtf8Codec;
    (void)new QUtf16Codec;
#endif
    return i;
}

static int muted = 0;
static int micMuted = 0;

#ifdef NOAH_HOST_SOUND
/* Host builds: no /dev/mixer; the mixer is the native sound output's
   (noah-qws sound/noahsound.h, channels numbered as SOUND_MIXER_*). */
#include <noahsound.h>
#endif

static void setVolume( int t = 0, int percent = -1 )
{
    switch ( t ) {
        case 0: {
                Config cfg( "qpe" );
                cfg.setGroup( "Volume" );
                if ( percent < 0 )
                    percent = cfg.readNumEntry( "VolumePercent", 60 );
#ifndef QT_NO_SOUND
#ifdef NOAH_HOST_SOUND
                {
                    int vol = muted ? 0 : percent;
                    noah_mixer_write( SOUND_MIXER_VOLUME, vol | vol << 8 );
                }
#else
                int fd = 0;
#ifdef QT_QWS_DEVFS
                if ( ( fd = open( "/dev/sound/mixer", O_RDWR ) ) >= 0 ) {
#else
                if ( ( fd = open( "/dev/mixer", O_RDWR ) ) >= 0 ) {
#endif
                    int vol = muted ? 0 : percent;
                    // set both channels to same volume
                    vol |= vol << 8;
                    ioctl( fd, MIXER_WRITE( SOUND_MIXER_VOLUME ), &vol );
                    ::close( fd );
                }
#endif /* NOAH_HOST_SOUND */
#endif
            }
            break;
    }
}

static void setMic( int t = 0, int percent = -1 )
{
    switch ( t ) {
        case 0: {
                Config cfg( "qpe" );
                cfg.setGroup( "Volume" );
                if ( percent < 0 )
                    percent = cfg.readNumEntry( "Mic", 50 );

#ifndef QT_NO_SOUND
#ifdef NOAH_HOST_SOUND
                noah_mixer_write( SOUND_MIXER_MIC, micMuted ? 0 : percent );
#else
                int fd = 0;
                int mic = micMuted ? 0 : percent;
#ifdef QT_QWS_DEVFS
                if ( ( fd = open( "/dev/sound/mixer", O_RDWR ) ) >= 0 ) {
#else
                if ( ( fd = open( "/dev/mixer", O_RDWR ) ) >= 0 ) {
#endif
                    ioctl( fd, MIXER_WRITE( SOUND_MIXER_MIC ), &mic );
                    ::close( fd );
                }
#endif /* NOAH_HOST_SOUND */
#endif
            }
            break;
    }
}

static void setBass( int t = 0, int percent = -1 )
{
    switch ( t ) {
        case 0: {
                Config cfg( "qpe" );
                cfg.setGroup( "Volume" );
                if ( percent < 0 )
                    percent = cfg.readNumEntry( "BassPercent", 50 );

#ifndef QT_NO_SOUND
#ifdef NOAH_HOST_SOUND
                noah_mixer_write( SOUND_MIXER_BASS, percent );
#else
                int fd = 0;
                int bass = percent;
#ifdef QT_QWS_DEVFS
                                if ( ( fd = open( "/dev/sound/mixer", O_RDWR ) ) >= 0 ) {
#else
                                if ( ( fd = open( "/dev/mixer", O_RDWR ) ) >= 0 ) {
#endif
                    ioctl( fd, MIXER_WRITE( SOUND_MIXER_BASS ), &bass );
                    ::close( fd );
                }
#endif /* NOAH_HOST_SOUND */
#endif
            }
            break;
    }
}

static void setTreble( int t = 0, int percent = -1 )
{
    switch ( t ) {
        case 0: {
                Config cfg( "qpe" );
                cfg.setGroup( "Volume" );
                if ( percent < 0 )
                    percent = cfg.readNumEntry( "TreblePercent", 50 );

#ifndef QT_NO_SOUND
#ifdef NOAH_HOST_SOUND
                noah_mixer_write( SOUND_MIXER_TREBLE, percent );
#else
                int fd = 0;
                int treble = percent;
#ifdef QT_QWS_DEVFS
                if ( ( fd = open( "/dev/sound/mixer", O_RDWR ) ) >= 0 ) {
#else
                if ( ( fd = open( "/dev/mixer", O_RDWR ) ) >= 0 ) {
#endif
                    ioctl( fd, MIXER_WRITE( SOUND_MIXER_TREBLE ), &treble );
                    ::close( fd );
                }
#endif /* NOAH_HOST_SOUND */
#endif
            }
            break;
    }
}

/**
  \class QPEApplication
  \brief The QPEApplication class implements various system services
    that are available to all Qtopia applications.

  Simply by using QPEApplication instead of QApplication, a standard Qt
  application becomes a Qtopia application. It automatically follows
  style changes, quits and raises, and in the
  case of \link docwidget.html document-oriented\endlink applications,
  changes the currently displayed document in response to the environment.

  To create a \link docwidget.html document-oriented\endlink
  application use showMainDocumentWidget(); to create a
  non-document-oriented application use showMainWidget(). The
  keepRunning() function indicates whether the application will
  continue running after it's processed the last \link qcop.html
  QCop\endlink message. This can be changed using setKeepRunning().

  A variety of signals are emitted when certain events occur, for
  example, timeChanged(), clockChanged(), weekChanged(),
  dateFormatChanged() and volumeChanged(). If the application receives
  a \link qcop.html QCop\endlink message on the application's
  QPE/Application/\e{appname} channel, the appMessage() signal is
  emitted. There are also flush() and reload() signals, which
  are emitted when synching begins and ends respectively - upon these
  signals, the application should save and reload any data
  files that are involved in synching. Most of these signals will initially
  be received and unfiltered through the appMessage() signal.

  This class also provides a set of useful static functions. The
  qpeDir() and documentDir() functions return the respective paths.
  The grabKeyboard() and ungrabKeyboard() functions are used to
  control whether the application takes control of the device's
  physical buttons (e.g. application launch keys). The stylus' mode of
  operation is set with setStylusOperation() and retrieved with
  stylusOperation(). There are also setInputMethodHint() and
  inputMethodHint() functions.

  \ingroup qtopiaemb
*/

/*!
  \fn void QPEApplication::clientMoused()

  \internal
*/

/*!
  \fn void QPEApplication::timeChanged();
  This signal is emitted when the time changes outside the normal
  passage of time, i.e. if the time is set backwards or forwards.
*/

/*!
  \fn void QPEApplication::clockChanged( bool ampm );

  This signal is emitted when the user changes the clock's style. If
  \a ampm is TRUE, the user wants a 12-hour AM/PM clock, otherwise,
  they want a 24-hour clock.
*/

/*!
    \fn void QPEApplication::volumeChanged( bool muted )

    This signal is emitted whenever the mute state is changed. If \a
    muted is TRUE, then sound output has been muted.
*/

/*!
    \fn void QPEApplication::weekChanged( bool startOnMonday )

    This signal is emitted if the week start day is changed. If \a
    startOnMonday is TRUE then the first day of the week is Monday; if
    \a startOnMonday is FALSE then the first day of the week is
    Sunday.
*/

/*!
    \fn void QPEApplication::dateFormatChanged(DateFormat)

    This signal is emitted whenever the date format is changed.
*/

/*!
    \fn void QPEApplication::flush()

    ###
*/

/*!
  \fn void QPEApplication::reload()

*/



void QPEApplication::processQCopFile()
{
    QString qcopfn("/tmp/qcop-msg-");
    qcopfn += d->appName; // append command name

    QFile f(qcopfn);
    if ( f.open(IO_ReadWrite) ) {
#ifndef Q_OS_WIN32
    flock(f.handle(), LOCK_EX);
#endif
    QDataStream ds(&f);
    QCString channel, message;
    QByteArray data;
    while(!ds.atEnd()) {
        ds >> channel >> message >> data;
        d->enqueueQCop(channel,message,data);
    }
    ::ftruncate(f.handle(), 0);
#ifndef Q_OS_WIN32
    f.flush();
    flock(f.handle(), LOCK_UN);
#endif
    }
#endif
}

/*!
  \fn void QPEApplication::appMessage( const QCString& msg, const QByteArray& data )

  This signal is emitted when a message is received on this
  application's QPE/Application/<i>appname</i> \link qcop.html
  QCop\endlink channel.

  The slot to which you connect this signal uses \a msg and \a data
  in the following way:

\code
     void MyWidget::receive( const QCString& msg, const QByteArray& data )
     {
       QDataStream stream( data, IO_ReadOnly );
       if ( msg == "someMessage(int,int,int)" ) {
            int a,b,c;
            stream >> a >> b >> c;
            ...
       } else if ( msg == "otherMessage(QString)" ) {
           ...
       }
    }
\endcode

  \sa qcop.html
  Note that messages received here may be processed by qpe application
  and emitted as signals, such as flush() and reload().
*/


/*
	Turn off qDebug in release mode
 */
static void qtopiaMsgHandler(QtMsgType type, const char* msg)
{
		switch ( type ) {
			case QtDebugMsg:
#ifdef QT_DEBUG
					fprintf( stderr, "Debug: %s\n", msg );
#endif
					break;
			case QtWarningMsg:
#ifdef QT_DEBUG
					fprintf( stderr, "Warning: %s\n", msg );
#endif
					break;
			case QtFatalMsg:
					fprintf( stderr, "Fatal: %s\n", msg );
					abort();
    }
}

/*!
  Constructs a QPEApplication just as you would construct
  a QApplication, passing \a argc, \a argv, and \a t.

  For applications, \a t should be the default, GuiClient. Only
  the Qtopia server passes GuiServer.
*/
#ifdef NOAH_HOST_PORT
extern void (*noahAppInit)();
#endif
QPEApplication::QPEApplication( int & argc, char **argv, Type t )
        : QApplication( hack(argc), argv, t ), pidChannel( 0 )
{
    QPixmapCache::setCacheLimit(256); // sensible default for smaller devices.
    qInstallMsgHandler(qtopiaMsgHandler);

    d = new QPEApplicationData;
    d->loadTextCodecs();
    d->loadImageCodecs();

    /* np1501 vendor (decoded from libqpe.so.1.5.0 QPEApplication ctor
       @0x94f2c): the ctor hardcodes the default font instead of the
       config-driven d->fontFamily/d->fontSize ("Vera"/10). Codegen:
       QString("unifont") [const char* ctor] + the 5-arg
       QFont(const QString&,int,int,bool,CharSet) ctor with pointSize=16,
       weight=QFont::Normal(50), italic=FALSE, charSet=QFont::Unicode(22)
       — the 5-arg overload (CharSet param, no defaults) vs vanilla's
       4-arg QFont(QString,int). The named QFont local (not a temp in the
       setFont call) is what reproduces the vendor's stack-slot QFont
       temp + out-of-line ~QFont (size 0xfc0 exact). */
    QFont font( "unifont", 16, QFont::Normal, FALSE, QFont::Unicode );
    setFont( font );
    AppLnk::setSmallIconSize( d->smallIconSize );
    AppLnk::setBigIconSize( d->bigIconSize );

    QMimeSourceFactory::setDefaultFactory( new ResourceMimeFactory );

    connect( this, SIGNAL( lastWindowClosed() ), this, SLOT( hideOrQuit() ) );


    sysChannel = new QCopChannel( "QPE/System", this );
    connect( sysChannel, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( systemMessage(const QCString&,const QByteArray&) ) );

/* COde now in initapp */
#if 0
#if defined(Q_WS_QWS) && !defined(QT_NO_COP)

    QString qcopfn( "/tmp/qcop-msg-" );
    qcopfn += QString( argv[ 0 ] ); // append command name

    QFile f( qcopfn );
    if ( f.open( IO_ReadOnly ) ) {
        flock( f.handle(), LOCK_EX );
    }



    QCString channel = QCString( argv[ 0 ] );
    channel.replace( QRegExp( ".*/" ), "" );
    d->appName = channel;
    channel = "QPE/Application/" + channel;
    pidChannel = new QCopChannel( channel, this );
    connect( pidChannel, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( pidMessage(const QCString&,const QByteArray&) ) );

    if ( f.isOpen() ) {
        d->keep_running = FALSE;
        QDataStream ds( &f );
        QCString channel, message;
        QByteArray data;
        while ( !ds.atEnd() ) {
            ds >> channel >> message >> data;
            d->enqueueQCop( channel, message, data );
        }

        flock( f.handle(), LOCK_UN );
        f.close();
        f.remove();
    }

    for ( int a = 0; a < argc; a++ ) {
        if ( qstrcmp( argv[ a ], "-preload" ) == 0 ) {
            argv[ a ] = argv[ a + 1 ];
            a++;
            d->preloaded = TRUE;
            argc -= 1;
        }
        else if ( qstrcmp( argv[ a ], "-preload-show" ) == 0 ) {
            argv[ a ] = argv[ a + 1 ];
            a++;
            d->preloaded = TRUE;
            d->forceshow = TRUE;
            argc -= 1;
        }
    }

    /* overide stored arguments */
    setArgs( argc, argv );

#endif
#else
    initApp( argc, argv );
#endif
#ifdef Q_WS_QWS
    /* load the font renderer factories */
    FontDatabase::loadRenderers();
#endif
#ifndef QT_NO_TRANSLATION
    QStringList qms;
    qms << "libqpe";
    qms << "libopie";
    qms << d->appName;

    qtopia_loadTranslations(qms);
#endif

    applyStyle();

    if ( type() == GuiServer ) {
        setVolume();
    }

    installEventFilter( this );

    QPEMenuToolFocusManager::initialize();

#ifdef QT_NO_QWS_CURSOR
    // if we have no cursor, probably don't want tooltips
    QToolTip::setEnabled( FALSE );
#endif
#ifdef NOAH_HOST_PORT
    if ( noahAppInit )
	noahAppInit();
#endif
}

#ifdef QTOPIA_INTERNAL_INITAPP
void QPEApplication::initApp( int argc, char **argv )
{
    delete pidChannel;
    d->keep_running = TRUE;
    d->preloaded = FALSE;
    d->forceshow = FALSE;

    QCString channel = QCString(argv[0]);

    channel.replace(QRegExp(".*/"),"");
    d->appName = channel;

#ifndef QT_NO_TRANSLATION
    qtopia_loadTranslations( QStringList()<<channel );
#endif

    #if QT_VERSION > 235
    qt_fbdpy->setIdentity( channel ); // In Qt/E 2.3.6
    #endif

    channel = "QPE/Application/" + channel;
    pidChannel = new QCopChannel( channel, this);
    connect( pidChannel, SIGNAL(received(const QCString&,const QByteArray&)),
        this, SLOT(pidMessage(const QCString&,const QByteArray&)));



    processQCopFile();
    d->keep_running = d->qcopq.isEmpty();

    for (int a=0; a<argc; a++) {
    if ( qstrcmp(argv[a],"-preload")==0 ) {
        argv[a] = argv[a+1];
        a++;
        d->preloaded = TRUE;
        argc-=1;
    } else if ( qstrcmp(argv[a],"-preload-show")==0 ) {
        argv[a] = argv[a+1];
        a++;
        d->preloaded = TRUE;
        d->forceshow = TRUE;
        argc-=1;
    }
    }

    /* overide stored arguments */
    setArgs(argc, argv);
}

#endif


static QPtrDict<void>* inputMethodDict = 0;
static void createInputMethodDict()
{
    if ( !inputMethodDict )
        inputMethodDict = new QPtrDict<void>;
}

class HackDialog : public QDialog
{
public:
    void acceptIt()
    {
        accept();
    }
    void rejectIt()
    {
        reject();
    }
};

static QPtrDict<void>* s_inputMethods = 0;

ushort QPEApplication::inputMethods(QWidget* w)
{
    if (!s_inputMethods || !w)
        return 0;
    /* The bits are the dict's void* item; ulong is pointer-sized on both
       ILP32 (the MIPS target: same code as the vendor's uint) and LP64. */
    return (ushort)((size_t)s_inputMethods->find(w) & 0xffff);
}

void QPEApplication::setInputMethods(QWidget* w, ushort m)
{
    if (!s_inputMethods)
        s_inputMethods = new QPtrDict<void>(17);
    s_inputMethods->insert(w, (const void*)(size_t)m);
}

void QPEApplication::mapToDefaultAction( QWSKeyEvent * ke, int key )
{
    // specialised actions for certain widgets. May want to
    // add more stuff here.
    if ( activePopupWidget() && activePopupWidget() ->inherits( "QListBox" )
            && activePopupWidget() ->parentWidget()
            && activePopupWidget() ->parentWidget() ->inherits( "QComboBox" ) )
        key = Qt::Key_Return;

    if ( activePopupWidget() && activePopupWidget() ->inherits( "QPopupMenu" ) )
        key = Qt::Key_Return;

#ifdef QWS

    ke->simpleData.keycode = key;
#endif
}

/*!
  \internal
*/

#ifdef QWS
/*
  noahmobile NP1501 (vendor) key-sequence detector: the eight arrow-key
  presses followed by Key_Menu fire a hidden "QPE/Application/test"
  "raise()" QCop action (GuiServer only). Decoded from libqpe.so.1.5.0
  qwsEventFilter @0x8f354: table @0x181300, counter in .bss.
*/
static const int s_npSeqTable[9] = {
    Qt::Key_Up, Qt::Key_Up,
    Qt::Key_Down, Qt::Key_Down,
    Qt::Key_Left, Qt::Key_Left,
    Qt::Key_Right, Qt::Key_Right,
    Qt::Key_Menu
};

/*!
  Returns <tt>$OPIEDIR/</tt>.
*/
QString QPEApplication::qpeDir()
{
    QString base, dir;

    if (getenv( "OPIEDIR" ))
        base = QString(getenv("OPIEDIR")).stripWhiteSpace();
    if ( !base.isNull() && (base.length() > 0 )){
#ifdef Q_OS_WIN32
        QString temp(base);
        if (temp[(int)temp.length()-1] != QDir::separator())
            temp.append(QDir::separator());
        dir = temp;
#else
        dir = QString( base ) + "/";
#endif
    }else{
        dir = QString( ".." ) + QDir::separator();
    }

    return dir;
}

static int s_npSeqPos;

#ifdef NOAH_HOST_PORT
/* For apps that only know the device's OK key, Key_Enter: a desktop
   keyboard's Return is that key too.  Not for all: Return is another key of
   the device (back) in some. */
bool noahReturnIsEnter = FALSE;
/* Called at the end of the constructor (noahdictapp.cpp). */
void (*noahAppInit)() = 0;
#endif
/* Not identical to the vendor's: same size, calls and instructions, but some blocks of the
   inlined QString destructors stand in another order. */
bool QPEApplication::qwsEventFilter( QWSEvent * e )
{
#ifdef NOAH_HOST_PORT
    if ( noahReturnIsEnter && e->type == QWSEvent::Key
	 && ( (QWSKeyEvent*)e )->simpleData.keycode == Key_Return )
	( (QWSKeyEvent*)e )->simpleData.keycode = Key_Enter;
#endif
    if ( !d->notbusysent && e->type == QWSEvent::Focus ) {
        if ( qApp->type() != QApplication::GuiServer ) {
            QCopEnvelope e( "QPE/System", "notBusy(QString)" );
            e << d->appName;
        }
        d->notbusysent = TRUE;
    }
    if ( type() == GuiServer ) {
        switch ( e->type ) {
            case QWSEvent::Mouse:
                if ( e->asMouse() ->simpleData.state && !QWidget::find( e->window() ) )
                    emit clientMoused();
                break;
            default:
                break;
        }
    }
    if ( e->type == QWSEvent::Key ) {
        QWSKeyEvent *ke = ( QWSKeyEvent * ) e;
        // np1501: hidden Up Up Down Down Left Left Right Right Menu sequence
        if ( type() == GuiServer && ke->simpleData.is_press ) {
            if ( s_npSeqPos >= 9 )
                s_npSeqPos = 0;
            if ( ke->simpleData.keycode != s_npSeqTable[s_npSeqPos] )
                s_npSeqPos = 0;
            else {
                s_npSeqPos++;
                if ( s_npSeqPos == 9 ) {
                    QCopEnvelope( "QPE/Application/test", "raise()" );
                    s_npSeqPos = 0;
                }
            }
        }
        // np1501: device keys are Key_Menu and F1..F20 minus F5/F9/F10
        if ( ke->simpleData.keycode == Qt::Key_Menu ||
             ( ( ke->simpleData.keycode >= Qt::Key_F1 &&
                 ke->simpleData.keycode <= Qt::Key_F20 ) &&
               ke->simpleData.keycode != Qt::Key_F5 &&
               ke->simpleData.keycode != Qt::Key_F9 &&
               ke->simpleData.keycode != Qt::Key_F10 ) ) {
            QWidget * active = activeWindow();
            if ( !active )
                return TRUE;
            if ( (int) active->winId() != ke->simpleData.window )
                return TRUE;
            if ( d->kbgrabbed ) { // we grabbed the keyboard
                QChar ch ( ke->simpleData.unicode );
                QKeyEvent qke ( ke->simpleData.is_press ? QEvent::KeyPress : QEvent::KeyRelease,
                                ke->simpleData.keycode,
                                ch.latin1(),
                                ke->simpleData.modifiers,
                                QString( ch ),
                                ke->simpleData.is_auto_repeat, 1 );

                QObject *which = QWidget::keyboardGrabber();
                if ( !which )
                    which = QApplication::focusWidget();
                if ( !which )
                    which = QApplication::activeWindow();
                if ( !which )
                    which = qApp;

                // np1501: notify() instead of sendEvent(); the return value
                // decides whether F11 still reaches the helpbrowser.
                if ( !qApp->notify( which, &qke ) ) {
                    if ( ke->simpleData.keycode == Qt::Key_F11 &&
                         ke->simpleData.is_press && type() != GuiServer ) {
                        // np1501: F11 opens the helpbrowser for this app
                        QString npTopic;
                        QString npName = QString( qApp->argv()[0] ) + "-" + active->name() + ".html";
                        QStringList npPaths = Global::helpPath();
                        for ( QStringList::Iterator it = npPaths.begin();
                              it != npPaths.end(); ++it ) {
                            if ( QFile::exists( *it + "/" + npName ) ) {
                                npTopic = npName;
                                break;
                            }
                        }
                        if ( npTopic.isNull() ) {
                            npName = QString( qApp->argv()[0] ) + ".html";
                            for ( QStringList::Iterator it = npPaths.begin();
                                  it != npPaths.end(); ++it ) {
                                if ( QFile::exists( *it + "/" + npName ) ) {
                                    npTopic = npName;
                                    break;
                                }
                            }
                        }
                        if ( !npTopic.isNull() )
                            Global::execute( "helpbrowser", npTopic );
                        return TRUE;
                    }
                    QCopEnvelope e2( "QPE/Desktop", "deviceButton(int,int,int)" );
                    e2 << int( ke->simpleData.keycode ) << int( ke->simpleData.is_press ) << int( ke->simpleData.is_auto_repeat );
                }
            }
            else { // we didn't grab the keyboard, so send the event to the desktop
                if ( ke->simpleData.keycode == Qt::Key_F11 &&
                     ke->simpleData.is_press && type() != GuiServer ) {
                    // np1501: F11 opens the helpbrowser for this app
                    QString npTopic;
                    QString npName = QString( qApp->argv()[0] ) + "-" + active->name() + ".html";
                    QStringList npPaths = Global::helpPath();
                    for ( QStringList::Iterator it = npPaths.begin();
                          it != npPaths.end(); ++it ) {
                        if ( QFile::exists( *it + "/" + npName ) ) {
                            npTopic = npName;
                            break;
                        }
                    }
                    if ( npTopic.isNull() ) {
                        npName = QString( qApp->argv()[0] ) + ".html";
                        for ( QStringList::Iterator it = npPaths.begin();
                              it != npPaths.end(); ++it ) {
                            if ( QFile::exists( *it + "/" + npName ) ) {
                                npTopic = npName;
                                break;
                            }
                        }
                    }
                    if ( !npTopic.isNull() )
                        Global::execute( "helpbrowser", npTopic );
                    return TRUE;
                }
                QCopEnvelope e2( "QPE/Desktop", "deviceButton(int,int,int)" );
                e2 << int( ke->simpleData.keycode ) << int( ke->simpleData.is_press ) << int( ke->simpleData.is_auto_repeat );
            }
            return true;
        }
    }
    if ( e->type == QWSEvent::Focus ) {
        QWSFocusEvent * fe = ( QWSFocusEvent* ) e;
        if ( !fe->simpleData.get_focus ) {
            // np1501: close popups, but stop when activeWindow() stops
            // changing (fixed-point guard vs the vanilla while loop).
            QWidget * active = activeWindow();
            QWidget * last = 0;
            while ( active && active->isPopup() ) {
                active->close();
                if ( active == last )
                    break;
                last = active;
                active = activeWindow();
            }
        }
        else {
            // make sure our modal widget is ALWAYS on top
            QWidget *topm = activeModalWidget();
            if ( topm && static_cast<int>( topm->winId() ) != fe->simpleData.window) {
                topm->raise();
            }
        }
        // np1501: input-method block — replaces the vanilla
        // hide/showInputMethod; notifies QPE/TaskBar with the
        // 0xffaa/0xffab marker and re-broadcasts per-widget IM flags.
        if ( fe->simpleData.get_focus && type() != QApplication::GuiServer ) {
            if ( inputMethodDict ) {
                InputMethodHint m = inputMethodHint( QWidget::find( e->window() ) );
                if ( inputMethods( QWidget::find( e->window() ) ) )
                    Global::setInputMethods( inputMethods( QWidget::find( e->window() ) ) );
                if ( m == AlwaysOn )
                    Global::showInputMethodNew();
                else {
                    QByteArray data;
                    QDataStream ds( data, IO_WriteOnly );
                    ds << 0xffaa;
                    QCopChannel::send( "QPE/TaskBar", "hideInputMethod(unsigned short)", data );
                }
            }
            else {
                QByteArray data;
                QDataStream ds( data, IO_WriteOnly );
                ds << 0xffab;
                QCopChannel::send( "QPE/TaskBar", "hideInputMethod(unsigned short)", data );
            }
        }
    }


    return QApplication::qwsEventFilter( e );
}

/*
  noahmobile NP1000 extensions (vendor): the external-application
  directory below qpeDir(), and the per-widget input-method flag map
  (QPtrDict<void>: QWidget* -> method bits stored as the dict item).
*/
QString QPEApplication::exappDir()
{
    return qpeDir() + "/extendapps/program/";
}

#endif

/*!
  Destroys the QPEApplication.
*/
QPEApplication::~QPEApplication()
{
    ungrabKeyboard();
#if defined(Q_WS_QWS) && !defined(QT_NO_COP)
    // Need to delete QCopChannels early, since the display will
    // be gone by the time we get to ~QObject().
    delete sysChannel;
    delete pidChannel;
#endif

#ifdef OPIE_WITHROHFEEDBACK
    if( d->RoH )
      delete d->RoH;
#endif
    delete d;
}

#include <qgfx_qws.h>
#include <qwindowsystem_qws.h>

#if QT_VERSION > 236
extern void qws_clearLoadedFonts();
#endif

void QPEApplication::setCurrentMode( int x, int y, int depth )
{
    // Reset the caches
#if QT_VERSION > 236
    qws_clearLoadedFonts();
#endif
    QPixmapCache::clear();

    // Change the screen mode
    qt_screen->setMode(x, y, depth);

    if ( qApp->type() == GuiServer ) {
#if QT_VERSION > 236
        // Reconfigure the GuiServer
        qwsServer->beginDisplayReconfigure();
        qwsServer->endDisplayReconfigure();
#endif
        // Get all the running apps to reset
        QCopEnvelope env( "QPE/System", "reset()" );
    }
}

static int deforient = -1;

/*!
  \internal
*/
int QPEApplication::defaultRotation()
{
    if ( deforient < 0 ) {
        QString d = getenv( "QWS_DISPLAY" );
        if ( d.contains( "Rot90" ) ) {
            deforient = 90;
        }
        else if ( d.contains( "Rot180" ) ) {
            deforient = 180;
        }
        else if ( d.contains( "Rot270" ) ) {
            deforient = 270;
        }
        else {
            deforient = 0;
        }
    }
    return deforient;
}

/*!
  \internal
*/
void QPEApplication::setDefaultRotation( int r )
{
    if ( qApp->type() == GuiServer ) {
        deforient = r;
        setenv( "QWS_DISPLAY", QString( "Transformed:Rot%1:0" ).arg( r ).latin1(), 1 );
        Config config("qpe");
        config.setGroup( "Rotation" );
        config.writeEntry( "Rot", r );
    }
    else {
#ifndef QT_NO_COP
        { QCopEnvelope e( "QPE/System", "setDefaultRotation(int)" );
            e << r;
        }
#endif

    }
}

/*!
  \internal
*/
void QPEApplication::prepareForTermination( bool willrestart )
{
    if ( willrestart ) {
        QLabel *lblWait = new QLabel( tr( "Please wait..." ), 0, "wait hack", QWidget::WStyle_Customize |
                                      QWidget::WStyle_NoBorder | QWidget::WStyle_Tool );
        lblWait->setAlignment( QWidget::AlignCenter );
        lblWait->show();
        lblWait->showMaximized();
    }
    { QCopEnvelope envelope( "QPE/System", "forceQuit()" );
    }
    processEvents(); // ensure the message goes out.
}

#if (QT_VERSION < 238) && defined Q_OS_MACX
bool qt_left_hand_scrollbars = false;
#else
extern bool qt_left_hand_scrollbars QPE_WEAK_SYMBOL;
#endif

/*!
  \internal
*/
void QPEApplication::applyStyle()
{
    Config config( "qpe" );
    config.setGroup( "Appearance" );

#if QT_VERSION > 233
    // Widget style
    // np1501 vendor @0x8dd74: default "libtheme.so" (the vanilla default is "FlatStyle").
    QString style = config.readEntry( "Style", "libtheme.so" );

    internalSetStyle ( style );

    // Colors - from /etc/colors/Liquid.scheme
    QColor bgcolor( config.readEntry( "Background", "#E0E0E0" ) );
    QColor btncolor( config.readEntry( "Button", "#96c8fa" ) );
    QPalette pal( btncolor, bgcolor );
    QString color = config.readEntry( "Highlight", "#73adef" );
    pal.setColor( QColorGroup::Highlight, QColor( color ) );
    color = config.readEntry( "HighlightedText", "#FFFFFF" );
    pal.setColor( QColorGroup::HighlightedText, QColor( color ) );
    color = config.readEntry( "Text", "#000000" );
    pal.setColor( QColorGroup::Text, QColor( color ) );
    color = config.readEntry( "ButtonText", "#000000" );
    pal.setColor( QPalette::Active, QColorGroup::ButtonText, QColor( color ) );
    color = config.readEntry( "Base", "#FFFFFF" );
    pal.setColor( QColorGroup::Base, QColor( color ) );

    pal.setColor( QPalette::Disabled, QColorGroup::Text,
                  pal.color( QPalette::Active, QColorGroup::Background ).dark() );

    setPalette( pal, TRUE );


        // Set the ScrollBar on the 'right' side but only if the weak symbol is present
        if (&qt_left_hand_scrollbars )
            qt_left_hand_scrollbars = config.readBoolEntry( "LeftHand", false );

    // Window Decoration
    // np1501 vendor: default "libbluestorm.so" (the vanilla default is "Flat").
    QString dec = config.readEntry( "Decoration", "libbluestorm.so" );

    if ( dec != d->decorationName ) {
        qwsSetDecoration( new QPEDecoration( dec ) );
        d->decorationName = dec;
    }

    // Font
    QString ff = config.readEntry( "FontFamily", font().family() );
    /* np1501 vendor (decoded from libqpe.so.1.5.0
       QPEApplication::applyStyle @0x8dd74): the FontSize default is the
       CONSTANT 16, not font().pointSize(). The vanilla source (Michael
       Lauer 2004) uses font().pointSize(); the vendor's codegen has no
       pointSize() call and passes li a2,16 to Config::readNumEntry, so
       font() is called only once (for family()). */
    int fs = config.readNumEntry( "FontSize", 16 );

    setFont ( QFont ( ff, fs ), true );
#endif
}

/*!
  \internal
*/
bool QPEApplication::raiseAppropriateWindow()
{
    bool r=FALSE;

    // 1. Raise the main widget
    QWidget *top = d->qpe_main_widget;
    if ( !top ) top = mainWidget();

    if ( top && d->keep_running ) {
    if ( top->isVisible() )
        r = TRUE;
    else if (d->preloaded) {
        // We are preloaded and not visible.. pretend we just started..
#ifndef QT_NO_COP
        QCopEnvelope e("QPE/System", "fastAppShowing(QString)");
        e << d->appName;
#endif
    }

    d->show_mx(top,d->nomaximize, d->appName);
    /* np1501 vendor (decoded from libqpe.so.1.5.0
       QPEApplication::raiseAppropriateWindow @0x97478): the explicit
       top->raise() is GONE — show_mx() raises the widget, and the loop
       below excludes top (w != top), so top is not raised a second time.
       The two loops are merged into one that raises widgets up to and
       INCLUDING lastraised (then breaks), instead of the vanilla
       foundlast two-pass cycle. */
    }

    QWidget *topm = activeModalWidget();

    // 2. Raise any parentless widgets (except top and topm, as they
    //     are raised before and after this loop).  Order from most
    //     recently raised as deepest to least recently as top, so
    //     that repeated calls cycle through widgets.
    QWidgetList *list = topLevelWidgets();
    if ( list ) {
    QWidget* topsub = 0;
    for (QWidget* w = list->first(); w; w = list->next()) {
        if ( !w->parentWidget() && w != topm && w != top && w->isVisible() && !w->isDesktop() ) {
        if ( w == d->lastraised ) {
            w->raise();
            topsub = w;
            break;
        }
        w->raise();
        topsub = w;
        }
    }
    d->lastraised = topsub;
    delete list;
    }

    // 3. Raise the active modal widget.
    if ( topm ) {
    topm->show();
    topm->raise();
    // If we haven't already handled the fastAppShowing message
    if (!top && d->preloaded) {
#ifndef QT_NO_COP
        QCopEnvelope e("QPE/System", "fastAppShowing(QString)");
        e << d->appName;
#endif
    }
    r = FALSE;
    }

    return r;
}

void QPEApplication::pidMessage( const QCString& msg, const QByteArray& data)
{
#ifdef Q_WS_QWS

    if ( msg == "quit()" ) {
        tryQuit();
    }
    else if ( msg == "quitIfInvisible()" ) {
        if ( d->qpe_main_widget && !d->qpe_main_widget->isVisible() )
            quit();
    }
    else if ( msg == "close()" ) {
        hideOrQuit();
    }
    else if ( msg == "disablePreload()" ) {
        d->preloaded = FALSE;
        d->keep_running = TRUE;
        /* so that quit will quit */
    }
    else if ( msg == "enablePreload()" ) {
        if (d->qpe_main_widget)
            d->preloaded = TRUE;
        d->keep_running = TRUE;
        /* so next quit won't quit */
    }
    else if ( msg == "raise()" ) {
        d->keep_running = TRUE;
        d->notbusysent = FALSE;
        raiseAppropriateWindow();
        // Tell the system we're still chugging along...
        QCopEnvelope e("QPE/System", "appRaised(QString)");
        e << d->appName;
    }
    else if ( msg == "flush()" ) {
        emit flush();
        // we need to tell the desktop
        QCopEnvelope e( "QPE/Desktop", "flushDone(QString)" );
        e << d->appName;
    }
    else if ( msg == "reload()" ) {
        emit reload();
    }
    else if ( msg == "setDocument(QString)" ) {
        d->keep_running = TRUE;
        QDataStream stream( data, IO_ReadOnly );
        QString doc;
        stream >> doc;
        QWidget *mw = mainWidget();
        if ( !mw )
            mw = d->qpe_main_widget;
        if ( mw )
            Global::setDocument( mw, doc );

    } else if ( msg == "QPEProcessQCop()" ) {
            processQCopFile();
            d->sendQCopQ();
        }else
        {
            bool p = d->keep_running;
            d->keep_running = FALSE;
            emit appMessage( msg, data);
            if ( d->keep_running ) {
                d->notbusysent = FALSE;
                raiseAppropriateWindow();
                if ( !p ) {
                    // Tell the system we're still chugging along...
#ifndef QT_NO_COP
                    QCopEnvelope e("QPE/System", "appRaised(QString)");
                    e << d->appName;
#endif
                }
            }
            if ( p )
                d->keep_running = p;
    }
#endif
}

/*!
  \enum QPEApplication::InputMethodHint

  \value Normal the application sometimes needs text input (the default).
  \value AlwaysOff the application never needs text input.
  \value AlwaysOn the application always needs text input.
*/

/*!
  Hints to the system that widget \a w has use for text input methods
  as specified by \a mode.

  \sa inputMethodHint() InputMethodHint
*/
void QPEApplication::setInputMethodHint( QWidget * w, InputMethodHint mode )
{
    createInputMethodDict();
    if ( mode == Normal ) {
        inputMethodDict->remove
        ( w );
    }
    else {
        inputMethodDict->insert( w, ( void* ) mode );
    }
}

/*!
  Returns the currently set hint to the system as to whether
  widget \a w has any use for text input methods.


  \sa setInputMethodHint() InputMethodHint
*/
QPEApplication::InputMethodHint QPEApplication::inputMethodHint( QWidget * w )
{
    /* The hint is stored as the dict's void* item. Narrow it through long
       (pointer-sized on ILP32 and LP64), not int: identical code on the
       32-bit MIPS target, no pointer truncation on 64-bit hosts. */
    if ( inputMethodDict && w )
        return ( InputMethodHint ) ( size_t ) inputMethodDict->find( w );
    return Normal;
}

/*!
  If an application is started via a \link qcop.html QCop\endlink
  message, the application will process the \link qcop.html
  QCop\endlink message and then quit. If the application calls this
  function while processing a \link qcop.html QCop\endlink message,
  after processing its outstanding \link qcop.html QCop\endlink
  messages the application will start 'properly' and show itself.

  \sa keepRunning()
*/
void QPEApplication::setKeepRunning()
{
    if ( qApp && qApp->inherits( "QPEApplication" ) ) {
        QPEApplication * qpeApp = ( QPEApplication* ) qApp;
        qpeApp->d->keep_running = TRUE;
    }
}

/*!
  \reimp
*/
void QPEApplication::timerEvent( QTimerEvent *e )
{
    if ( e->timerId() == d->presstimer && d->presswidget ) {

          // Right pressed
          postEvent( d->presswidget,
                     new QMouseEvent( QEvent::MouseButtonPress, d->presspos,
                                      RightButton, LeftButton ) );
          killTimer( d->presstimer );
          d->presstimer = 0;
          d->rightpressed = TRUE;
#ifdef OPIE_WITHROHFEEDBACK
          d->RoH->stop();
#endif
    }
}

void QPEApplication::systemMessage( const QCString& msg, const QByteArray& data )
{
#ifdef Q_WS_QWS
    QDataStream stream( data, IO_ReadOnly );
    if ( msg == "applyStyle()" ) {
        applyStyle();
    }
    else if ( msg == "toggleApplicationMenu()" ) {
        QWidget *active = activeWindow ( );

        if ( active ) {
            QPEMenuToolFocusManager *man = QPEMenuToolFocusManager::manager ( );
            bool oldactive = man-> isActive ( );

            man-> setActive( !man-> isActive() );

            if ( !oldactive && !man-> isActive ( )) { // no menubar to toggle -> try O-Menu
                QCopEnvelope e ( "QPE/TaskBar", "toggleStartMenu()" );
            }
        }
    }
    else if ( msg == "setDefaultRotation(int)" ) {
        if ( type() == GuiServer ) {
            int r;
            stream >> r;
            setDefaultRotation( r );
        }
    }
    else if ( msg == "setCurrentMode(int,int,int)" ) { // Added: 2003-06-11 by Tim Ansell <mithro@mithis.net>
            if ( type() == GuiServer ) {
        int x, y, depth;
        stream >> x;
        stream >> y;
        stream >> depth;
        setCurrentMode( x, y, depth );
            }
     }
    else if ( msg == "reset()" ) {
            if ( type() != GuiServer )
                reset();
    }
    else if ( msg == "setCurrentRotation(int)" ) {
        int r;
        stream >> r;
        setCurrentRotation( r );
     }
    else if ( msg == "shutdown()" ) {
        if ( type() == GuiServer )
            shutdown();
    }
    else if ( msg == "quit()" ) {
        if ( type() != GuiServer )
            tryQuit();
    }
    else if ( msg == "forceQuit()" ) {
        if ( type() != GuiServer )
            quit();
    }
    else if ( msg == "restart()" ) {
        if ( type() == GuiServer )
            restart();
    }
    else if ( msg == "language(QString)" ) {
        if ( type() == GuiServer ) {
            QString l;
            stream >> l;
            QString cl = getenv( "LANG" );
            if ( cl != l ) {
                if ( l.isNull() )
                    unsetenv( "LANG" );
                else
                    setenv( "LANG", l.latin1(), 1 );
                restart();
            }
        }
    }
    else if ( msg == "timeChange(QString)" ) {
        QString t;
        stream >> t;
        if ( t.isNull() )
            unsetenv( "TZ" );
        else
            setenv( "TZ", t.latin1(), 1 );
        // emit the signal so everyone else knows...
        emit timeChanged();
    }
    else if ( msg == "addAlarm(QDateTime,QCString,QCString,int)" ) {
#ifdef NOAH_HOST_PORT
        if ( noah_alarm_server ) {
#else
        if ( type() == GuiServer ) {
#endif
            QDateTime when;
            QCString channel, message;
            int data;
            stream >> when >> channel >> message >> data;
            AlarmServer::addAlarm( when, channel, message, data );
        }
    }
    else if ( msg == "deleteAlarm(QDateTime,QCString,QCString,int)" ) {
#ifdef NOAH_HOST_PORT
        if ( noah_alarm_server ) {
#else
        if ( type() == GuiServer ) {
#endif
            QDateTime when;
            QCString channel, message;
            int data;
            stream >> when >> channel >> message >> data;
            AlarmServer::deleteAlarm( when, channel, message, data );
        }
    }
    else if ( msg == "clockChange(bool)" ) {
        int tmp;
        stream >> tmp;
        emit clockChanged( tmp );
    }
    else if ( msg == "weekChange(bool)" ) {
        int tmp;
        stream >> tmp;
        emit weekChanged( tmp );
    }
    else if ( msg == "setDateFormat(DateFormat)" ) {
        DateFormat tmp;
        stream >> tmp;
        emit dateFormatChanged( tmp );
    }
    else if ( msg == "setVolume(int,int)" ) {
        if ( type() == GuiServer ) {
            int t, v;
            stream >> t >> v;
            setVolume( t, v );
            emit volumeChanged( muted );
        }
    }
    else if ( msg == "volumeChange(bool)" ) {
        stream >> muted;
        setVolume();
        emit volumeChanged( muted );
    }
    else if ( msg == "setMic(int,int)" ) { // Added: 2002-02-08 by Jeremy Cowgar <jc@cowgar.com>
        int t, v;
        stream >> t >> v;
        setMic( t, v );
        emit micChanged( micMuted );
    }
    else if ( msg == "micChange(bool)" ) { // Added: 2002-02-08 by Jeremy Cowgar <jc@cowgar.com>
        stream >> micMuted;
        setMic();
        emit micChanged( micMuted );
    }
    else if ( msg == "setBass(int,int)" ) { // Added: 2002-12-13 by Maximilian Reiss <harlekin@handhelds.org>
        int t, v;
        stream >> t >> v;
        setBass( t, v );
    }
    else if ( msg == "bassChange(bool)" ) { // Added: 2002-12-13 by Maximilian Reiss <harlekin@handhelds.org>
            setBass();
    }
        else if ( msg == "setTreble(int,int)" ) { // Added: 2002-12-13 by Maximilian Reiss <harlekin@handhelds.org>
        int t, v;
        stream >> t >> v;
        setTreble( t, v );
    }
    else if ( msg == "trebleChange(bool)" ) { // Added: 2002-12-13 by Maximilian Reiss <harlekin@handhelds.org>
            setTreble();
    } else if ( msg == "getMarkedText()" ) {
    if ( type() == GuiServer ) {
        const ushort unicode = 'C'-'@';
        const int scan = Key_C;
        qwsServer->processKeyEvent( unicode, scan, ControlButton, TRUE, FALSE );
        qwsServer->processKeyEvent( unicode, scan, ControlButton, FALSE, FALSE );
    }
    } else if ( msg == "newChannel(QString)") {
    QString myChannel = "QPE/Application/" + d->appName;
    QString channel;
    stream >> channel;
    if (channel == myChannel) {
        processQCopFile();
        d->sendQCopQ();
    }
    }


#endif
}

/*!
  Sets widget \a mw as the mainWidget() and shows it. For small windows,
  consider passing TRUE for \a nomaximize rather than the default FALSE.

  \sa showMainDocumentWidget()
*/
void QPEApplication::showMainWidget( QWidget* mw, bool nomaximize )
{
//        setMainWidget(mw); this breaks FastLoading because lastWindowClose() would quit
            d->show(mw, nomaximize );
}

/*!
  Sets widget \a mw as the mainWidget() and shows it. For small windows,
  consider passing TRUE for \a nomaximize rather than the default FALSE.

  This calls designates the application as
  a \link docwidget.html document-oriented\endlink application.

  The \a mw widget \e must have this slot: setDocument(const QString&).

  \sa showMainWidget()
*/
void QPEApplication::showMainDocumentWidget( QWidget* mw, bool nomaximize )
{
    if ( mw && argc() == 2 )
        Global::setDocument( mw, QString::fromUtf8(argv()[1]) );


//    setMainWidget(mw); see above
    d->show(mw, nomaximize );
}

/*!
  Returns TRUE if the application will quit after processing the
  current list of qcop messages; otherwise returns FALSE.

  \sa setKeepRunning()
*/
bool QPEApplication::keepRunning() const
{
    return d->keep_running;
}

/*!
  \internal
*/
void QPEApplication::internalSetStyle( const QString &style )
{
#if QT_VERSION >= 0x030000
    if ( style == "QPE" ) {
        setStyle( new QPEStyle );
    }
    else {
        QStyle *s = QStyleFactory::create( style );
        if ( s )
            setStyle( s );
    }
#else
    if ( style == "Windows" ) {
        setStyle( new QWindowsStyle );
    }
    else if ( style == "QPE" ) {
        setStyle( new QPEStyle );
    }
    else if ( style == "Light" ) {
        setStyle( new LightStyle );
    }
#ifndef QT_NO_STYLE_PLATINUM
    else if ( style == "Platinum" ) {
        setStyle( new QPlatinumStyle );
    }
#endif
#ifndef QT_NO_STYLE_MOTIF
    else if ( style == "Motif" ) {
        setStyle( new QMotifStyle );
    }
#endif
#ifndef QT_NO_STYLE_MOTIFPLUS
    else if ( style == "MotifPlus" ) {
        setStyle( new QMotifPlusStyle );
    }
#endif

    else {
        QStyle *sty = 0;
        QString path = QPEApplication::qpeDir ( ) + "plugins/styles/";

#ifdef Q_OS_MACX
        if ( style. find ( ".dylib" ) > 0 )
            path += style;
        else
            path = path + "lib" + style. lower ( ) + ".dylib"; // compatibility
#else
        if ( style. find ( ".so" ) > 0 )
            path += style;
        else
            path = path + "lib" + style. lower ( ) + ".so"; // compatibility
#endif
        static QLibrary *lastlib = 0;
        static StyleInterface *lastiface = 0;

        QLibrary *lib = new QLibrary ( path );
        StyleInterface *iface = 0;

        if (( lib-> queryInterface ( IID_Style, ( QUnknownInterface ** ) &iface ) == QS_OK ) && iface )
            sty = iface-> style ( );

        if ( sty ) {
            setStyle ( sty );

            if ( lastiface )
                lastiface-> release ( );
            lastiface = iface;

            if ( lastlib ) {
                lastlib-> unload ( );
                delete lastlib;
            }
            lastlib = lib;
        }
        else {
            if ( iface )
                iface-> release ( );
            delete lib;

            setStyle ( new LightStyle ( ));
        }
    }
#endif
}

/*!
  \internal
*/
void QPEApplication::shutdown()
{
    // Implement in server's QPEApplication subclass
}

/*!
  \internal
*/
void QPEApplication::restart()
{
    // Implement in server's QPEApplication subclass
}

static QPtrDict<void>* stylusDict = 0;
static void createDict()
{
    if ( !stylusDict )
        stylusDict = new QPtrDict<void>;
}

/*!
  Returns the current StylusMode for widget \a w.

  \sa setStylusOperation() StylusMode
*/
QPEApplication::StylusMode QPEApplication::stylusOperation( QWidget* w )
{
    /* void* item -> enum through long (pointer-sized on ILP32 and LP64). */
    if ( stylusDict )
        return ( StylusMode ) ( size_t ) stylusDict->find( w );
    return LeftOnly;
}

/*!
    \enum QPEApplication::StylusMode

    \value LeftOnly the stylus only generates LeftButton
                       events (the default).
    \value RightOnHold the stylus generates RightButton events
                       if the user uses the press-and-hold gesture.

    \sa setStylusOperation() stylusOperation()
*/

/*!
  Causes widget \a w to receive mouse events according to the stylus
  \a mode.

  \sa stylusOperation() StylusMode
*/
void QPEApplication::setStylusOperation( QWidget * w, StylusMode mode )
{
    createDict();
    if ( mode == LeftOnly ) {
        stylusDict->remove
        ( w );
        w->removeEventFilter( qApp );
    }
    else {
        stylusDict->insert( w, ( void* ) mode );
        connect( w, SIGNAL( destroyed() ), qApp, SLOT( removeSenderFromStylusDict() ) );
        w->installEventFilter( qApp );
    }
}

void QPEApplication::removeSenderFromStylusDict()
{
    stylusDict->remove
    ( ( void* ) sender() );
    if ( d->presswidget == sender() )
        d->presswidget = 0;
}

/*!
  \internal
*/
bool QPEApplication::keyboardGrabbed() const
{
    return d->kbgrabbed;
}

/*!
  Reverses the effect of grabKeyboard(). This is called automatically
  on program exit.
*/
void QPEApplication::ungrabKeyboard()
{
    ((QPEApplication *) qApp )-> d-> kbgrabbed = false;
}

/*!
  Grabs the physical keyboard keys, e.g. the application's launching
  keys. Instead of launching applications when these keys are pressed
  the signals emitted are sent to this application instead. Some games
  programs take over the launch keys in this way to make interaction
  easier.

  \sa ungrabKeyboard()
*/
void QPEApplication::grabKeyboard()
{
    ((QPEApplication *) qApp )-> d-> kbgrabbed = true;
}

/*!
  \reimp
*/
int QPEApplication::exec()
{
        d->qcopQok = true;
#ifndef QT_NO_COP
    d->sendQCopQ();
        if ( !d->keep_running )
            processEvents(); // we may have received QCop messages in the meantime.
#endif

    if ( d->keep_running )
        //|| d->qpe_main_widget && d->qpe_main_widget->isVisible() )
        return QApplication::exec();

#ifndef QT_NO_COP

    {
        QCopEnvelope e( "QPE/System", "closing(QString)" );
        e << d->appName;
    }
#endif
    processEvents();
    return 0;
}

/*!
  \reimp
*/
bool QPEApplication::eventFilter( QObject *o, QEvent *e )
{
        if ( !o->isWidgetType() )
            return FALSE;

    if ( stylusDict && e->type() >= QEvent::MouseButtonPress && e->type() <= QEvent::MouseMove ) {
        QMouseEvent * me = ( QMouseEvent* ) e;
        StylusMode mode = (StylusMode)(size_t)stylusDict->find(o); // size_t: pointer-sized (see stylusOperation)
        switch (mode) {
            case RightOnHold:
                switch ( me->type() ) {
                    case QEvent::MouseButtonPress:
                        if ( me->button() == LeftButton ) {
                            static long Pref = 500; // #### pref.
                            d->presswidget = (QWidget*)o;
                            d->presspos = me->pos();
                            d->rightpressed = FALSE;
#ifdef OPIE_WITHROHFEEDBACK
                            if( ! d->RoH )
                              d->RoH = new Opie::Internal::RoHFeedback;

                            d->RoH->init( me->globalPos(), d->presswidget );
                            Pref = d->RoH->delay();

#endif
                            if (!d->presstimer )
                                d->presstimer = startTimer( Pref ); // #### pref.

                        }
                        break;
                    case QEvent::MouseMove:
                        if (d->presstimer && (me->pos() - d->presspos).manhattanLength() > 8) {
                            killTimer(d->presstimer);
#ifdef OPIE_WITHROHFEEDBACK
                            d->RoH->stop();
#endif
                            d->presstimer = 0;
                        }
                        break;
                    case QEvent::MouseButtonRelease:
                        if ( me->button() == LeftButton ) {
                            if ( d->presstimer ) {
                                killTimer(d->presstimer);
#ifdef OPIE_WITHROHFEEDBACK
                                d->RoH->stop( );
#endif
                                d->presstimer = 0;
                            }
                            if ( d->rightpressed && d->presswidget ) {
                                /* np1501 vendor (decoded from libqpe.so.1.5.0
                                   @0x8abb0, 0x5ac): the debug
                                   printf("Send ButtonRelease\n") is REMOVED
                                   (vanilla qpeapplication.cpp:2057). */
                                // Right released
                                postEvent( d->presswidget,
                                           new QMouseEvent( QEvent::MouseButtonRelease, me->pos(),
                                                            RightButton, LeftButton + RightButton ) );
                                // Left released, off-widget
                                postEvent( d->presswidget,
                                           new QMouseEvent( QEvent::MouseMove, QPoint( -1, -1),
                                                            LeftButton, LeftButton ) );
                                postEvent( d->presswidget,
                                           new QMouseEvent( QEvent::MouseButtonRelease, QPoint( -1, -1),
                                                            LeftButton, LeftButton ) );
                                d->rightpressed = FALSE;
                                return TRUE; // don't send the real Left release
                            }
                        }
                        break;
                    default:
                        break;
                }
                break;
            default:
                ;
        }
    }
    else if ( e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease ) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if ( ke->key() == Key_Enter ) {
            if ( o->isA( "QRadioButton" ) || o->isA( "QCheckBox" ) ) {
                postEvent( o, new QKeyEvent( e->type(), Key_Space, ' ',
                                             ke->state(), " ", ke->isAutoRepeat(), ke->count() ) );
                return TRUE;
            }
        }
    }
    return FALSE;
}

/*!
  \internal
  External request for application to quit.  Quits if possible without
  loosing state.
*/
void QPEApplication::tryQuit()
{
    /* Vendor: the vanilla "if (activeModalWidget()) return;" early-out is
       REMOVED — the vendor codegen has no QApplication::activeModalWidget()
       call in tryQuit and is exactly 28 bytes smaller. */
#ifndef QT_NO_COP

    {
        QCopEnvelope e( "QPE/System", "closing(QString)" );
        e << d->appName;
    }
#endif
    if ( d->keep_running )
    d->store_widget_rect(d->qpe_main_widget, d->appName);
    processEvents();

    quit();
}

/*!
  \internal
  User initiated quit.  Makes the window 'Go Away'.  If preloaded this means
  hiding the window.  If not it means quitting the application.
  As this is user initiated we don't need to check state.
*/
void QPEApplication::hideOrQuit()
{
    if ( d->keep_running )
    d->store_widget_rect(d->qpe_main_widget, d->appName);
    processEvents();

    // If we are a preloaded application we don't actually quit, so emit
    // a System message indicating we're quasi-closing.
    if ( d->preloaded && d->qpe_main_widget )
#ifndef QT_NO_COP

    {
        QCopEnvelope e("QPE/System", "fastAppHiding(QString)" );
        e << d->appName;
        d->qpe_main_widget->hide();
    }
#endif
    else
        quit();
}

#if (__GNUC__ > 2 )
extern "C" void __cxa_pure_virtual();

void __cxa_pure_virtual()
{
    fprintf( stderr, "Pure virtual called\n");
    abort();

}

#endif


#if defined(OPIE_NEW_MALLOC)

// The libraries with the skiff package (and possibly others) have
// completely useless implementations of builtin new and delete that
// use about 50% of your CPU. Here we revert to the simple libc
// functions.

void* operator new[]( size_t size )
{
    return malloc( size );
}

void* operator new( size_t size )
{
    return malloc( size );
}

void operator delete[]( void* p )
{
    if ( p )
        free( p );
}

void operator delete[]( void* p, size_t /*size*/ )
{
    if ( p )
        free( p );
}

void operator delete( void* p )
{
    if ( p )
        free( p );
}

void operator delete( void* p, size_t /*size*/ )
{
    if ( p )
        free( p );
}

#endif

/*!
  Returns the user's current Document directory. There is a trailing "/".
  .. well, it does now,, and there's no trailing '/'
*/
QString QPEApplication::documentDir()
{
    const char* base = getenv( "HOME");
    if ( base )
        return QString( base ) + "/Documents";

    return QString( "../Documents" );
}

void QPEApplication::reset() {
    // Reconnect to the screen
    qt_screen->disconnect();
    qt_screen->connect( QString::null );

    // Redraw everything
    applyStyle();
}

#if ( QT_VERSION <= 230 ) && !defined(SINGLE_APP)
#include <qwidgetlist.h>
#ifdef QWS
#include <qgfx_qws.h>
extern QRect qt_maxWindowRect;
void qt_setMaxWindowRect(const QRect& r )
{
    qt_maxWindowRect = qt_screen->mapFromDevice( r,
                       qt_screen->mapToDevice( QSize( qt_screen->width(), qt_screen->height() ) ) );
    // Re-resize any maximized windows
    QWidgetList* l = QApplication::topLevelWidgets();
    if ( l ) {
        QWidget * w = l->first();
        while ( w ) {
            if ( w->isVisible() && w->isMaximized() ) {
                w->showMaximized();
            }
            w = l->next();
        }
        delete l;
    }
}

#endif
#endif
