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
#define QTOPIA_INTERNAL_LANGLIST
// vendor NP1000 code reaches into QPixmap::data (protected); relax access
// for this TU only (layout/codegen unchanged).
#define private public
#define protected public
#include <qpe/qpedebug.h>
#include <qpe/global.h>
#include <qpe/qdawg.h>
#include <qpe/qpeapplication.h>
#include "noahrootfs.h"
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif
#include <qpe/resource.h>
#include <qpe/storage.h>
#include <qpe/applnk.h>
#include <qpe/qcopenvelope_qws.h>
#include <qdatastream.h> // vendor NP1000 setInputMethods
#include <qpe/config.h>

#include <qlabel.h>
#include <qtimer.h>
#include <qmap.h>
#include <qdict.h>
#include <qdir.h>
#include <qmessagebox.h>
#include <qregexp.h>

#include <stdlib.h>
#include <sys/stat.h>
#ifdef NOAH_HOST_ROOTFS
#include <sys/statvfs.h>
#endif
#ifdef _WIN32
#include "noahposix.h"
#endif
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#include <qwindowsystem_qws.h> // for qwsServer
#include <qdatetime.h>
#include <qsortedlist.h>	// not used here; matches gcc's declaration numbering


//#include "quickexec_p.h"

class Emitter : public QObject {
    Q_OBJECT
public:
    Emitter( QWidget* receiver, const QString& document )
    {
    connect(this, SIGNAL(setDocument(const QString&)),
        receiver, SLOT(setDocument(const QString&)));
    emit setDocument(document);
    disconnect(this, SIGNAL(setDocument(const QString&)),
           receiver, SLOT(setDocument(const QString&)));
    }

signals:
    void setDocument(const QString&);
};


class StartingAppList : public QObject {
    Q_OBJECT
public:
    static void add( const QString& name );
    static bool isStarting( const QString name );
private slots:
    void handleNewChannel( const QString &);
private:
    StartingAppList( QObject *parent=0, const char* name=0 ) ;

    QDict<QTime> dict;
    static StartingAppList *appl;
};

StartingAppList* StartingAppList::appl = 0;

StartingAppList::StartingAppList( QObject *parent, const char* name )
    :QObject( parent, name )
{
#if QT_VERSION >= 232 && defined(QWS)
    connect( qwsServer, SIGNAL( newChannel(const QString&)),
         this, SLOT( handleNewChannel(const QString&)) );
#endif
    dict.setAutoDelete( TRUE );
}

void StartingAppList::add( const QString& name )
{
#if QT_VERSION >= 232  && !defined(QT_NO_COP)
    if ( !appl )
    appl = new StartingAppList;
    QTime *t = new QTime;
    t->start();
    appl->dict.insert( "QPE/Application/" + name, t );
#endif
}

bool StartingAppList::isStarting( const QString name )
{
#if QT_VERSION >= 232  && !defined(QT_NO_COP)
    if ( appl ) {
    QTime *t  = appl->dict.find( "QPE/Application/" + name );
    if ( !t )
        return FALSE;
    if ( t->elapsed() > 10000 ) {
        // timeout in case of crash or something
        appl->dict.remove( "QPE/Application/" + name );
        return FALSE;
    }
    return TRUE;
    }
#endif
    return FALSE;
}

void StartingAppList::handleNewChannel( const QString & name )
{
#if QT_VERSION >= 232  && !defined(QT_NO_COP)
    dict.remove( name );
#endif
}

static bool docDirCreated = FALSE;
static QDawg* fixed_dawg = 0;
static QDict<QDawg> *named_dawg = 0;

static QString qpeDir()
{
    QString dir = getenv("OPIEDIR");
    if ( dir.isEmpty() ) dir = "..";
    return dir;
}

static QString dictDir()
{
    return qpeDir() + "/etc/dict";
}

/*!
  \class Global global.h
  \brief The Global class provides application-wide global functions.

  The Global functions are grouped as follows:
  \tableofcontents

  \section1 User Interface

  The statusMessage() function provides short-duration messages to the
  user. The showInputMethod() function shows the current input method,
  and hideInputMethod() hides the input method.

  \section1 Document related

  The findDocuments() function creates a set of \link doclnk.html
  DocLnk\endlink objects in a particular folder.

  \section1 Filesystem related

  Global provides an applicationFileName() function that returns the
  full path of an application-specific file.

  The execute() function runs an application.

  \section1 Word list related

  A list of words relevant to the current locale is maintained by the
  system. The list is held in a \link qdawg.html DAWG\endlink
  (implemented by the QDawg class). This list is used, for example, by
  the pickboard input method.

  The global QDawg is returned by fixedDawg(); this cannot be updated.
  An updatable copy of the global QDawg is returned by addedDawg().
  Applications may have their own word lists stored in \l{QDawg}s
  which are returned by dawg(). Use addWords() to add words to the
  updateable copy of the global QDawg or to named application
  \l{QDawg}s.

  \section1 Quoting

  The shellQuote() function quotes a string suitable for passing to a
  shell. The stringQuote() function backslash escapes '\' and '"'
  characters.

  \section1 Hardware

  The implementation of the writeHWClock() function depends on the AlarmServer
  implementation. If the AlarmServer is using atd the clock will be synced to
  hardware. If opie-alarm is used the hardware clock will be synced before
  suspending the device. opie-alarm is used by iPAQ and Zaurii implementation

  \ingroup qtopiaemb
*/

/*!
  \internal
*/
Global::Global()
{
}

/*!
  Returns the unchangeable QDawg that contains general
  words for the current locale.

  \sa addedDawg()
*/
const QDawg& Global::fixedDawg()
{
    if ( !fixed_dawg ) {
    if ( !docDirCreated )
        createDocDir();

    fixed_dawg = new QDawg;
    QString dawgfilename = dictDir() + "/dawg";
    QString words_lang;
    QStringList langs = Global::languageList();
    for (QStringList::ConstIterator it = langs.begin(); it!=langs.end(); ++it) {
        QString lang = *it;
        words_lang = dictDir() + "/words." + lang;
        QString dawgfilename_lang = dawgfilename + "." + lang;
        if ( QFile::exists(dawgfilename_lang) ||
         QFile::exists(words_lang) ) {
        dawgfilename = dawgfilename_lang;
        break;
        }
    }
    QFile dawgfile(dawgfilename);

    if ( !dawgfile.exists() ) {
        QString fn = dictDir() + "/words";
        if ( QFile::exists(words_lang) )
        fn = words_lang;
        QFile in(fn);
        if ( in.open(IO_ReadOnly) ) {
        fixed_dawg->createFromWords(&in);
        dawgfile.open(IO_WriteOnly);
        fixed_dawg->write(&dawgfile);
        dawgfile.close();
        }
    } else {
        fixed_dawg->readFile(dawgfilename);
    }
    }

    return *fixed_dawg;
}

/*!
  Returns the changeable QDawg that contains general
  words for the current locale.

  \sa fixedDawg()
*/
const QDawg& Global::addedDawg()
{
    return dawg("local");
}

/*!
  Returns the QDawg with the given \a name.
  This is an application-specific word list.

  \a name should not contain "/".
*/
const QDawg& Global::dawg(const QString& name)
{
    createDocDir();
    if ( !named_dawg )
    named_dawg = new QDict<QDawg>;
    QDawg* r = named_dawg->find(name);
    if ( !r ) {
    r = new QDawg;
    named_dawg->insert(name,r);
    QString dawgfilename = applicationFileName("Dictionary", name ) + ".dawg";
    QFile dawgfile(dawgfilename);
    if ( dawgfile.open(IO_ReadOnly) )
        r->readFile(dawgfilename);
    }
    return *r;
}

/*!
  \overload
  Adds \a wordlist to the addedDawg().

  Note that the addition of words persists between program executions
  (they are saved in the dictionary files), so you should confirm the
  words with the user before adding them.
*/
void Global::addWords(const QStringList& wordlist)
{
    addWords("local",wordlist);
}

/*!
  \overload
  Adds \a wordlist to the addedDawg().

  Note that the addition of words persists between program executions
  (they are saved in the dictionary files), so you should confirm the
  words with the user before adding them.
*/
void Global::addWords(const QString& dictname, const QStringList& wordlist)
{
    QDawg& d = (QDawg&)dawg(dictname);
    QStringList all = d.allWords() + wordlist;
    d.createFromWords(all);

    QString dawgfilename = applicationFileName("Dictionary", dictname) + ".dawg";
    QFile dawgfile(dawgfilename);
    if ( dawgfile.open(IO_WriteOnly) ) {
    d.write(&dawgfile);
    dawgfile.close();
    }

    // #### Re-read the dawg here if we use mmap().

    // #### Signal other processes to re-read.
}

/*!
  Returns the full path for the application called \a appname, with the
  given \a filename. Returns QString::null if there was a problem creating
  the directory tree for \a appname.
  If \a filename contains "/", it is the caller's responsibility to
  ensure that those directories exist.
*/
QString Global::applicationFileName(const QString& appname, const QString& filename)
{
    QDir d;
    QString r = getenv("HOME");
    r += "/Applications/";
    if ( !QFile::exists( r ) )
    if ( d.mkdir(r) == false )
        return QString::null;
    r += appname;
    if ( !QFile::exists( r ) )
    if ( d.mkdir(r) == false )
        return QString::null;
    r += "/"; r += filename;
    return r;
}

/*!
  \internal
*/
void Global::createDocDir()
{
    if ( !docDirCreated ) {
    docDirCreated = TRUE;
    mkdir( NOAH_PATH_C( QPEApplication::documentDir().latin1() ), 0755 );
    }
}

/*!
  Displays a status \a message to the user. This usually appears
  in the taskbar for a short amount of time, then disappears.
*/
void Global::statusMessage(const QString& message)
{
#if !defined(QT_NO_COP)
    QCopEnvelope e( "QPE/TaskBar", "message(QString)" );
    e << message;
#endif
}

/*!
  \internal
*/
void Global::applyStyle()
{
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/System", "applyStyle()" );
#else
    ((QPEApplication *)qApp)->applyStyle(); // apply without needing QCop for floppy version
#endif
}

/*!
  \internal
*/
QWidget *Global::shutdown( bool )
{
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/System", "shutdown()" );
#endif
    return 0;
}

/*!
  \internal
*/
QWidget *Global::restart( bool )
{
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/System", "restart()" );
#endif
    return 0;
}

/*!
  Explicitly show the current input method.

  Input methods are indicated in the taskbar by a small icon. If the
  input method is activated (shown) then it takes up some proportion
  of the bottom of the screen, to allow the user to interact (input
  characters) with it.

  \sa hideInputMethod()
*/
void Global::showInputMethod()
{
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/TaskBar", "showInputMethod()" );
#endif
}

/*
  noahmobile NP1000 extensions (vendor) — LED control was stubbed out
  on the np1500/1501 hardware (empty 8-byte functions in the vendor lib).
*/
void Global::OpenLEDLight_Cycle(int)
{
}

void Global::OpenLEDLight_One(int)
{
}

void Global::CloseLEDLight()
{
}

/*
  Fixed NP1000 device info (about box): model, version, revision, serial.
  Always reports success (1).
*/
int Global::Np1000_getDeviceInfo(QString& model, QString& version,
                                 QString& revision, QString& serial)
{
    model = "NP1000";
    version = "V1.00";
    revision = "V1.00";
    serial = "S/N 12345678-12345678";
    return 1;
}

/*
  NP1000 input methods: the "always on" taskbar input-method variant
  (the plain showInputMethod() toggles; this one forces the IME strip
  permanently visible).
*/
void Global::showInputMethodNew()
{
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/TaskBar", "showInputMethodAlwaysOn()" );
#endif
}

/*
  Broadcast the NP1000 input-method flags: (short)m serialized into a
  QByteArray via QDataStream(IO_WriteOnly), sent to QPE/IME as
  "setInputMethods(unsigned short)".
*/
void Global::setInputMethods(ushort m)
{
    QByteArray data;
    QDataStream ds(data, IO_WriteOnly);
    ds << (short)m;
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/IME", "setInputMethods(unsigned short)", data );
#endif
}

/*
  noahmobile NP1000 desktop-background extensions (vendor).

  getDesktopMode() reads Appearance/DesktopTheme and getDesktopBackgroupMode()
  reads DeskTopBackground/LayoutMode (both default -1). Both are 476 B, and
  besides the keys they differ in the overload: getDesktopMode binds the NON-const
  readNumEntry while getDesktopBackgroupMode binds the CONST overload (only
  the GOT-slot immediate differs).

  The background pixmap lives in [DeskTopBackground] of the same config:
  NoBackGroundImage (bool) + ImagePath (string). setDesktopBackgroupPixmap()
  always saves to QPEApplication::qpeDir()+"pics/np1000/defaultbackgroundpixmap.jpg"
  in "PNG" format (vendor .rodata 0x15d588; the .jpg name holds PNG data), records
  that path, and clears the no-background flag; a
  null/zero-width pixmap instead sets NoBackGroundImage=TRUE and returns 1.
  Overload note (same class as the setFileTypeToApp fix): the vendor binds
  the CONST readNumEntry/readBoolEntry/readEntryDirect overloads in
  getDesktopBackgroupMode/getDesktopBackgroupPixmap — the const forms carry
  the `= -1` / `= FALSE` / `= QString::null` defaults while the non-const
  "For compatibility" forms do not, so the 1-arg calls below bind const
  (thin wrappers delegating to the non-const, config.cpp:1029-1032 —
  behavior identical). getDesktopMode keeps the explicit 2-arg form: the
  vendor's getDesktopMode binds the NON-const readNumEntry (the two
  functions are NOT symmetric, though both are 476 B and differ only in the
  GOT-slot immediate).
*/
int Global::getDesktopMode()
{
    Config cfg("qpe", Config::User);
    cfg.setGroup("Appearance");
    return cfg.readNumEntry("DesktopTheme", -1);
}

int Global::getDesktopBackgroupMode()
{
    Config cfg("qpe", Config::User);
    /* np1501 vendor @0x3f4c8: reads [DeskTopBackground] LayoutMode, the key
       setDesktopBackgroupMode() writes (not Appearance/DesktopTheme). */
    cfg.setGroup("DeskTopBackground");
    /* np1501 vendor: 1-arg form — binds the CONST readNumEntry overload
       (vendor @0x3f4c8 calls _ZNK6Config12readNumEntryERK7QStringi; the
       default -1 is the same value the explicit arg passed). */
    return cfg.readNumEntry("LayoutMode");
}

QPixmap Global::getDesktopBackgroupPixmap()
{
    Config cfg("qpe", Config::User);
    cfg.setGroup("DeskTopBackground");
    /* np1501 vendor: 1-arg form — binds the CONST readBoolEntry overload
       (vendor @0x3f6a4 calls _ZNK6Config13readBoolEntryERK7QStringb; the
       default FALSE is the same value the explicit arg passed). */
    if (cfg.readBoolEntry("NoBackGroundImage"))
        return QPixmap(0);
    QString path = cfg.readEntryDirect("ImagePath");
    return QPixmap(path);
}

int Global::setDesktopBackgroupPixmap(const QPixmap& pm)
{
    Config cfg("qpe", Config::User);
    cfg.setGroup("DeskTopBackground");
    if (!pm.data || !pm.data->w) {
        cfg.writeEntry("NoBackGroundImage", TRUE);
        return 1;
    }
    // Vendor 0x3fb8c: QPEApplication::qpeDir() (trailing '/'), not the file-local
    // qpeDir() above (getenv("OPIEDIR"), no trailing '/'), and an explicit
    // QString(const char*) operand (operator+(const QString&, const QString&)).
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/defaultbackgroundpixmap.jpg" );
    cfg.writeEntry("NoBackGroundImage", FALSE);
    cfg.writeEntry("ImagePath", path);
    return pm.save(path, "PNG");    // vendor: PNG data under the .jpg name
}

void Global::setDesktopBackgroupMode(int mode)
{
    Config cfg("qpe", Config::User);
    cfg.setGroup("DeskTopBackground");
    cfg.writeEntry("LayoutMode", mode);
}

/*
  noahmobile NP1000 disk-size extensions (vendor).

  mmc_fat_check: a STATIC Global member returning QString by value
  (return type is not mangled, so the symbol is the natural
  _ZN6Global20Np1000_mmc_fat_checkEv; bin/qpe imports and calls it).
  Decoded from the vendor codegen: the callee C1-constructs the result
  QString directly at the caller's sret pointer (a0) and returns it in
  v0. The vendor source OMITS the final return (control falls off the
  end of the non-void function): on the pX<0 and pX==1&&p5==0 paths the
  sret object is returned unconstructed, and the caller's
  "QString disk = Np1000_mmc_fat_check();" then reads uninitialized
  stack — the vendor lives with that (its getSdSize check is the same
  isNull/isEmpty inline we have).

  It parses /proc/partitions (lines 9..14) for mmcblk0/p1..p5 block
  counts, then picks the SD disk: the first partition present (p1..p4,
  in order) with >= 2 blocks; a partition with exactly 1 block falls
  back to mmcblk0p5 if present; a partition with < 0 blocks (or 1 block
  with no p5) returns nothing; with no partition at all it reports
  "/dev/mmcblk0".

  getUsrDiskSize: the "/dev/ssfdc1" user disk via StorageInfo.
  getSdSize: the mmc disk found by mmc_fat_check.
  Both return 1 and set total/freeSize in bytes; the QString overloads
  reformat MB values ("%1".arg(x/1048576.0, 0, 'f', 2)) around the
  double version's result.
*/


/* Np1000_mmc_fat_check's partition table (block counts from
   /proc/partitions; never reset between calls). Vendor .bss: 40 bytes at
   0x1cf7a0, after Np1000_version_check's buffer (0x1cf6a4) and before
   docDirCreated (0x1cf7c8); only the first six ints are used (2026-12-21).
   The .bss order follows gcc's function emission order; see
   Np1000_version_check below for how the vendor order is obtained. */
struct Np1000MmcParts {
    int mmcblk0;
    int p1;
    int p2;
    int p3;
    int p4;
    int p5;
    int unused[4];      // vendor size, never accessed
};

static Np1000MmcParts s_mmcParts;

QString Global::Np1000_mmc_fat_check()
{
    char line[250];
    char name[100];
    /* Source shape (2026-12-21, now instruction-identical): the memsets come
       before the int initialisers, the loop is a plain while/continue (the
       vendor's second fgets on the "mmcblk0" line is gcc's copy of the loop
       header, not a second call in the source; it was written out with a goto
       before), the line window is `n >= 1 && n <= 8`, and blocks is copied to
       a local before the strcmp chain (the vendor loads it once). */
    memset(line, 0, sizeof(line));
    memset(name, 0, sizeof(name));
    int major = 0, minor = 0, blocks = 0;
    int n = 0;
    FILE* f = fopen("/proc/partitions", "r");
    if (f) {
        while (fgets(line, sizeof(line), f)) {
            n++;
            if (n >= 1 && n <= 8)
                continue;
            if (n >= 15)
                break;
            if (sscanf(line, " %d %d %d %[^\n ]",
                       &major, &minor, &blocks, name) != 4)
                continue;
            if (strcmp(name, "mmcblk0") == 0) {
                s_mmcParts.mmcblk0 = blocks;
                continue;
            }
            if (strncmp(name, "mmcblk0", 7) == 0) {
                int b = blocks;
                if (strcmp(name, "mmcblk0p1") == 0)
                    s_mmcParts.p1 = b;
                else if (strcmp(name, "mmcblk0p2") == 0)
                    s_mmcParts.p2 = b;
                else if (strcmp(name, "mmcblk0p3") == 0)
                    s_mmcParts.p3 = b;
                else if (strcmp(name, "mmcblk0p4") == 0)
                    s_mmcParts.p4 = b;
                else if (strcmp(name, "mmcblk0p5") == 0)
                    s_mmcParts.p5 = b;
            }
        }
        fclose(f);
    }
    if (s_mmcParts.p1 != 0) {
        if (s_mmcParts.p1 >= 2)
            return QString("/dev/mmcblk0p1");
        if (s_mmcParts.p1 == 1 && s_mmcParts.p5 != 0)
            return QString("/dev/mmcblk0p5");
    } else if (s_mmcParts.p2 != 0) {
        if (s_mmcParts.p2 >= 2)
            return QString("/dev/mmcblk0p2");
        if (s_mmcParts.p2 == 1 && s_mmcParts.p5 != 0)
            return QString("/dev/mmcblk0p5");
    } else if (s_mmcParts.p3 != 0) {
        if (s_mmcParts.p3 >= 2)
            return QString("/dev/mmcblk0p3");
        if (s_mmcParts.p3 == 1 && s_mmcParts.p5 != 0)
            return QString("/dev/mmcblk0p5");
    } else if (s_mmcParts.p4 != 0) {
        if (s_mmcParts.p4 >= 2)
            return QString("/dev/mmcblk0p4");
        if (s_mmcParts.p4 == 1 && s_mmcParts.p5 != 0)
            return QString("/dev/mmcblk0p5");
    } else {
        return QString("/dev/mmcblk0");
    }
    /* NOTE: deliberately NO return here. The vendor binary falls off
       the end of this non-void function on the pX<0 and
       pX==1&&p5==0 paths, returning the sret object unconstructed
       (the caller then reads uninitialized stack). Reproduced exactly
       by omitting the return; do not "fix" it. */
#ifdef NOAH_HOST_PORT
    /* Host builds: falling off is undefined to the host compiler (it may
       run into the next function); a null name instead. */
    return QString::null;
#endif
}

/*
  Scans /proc/devices for the "ssfdc" driver: returns 1 when the driver
  is absent (older kernel), 0 when present or when /proc/devices cannot
  be opened.

  Defined after Np1000_mmc_fat_check on purpose (2026-12-21): gcc then
  emits it just before mmc_fat_check, as in the vendor .text (0x3d1a8,
  0x3d290). That puts buf (250 bytes) before s_mmcParts in .bss, as the vendor
  has them (0x1cf6a4, 0x1cf7a0): buf is padded to 252, docDirCreated
  follows s_mmcParts, and global.o's .bss is 0x150 like the vendor's
  (0x140, 16 bytes short, with the other order).
*/
int Global::Np1000_version_check()
{
    FILE* f = fopen("/proc/devices", "r");
    if (!f)
        return 0;
    static char buf[250];
    while (fgets(buf, sizeof(buf), f)) {
        if (strstr(buf, "ssfdc")) {
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}


#ifdef NOAH_HOST_ROOTFS
/* Host builds: the file system the device directory is on. */
static int noahDiskSize(const char* dir, double& total, double& freeSize)
{
    struct statvfs s;
    if (statvfs(NOAH_PATH_C(dir), &s) != 0)
        return 0;
    total = (double)s.f_blocks * s.f_frsize;
    freeSize = (double)s.f_bavail * s.f_frsize;
    return 1;
}
#endif

int Global::Np1000_getUsrDiskSize(double& total, double& freeSize)
{
#ifdef NOAH_HOST_ROOTFS
    return noahDiskSize("/mnt/UsrDisk", total, freeSize);
#endif
    StorageInfo si;
    si.update();
    const FileSystem* fs = si.fileSystemOf_disk("/dev/ssfdc1");
    if (fs) {
        total = (double)fs->totalBlocks() * fs->blockSize();
        freeSize = (double)fs->availBlocks() * fs->blockSize();
        return 1;
    }
    return 0;
}

int Global::Np1000_getUsrDiskSize(QString& total, QString& freeSize)
{
    double t, f;
    int r = Np1000_getUsrDiskSize(t, f);
    /* Vendor computes the MB conversion BEFORE the QString("%1")
       temporary is constructed (the result lives in callee-saved
       f20/f21 across the ctor call) — bind it to a local. */
    double td = t / (1024.0 * 1024.0);
    total = QString("%1").arg(td, 0, 'f', 2);
    double fd = f / (1024.0 * 1024.0);
    freeSize = QString("%1").arg(fd, 0, 'f', 2);
    return r;
}

int Global::Np1000_getSdSize(double& total, double& freeSize)
{
#ifdef NOAH_HOST_ROOTFS
    /* a card is in if there is something in /mnt/mmc */
    return QDir("/mnt/mmc").count() > 2
        ? noahDiskSize("/mnt/mmc", total, freeSize) : 0;
#endif
    StorageInfo si;
    si.update();
    /* Direct initialization: gcc constructs the return value directly
       into disk (sret), so there is NO default construction of disk —
       matching the vendor, which has no shared_null init here. On the
       vendor's unconstructed-return paths disk holds stack garbage;
       the isNull()/isEmpty() check below then reads it, exactly as
       the vendor binary does. */
    QString disk = Np1000_mmc_fat_check();
    if (disk.isNull() || disk.isEmpty())
        return 0;
    const FileSystem* fs = si.fileSystemOf_disk(disk);
    if (fs) {
        total = (double)fs->totalBlocks() * fs->blockSize();
        freeSize = (double)fs->availBlocks() * fs->blockSize();
        return 1;
    }
    return 0;
}

int Global::Np1000_getSdSize(QString& total, QString& freeSize)
{
    double t, f;
    int r = Np1000_getSdSize(t, f);
    double td = t / (1024.0 * 1024.0);
    total = QString("%1").arg(td, 0, 'f', 2);
    double fd = f / (1024.0 * 1024.0);
    freeSize = QString("%1").arg(fd, 0, 'f', 2);
    return r;
}

/* noahmobile NP1000 vendor addition (decoded from libqpe.so.1.5.0):
   Np1000_getDiskSize is a FREE function (xLab's global.h declares a
   Global member of the same name, but the vendor np1501 symbol is
   _Z18Np1000_getDiskSizeR7QStringS0_S0_S0_ — no Global:: mangling).
   No vendor binary imports it (dead export), but it is reproduced for
   completeness.

   The vendor's local static helper (@0x41a50, no dynsym entry) converts
   one disk's block counts to KB with a peculiar, fully preserved
   arithmetic:

       k = blkSize / 1024            (truncating idiom: bltz -> +1023, sra)
       d = 1024 / blkSize            (checked div; traps on blkSize == 0)
       if (k == 0) { if (d != 0) k = 1; else d = 1; }   // k stays 0 if d==0
       else if (d == 0) d = 1;
       total = k * totalBlks / d     (32x32 mult + checked div)
       avail = k * availBlks / d
       used  = total - avail         (total RELOADED from memory)

   For power-of-two blkSize this equals totalBlks*blkSize/1024; the
   k/d clamps repair the truncations (k==0 when blkSize<1024, d==0 when
   blkSize>1024). The (k==0 && d==0) arm is unreachable (k==0 needs
   |blkSize|<1024, d==0 needs |blkSize|>1024) but is emitted verbatim.
   FileSystem has no vtable: fsdisk@0 fspath@4 humanname@8 blkSize@12
   totalBlks@16 availBlks@20 — the helper loads the members directly.

   getDiskSize itself: StorageInfo si; si.update(); six helper calls
   (mtdblock0..4 + ssfdc1); three "%1".arg(x/1024, 0, 'f', 2) results
   (x/1024 again the truncating idiom) assigned to params 2/3/4; param 1
   is NEVER written (a0 dies unsave'd in the prologue); always returns 1.
   Aggregates: q2 = sum(total, mtd0..3); q3 = total(mtd4)+total(ssfdc1);
   q4 = avail(mtd4)+avail(ssfdc1). The helper's bool result is discarded
   at every call site (stored then dropped). */

static bool np1000_diskSizeOf(StorageInfo& si, const char* disk,
                              long& total, long& avail, long& used)
{
    const FileSystem* fs = si.fileSystemOf_disk(disk);
    if (!fs) {
        total = 0;
        avail = 0;
        used = 0;
        return false;
    }
    long blk = fs->blockSize();
    long k = blk / 1024;
    long d = 1024 / blk;
    if (k == 0)
        k = 1;
    if (d == 0)
        d = 1;
    total = k * fs->totalBlocks() / d;
    avail = k * fs->availBlocks() / d;
    used = total - avail;
    return true;
}

int Np1000_getDiskSize(QString& q1, QString& q2, QString& q3, QString& q4)
{
    StorageInfo si;
    si.update();
    long t0, a0, u0;
    long t1, a1, u1;
    long t2, a2, u2;
    long t3, a3, u3;
    long t4, a4, u4;
    long t5, a5, u5;
    np1000_diskSizeOf(si, "/dev/mtdblock0", t0, a0, u0);
    np1000_diskSizeOf(si, "/dev/mtdblock1", t1, a1, u1);
    np1000_diskSizeOf(si, "/dev/mtdblock2", t2, a2, u2);
    np1000_diskSizeOf(si, "/dev/mtdblock3", t3, a3, u3);
    np1000_diskSizeOf(si, "/dev/mtdblock4", t4, a4, u4);
    np1000_diskSizeOf(si, "/dev/ssfdc1", t5, a5, u5);
    long sys = t0 + t1 + t2 + t3;
    long usr = t4 + t5;
    long fre = a4 + a5;
    double ds = sys / 1024;
    double du = usr / 1024;
    double df = fre / 1024;
    q2 = QString("%1").arg(ds, 0, 'f', 2);
    q3 = QString("%1").arg(du, 0, 'f', 2);
    q4 = QString("%1").arg(df, 0, 'f', 2);
    return 1;
}

/* noahmobile NP1000 vendor addition (decoded from libqpe.so.1.5.0 @0x40ddc;
   imported by bin/qpe): re-reads the screensaver intervals from the "apm"
   user config, group [Battery], and reprograms QWSServer.
   Vendor quirks preserved verbatim:
   - readNumEntry("Suspend", 0)'s result is DISCARDED.
   - The ms[0]/ms[2] stores land in branch DELAY SLOTS in the vendor binary
     (unconditional — reading the raw code as straight-line misses this).
   - eventBlockLevel passed explicitly as 0; dim==0 && lightoff==0 uses the
     single-interval setter with 0. Always returns 1. */
/* (2026-12-21) emu.py (16 random seeds): 0 mismatching (coverage 90 %); the same run with
   Dim 600 -> 601: 16 of 16 mismatching (negative control). */
int Global::Np1000_restartScreenSaver()
{
    Config cfg( "apm", Config::User );
    cfg.setGroup( "Battery" );
    int dim = cfg.readNumEntry( "Dim", 600 );
    int lightoff = cfg.readNumEntry( "LightOff", 150 );
    cfg.readNumEntry( "Suspend", 0 );    // vendor: result unused

    int ms[3];
    ms[0] = QMAX( lightoff * 1000, 100 );
    ms[1] = QMAX( dim * 1000, 100 );
    ms[2] = 0;
    if ( dim == 0 && lightoff == 0 )
        QWSServer::setScreenSaverInterval( 0 );
    else
        QWSServer::setScreenSaverIntervals( ms, 0 );
    return 1;
}

/* noahmobile vendor addition (decoded from libqpe.so.1.5.0 @0x3ed6c, target
   size-exact 0x580): writes the BlueStorm theme defaults into the [Appearance]
   group of the user qpe config. The last key is "DesktopTabBlueValue"
   (@0x15D524; an old note called this reference corrupted, a misread). */
void Global::setDefaultBlueStormStyle()
{
    Config cfg( "qpe", Config::User );
    cfg.setGroup( "Appearance" );
    cfg.writeEntry( "Decoration", "libbluestorm.so" );
    cfg.writeEntry( "LeftHand", false );
    cfg.writeEntry( "Style", "libtheme.so" );
    cfg.writeEntry( "rotatedir", 0 );
    cfg.writeEntry( "TimeForeColor", "FFFFFF" );
    cfg.writeEntry( "DesktopTabRedValue", 255 );
    cfg.writeEntry( "DesktopTabGreenValue", 255 );
    cfg.writeEntry( "DesktopTabBlueValue", 255 );
}

/* noahmobile vendor addition (decoded from libqpe.so.1.5.0 @0x421c0, target
   size 0x6d4): rewrites the [MineType] group (vendor typo preserved!) of the
   "Resourcemanager" user config for a list of file types.
   *it on both branches: the vendor computes the node's data address
   (addiu a1,s6,8) in the delay slot of the beqz on b @0x42530. (Corrected
   2026-12-19: this was read as an uninitialized pointer in the else
   branch, a delay-slot misread.) Source shape (2026-12-21, now identical):
   the list copy is declared before cfg (copied first, destroyed after
   ~Config), and *it is used directly (no pointer local).
   Loop = QStringList::Iterator (begin()/end() DETACH per Qt2 — end() in the
   loop condition re-runs the detach check every iteration, exactly as the
   vendor code does). */
void Global::setFileTypeToApp( const QStringList& fileTypes, const QString& app, bool b )
{
    QStringList types = fileTypes;
    Config cfg( "Resourcemanager", Config::User );
    cfg.setGroup( "MineType" );
    for ( QStringList::Iterator it = types.begin(); it != types.end(); ++it ) {
        if ( b ) {
            cfg.writeEntry( (*it).lower(), app );
        } else {
            /* np1501 vendor: 1-arg form — binds the CONST readEntryDirect
               overload (the only one with a `= QString::null` default), which
               is a thin wrapper delegating to the non-const. Vendor setFileTypeToApp
               @0x421c0 calls const _ZNK6Config15readEntryDirectE @0xa9d20; the
               2-arg `(*tp, QString::null)` form binds the non-const overload
               instead (@0xa8ed0 in ours). Semantically identical (const wraps
               non-const); matches the vendor's call target. */
            QString existing = cfg.readEntryDirect( *it );
            if ( !existing.isNull() && !existing.isEmpty() )
                cfg.writeEntry( (*it).lower(), app );
        }
    }
}

/*!
  Explicitly hide the current input method.

  The current input method is still indicated in the taskbar, but no
  longer takes up screen space, and can no longer be interacted with.

  \sa showInputMethod()
*/
void Global::hideInputMethod()
{
#if !defined(QT_NO_COP)
    QCopChannel::send( "QPE/TaskBar", "hideInputMethod()" );
#endif
}

/*!
  \internal
*/
bool Global::isBuiltinCommand( const QString &name )
{
    if(!builtin)
    return FALSE; // yes, it can happen
    for (int i = 0; builtin[i].file; i++) {
    if ( builtin[i].file == name ) {
        return TRUE;
    }
    }
    return FALSE;
}

Global::Command* Global::builtin=0;
QGuardedPtr<QWidget> *Global::running=0;

/*!
  \class Global::Command
  \brief The Global::Command class is internal.
  \internal
*/

/*!
  \internal
*/
void Global::setBuiltinCommands( Command* list )
{
    if ( running )
    delete [] running;

    builtin = list;
    int count = 0;
    if (!builtin)
    return;
    while ( builtin[count].file )
    count++;

    running = new QGuardedPtr<QWidget> [ count ];
}

/*!
  \internal
*/
void Global::setDocument( QWidget* receiver, const QString& document )
{
    Emitter emitter(receiver,document);
}

/*!
  \internal
*/
bool Global::terminateBuiltin( const QString& n )
{
    if (!builtin)
    return FALSE;
    for (int i = 0; builtin[i].file; i++) {
    if ( builtin[i].file == n ) {
        delete running[i];
        return TRUE;
    }
    }
    return FALSE;
}

/*!
  \internal
*/
void Global::terminate( const AppLnk* app )
{
    //if ( terminateBuiltin(app->exec()) ) return; // maybe? haven't tried this

#ifndef QT_NO_COP
    QCString channel = "QPE/Application/" + app->exec().utf8();
    if ( QCopChannel::isRegistered(channel) ) {
    QCopEnvelope e(channel, "quit()");
    }
#endif
}

/*!
  Low-level function to run command \a c.

  \warning Do not use this function. Use execute instead.

  \sa execute()
*/
void Global::invoke(const QString &c)
{
    // Convert the command line in to a list of arguments
    QStringList list = QStringList::split(QRegExp("  *"),c);

#if !defined(QT_NO_COP)
    QString ap=list[0];
    // see if the application is already running
    // XXX should lock file /tmp/qcop-msg-ap
    if ( QCopChannel::isRegistered( ("QPE/Application/" + ap).latin1() ) ) {
    // If the channel is already register, the app is already running, so show it.
    { QCopEnvelope env( ("QPE/Application/" + ap).latin1(), "raise()" ); }

    //QCopEnvelope e("QPE/System", "notBusy(QString)" );
    //e << ap;
    return;
    }
    // XXX should unlock file /tmp/qcop-msg-ap
    //see if it is being started
    if ( StartingAppList::isStarting( ap ) ) {
        // FIXME take it out for now, since it leads to a much to short showing of wait if
        // some entry is clicked.
        // Real cause is that ::execute is called twice for document tab. But it would need some larger changes
        // to fix that, and with future syncs with qtopia 1.6 it will change anyway big time since somebody there
        // had the idea that an apploader belongs to the launcher ...
    //QCopEnvelope e("QPE/System", "notBusy(QString)" );
    //e << ap;
    return;
    }

#endif

#ifdef QT_NO_QWS_MULTIPROCESS
    QMessageBox::warning( 0, "Error", "Could not find the application " + c, "Ok", 0, 0, 0, 1 );
#else

    QStrList slist;
    unsigned int j;
    for ( j = 0; j < list.count(); j++ )
    slist.append( list[j].utf8() );

    const char **args = new const char *[slist.count() + 1];
    for ( j = 0; j < slist.count(); j++ )
    args[j] = slist.at(j);
    args[j] = NULL;

#if !defined(QT_NO_COP)
    // an attempt to show a wait...
    // more logic should be used, but this will be fine for the moment...
    /* np1501 vendor (decoded from libqpe.so.1.5.0 Global::invoke @0x460f0):
       the busy message carries the app name — "busy(QString)". The
       envelope is NAMED (function scope: its dtor runs at the
       if(success)/else merge, after StartingAppList::add /
       QMessageBox::warning; reverse-destruction order puts it before
       the QStrList dtor). The operand is QString(args[0]) built
       explicitly (operator<<(QString const&) free function — NOT
       QDataStream::operator<<(const char*), which writes a different
       wire format). */
    QCopEnvelope env( "QPE/System", "busy(QString)" );
    env << QString( args[0] );
#endif

#ifdef HAVE_QUICKEXEC
#ifdef Q_OS_MACX
    QString libexe = qpeDir()+"/binlib/lib"+args[0] + ".dylib";
#else
    QString libexe = qpeDir()+"/binlib/lib"+args[0] + ".so";
#endif
    qDebug("libfile = %s", libexe.latin1() );
    if ( QFile::exists( libexe ) ) {
    qDebug("calling quickexec %s", libexe.latin1() );
    quickexecv( libexe.utf8().data(), (const char **)args );
    } else
#endif
    {
        bool success = false;
        int pfd [2];
        if ( ::pipe ( pfd ) < 0 )
            pfd [0] = pfd [1] = -1;

#ifdef _WIN32
        /* no fork(): starts it, or says at once that it cannot */
        pid_t pid = noah_spawn ( qpeDir ( ) + "/bin/" + args [0], (char * const *) args );
#else
        pid_t pid = ::fork ( );
#endif

        if ( pid == 0 ) { // child
            for ( int fd = 3; fd < 100; fd++ ) {
                if ( fd != pfd [1] )
                    ::close ( fd );
            }
            ::setpgid ( ::getpid ( ), ::getppid ( ));

            // Closing of fd[1] indicates that the execvp succeeded!
            if ( pfd [1] >= 0 )
                ::fcntl ( pfd [1], F_SETFD, FD_CLOEXEC );

            // Try bindir first, so that foo/bar works too
            ::execv ( qpeDir ( ) + "/bin/" + args [0], (char * const *) args );
            ::execvp ( args [0], (char * const *) args );

            char resultByte = 1;
            if ( pfd [1] >= 0 )
                ::write ( pfd [1], &resultByte, 1 );
            ::_exit ( -1 );
        }
        else if ( pid > 0 ) {
            success = true;

            if ( pfd [1] >= 0 )
                ::close ( pfd [1] );
            if ( pfd [0] >= 0 ) {
                while ( true ) {
                    char resultByte;
                    int n = ::read ( pfd [0], &resultByte, 1 );
                    if ( n == 1 ) {
                        success = false;
                        break;
                    }
                    if (( n == -1 ) && (( errno == ECHILD ) || ( errno == EINTR )))
                        continue;

                    break; // success
                }
                ::close ( pfd [0] );
            }
        }
        if ( success )
            StartingAppList::add( list[0] );
        else
            QMessageBox::warning( 0, "Error", "Could not start the application " + c, "Ok", 0, 0, 0, 1 );
    }
#endif //QT_NO_QWS_MULTIPROCESS
}

/*!
  Executes the application identfied by \a c, passing \a
  document if it isn't null.

  Note that a better approach might be to send a QCop message to the
  application's QPE/Application/\e{appname} channel.
*/
void Global::execute( const QString &c, const QString& document )
{
#ifdef NOAH_HOST_ROOTFS
    if ( !noahCanExecute( c ) )
	return;
#endif
    // ask the server to do the work
#if !defined(QT_NO_COP)
    if ( document.isNull() ) {
        QCopEnvelope e( "QPE/System", "execute(QString)" );
        e << c;
    } else {
        QCopEnvelope e( "QPE/System", "execute(QString,QString)" );
        e << c << document;
    }
#endif
    return;
}

/* np1501 vendor additions (decoded from libqpe.so.1.5.0 @0x3e604/@0x3eb4c):
   byte-for-byte copies of Global::execute()'s body; only the qcop message
   names differ. xxExecute's two-arg message has a vendor typo ("xxEexecute")
   which must be preserved for bit-exactness. */
void Global::xxExecute( const QString &c, const QString& document )
{
#ifdef NOAH_HOST_ROOTFS
    if ( !noahCanExecute( c ) )
	return;
#endif
    // ask the server to do the work
#if !defined(QT_NO_COP)
    if ( document.isNull() ) {
        QCopEnvelope e( "QPE/System", "xxExecute(QString)" );
        e << c;
    } else {
        QCopEnvelope e( "QPE/System", "xxEexecute(QString,QString)" );
        e << c << document;
    }
#endif
    return;
}

void Global::exappExecute( const QString &c, const QString& document )
{
    // ask the server to do the work
#if !defined(QT_NO_COP)
    if ( document.isNull() ) {
        QCopEnvelope e( "QPE/System", "exappExecute(QString)" );
        e << c;
    } else {
        QCopEnvelope e( "QPE/System", "exappExecute(QString,QString)" );
        e << c << document;
    }
#endif
    return;
}

/*!
  Returns the string \a s with the characters '\', '"', and '$' quoted
  by a preceeding '\'.

  \sa stringQuote()
*/
QString Global::shellQuote(const QString& s)
{
    QString r="\"";
    for (int i=0; i<(int)s.length(); i++) {
    char c = s[i].latin1();
    switch (c) {
        case '\\': case '"': case '$':
        r+="\\";
    }
    r += s[i];
    }
    r += "\"";
    return r;
}

/*!
  Returns the string \a s with the characters '\' and '"' quoted by a
  preceeding '\'.

  \sa shellQuote()
*/
QString Global::stringQuote(const QString& s)
{
    QString r="\"";
    for (int i=0; i<(int)s.length(); i++) {
    char c = s[i].latin1();
    switch (c) {
        case '\\': case '"':
        r+="\\";
    }
    r += s[i];
    }
    r += "\"";
    return r;
}

/*!
  Finds all documents on the system's document directories which
  match the filter \a mimefilter, and appends the resulting DocLnk
  objects to \a folder.
*/
void Global::findDocuments(DocLnkSet* folder, const QString &mimefilter)
{
    QString homedocs = QString(getenv("HOME")) + "/Documents";
    DocLnkSet d(homedocs,mimefilter);
    folder->appendFrom(d);
    /** let's do intellegint way of searching these files
     *  a) the user don't want to check mediums global
     *  b) the user wants to check but use the global options for it
     *  c) the user wants to check it but not this medium
     *  d) the user wants to check and this medium as well
     *
     *  In all cases we need to apply a different mimefilter to
     *  the medium.
     *  a) mimefilter.isEmpty() we need to apply the responding filter
     *     either the global or the one on the medium
     *
     *  b) mimefilter is set to an application we need to find out if the
     *     mimetypes are included in the mime mask of the medium
     */
    StorageInfo storage;
    const QList<FileSystem> &fs = storage.fileSystems();
    QListIterator<FileSystem> it ( fs );
    for ( ; it.current(); ++it ) {
      if ( (*it)->isRemovable() ) { // let's find out  if we should search on it
        // this is a candidate look at the cf and see if we should search on it
        QString path = (*it)->path();
        Config conf((*it)->path() + "/.opiestorage.cf", Config::File );
        conf.setGroup("main");
        if (!conf.readBoolEntry("check",true)) {
            continue;
        }
        conf.setGroup("subdirs");
        if (conf.readBoolEntry("wholemedia",true)) {
            DocLnkSet ide( path,mimefilter);
            folder->appendFrom(ide);
        } else {
            QStringList subDirs = conf.readListEntry("subdirs",':');
            if (subDirs.isEmpty()) {
                subDirs.append("Documents");
            }
            for (unsigned c = 0; c < subDirs.count();++c) {
                DocLnkSet ide( path+"/"+subDirs[c], mimefilter );
                folder->appendFrom(ide);
            }
        }
      } else if ( (*it)->disk() == "/dev/mtdblock6" || (*it)->disk() == "tmpfs" ) {
    QString path = (*it)->path() + "/Documents";
    DocLnkSet ide( path, mimefilter );
    folder->appendFrom(ide);
      }
    }
}

QStringList Global::languageList()
{
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0x44860, 0xa64):
       when the app is launched as <qpeDir>/bin/qpe, the QPELANG
       environment variable overrides LANG. */
    QString lang;
    if ((QPEApplication::qpeDir() + "bin/qpe").compare(qApp->argv()[0]) == 0)
        lang = getenv("QPELANG");
    else
        lang = getenv("LANG");
    QStringList langs;
    langs.append(lang);
    int i  = lang.find(".");
    if ( i > 0 )
    lang = lang.left( i );
    i = lang.find( "_" );
    if ( i > 0 )
    langs.append(lang.left(i));
    return langs;
}

QStringList Global::helpPath()
{
    QString qpeDir = QPEApplication::qpeDir();
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0x474d8, 0x19a8):
       exappDir() is fetched up-front and EVERY language entry is
       appended twice — once under qpeDir (vanilla), once under
       exappDir (vendor addition; the exappDir-based external apps
       carry their own help trees). */
    QString exappDir = QPEApplication::exappDir();
    QStringList path;
    QStringList langs = Global::languageList();
    for (QStringList::ConstIterator it = langs.fromLast(); it!=langs.end(); --it) {
    QString lang = *it;
    if ( !lang.isEmpty() ) {
        path += qpeDir + "/help/" + lang + "/html";
        path += exappDir + "/help/" + lang + "/html";
    }
    }
    path += qpeDir + "/pics";
    path += qpeDir + "/help/html";
    /* we even put english into the en dir so try it as fallback as well for opie */
    path += qpeDir + "/help/en/html";
    path += qpeDir + "/docs";


    return path;
}


#include "global.moc"
