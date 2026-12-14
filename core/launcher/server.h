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
#ifndef DESKTOP_H
#define DESKTOP_H

#include <qwidget.h>
#include <qdatetime.h>

//#include "qcopbridge.h"

class QCopBridge;
class QHostAddress;
class ServiceRequest;
class TempScreenSaverMonitor;
class AppLauncher;
class AppLnkSet;
class StorageInfo;
class SyncDialog;
class DocumentList;
class ServerInterface;
class QueuedRequestRunner;
namespace Opie {
namespace Core {
    class ODeviceButton;
    class OProcess;
}
}

class Server : public QWidget {
    Q_OBJECT
public:
    Server();
    ~Server();

    static bool mkdir(const QString &path);

    void show();

    static bool setKeyboardLayout( const QString &kb );

    // np1000 vendor (add61 RE): Server::tr is NOT declared here — the
    // Q_OBJECT macro's QT_TR_FUNCTION (qobjectdefs.h:51, noahmobile Qt)
    // declares `static QString tr(const char*); static QString tr(const
    // char*, const char*);` for every Q_OBJECT class, and the moc output
    // (moc_server.cpp:54/59) defines them as `qApp->translate("Server",
    // s[, c])` — byte-identical semantics to the vendor's T @0x47f0a0
    // (sret pass-through of translate's buffer). The vendor exports tr
    // because its ORPHANED prepareDirectAccess (restored below) calls it;
    // old-ld exports REFERENCED globals only — an unreferenced moc tr
    // stays symtab-only (that was the 10th vendor-only name's whole
    // story: SyncDialog::tr 1-arg is exported (called in syncdialog.cpp),
    // its 2-arg twin is not, IrServer::tr is not, Server::tr wasn't
    // until prepareDirectAccess came back).

public slots:
    void systemMsg(const QCString &, const QByteArray &);
    void receiveTaskBar(const QCString &msg, const QByteArray &data);
    void terminateServers();
    void pokeTimeMonitors();

private slots:
    //@{
    void startSoundServer();
    void soundServerExited();
    //@}
    void activate(const Opie::Core::ODeviceButton*,bool);
    void syncConnectionClosed( const QHostAddress & );
    void applicationLaunched(int pid, const QString &app);
    void applicationTerminated(int pid, const QString &app);
    void applicationConnected(const QString &app);
    void storageChanged();
    void cancelSync();
    void desktopMessage( const QCString &, const QByteArray & );
    void runDirectAccess();
    void finishedQueuedRequests();

protected:
    void styleChange( QStyle & );
    void timerEvent( QTimerEvent *e );

private:
    void layout();
    void startTransferServer();
    void preloadApps();
    // np1000 vendor (add61 RE): RESTORED — the vendor binary keeps the
    // ORPHANED prepareDirectAccess body (@0x41ad9c: no callers — the
    // vendor's systemMsg dropped the QCop case, add45). As an
    // unreferenced member it is symtab-only in the tree and invisible in
    // the stripped vendor dynsym. Restored because it is the ONLY caller
    // of Server::tr — old-ld exports referenced globals only, so without
    // it the tree cannot export _ZN6Server2trEPKc. postDirectAccess /
    // cardInfoString stay REMOVED (the vendor compiled postDirectAccess
    // EMPTY — no 'Server::postDirectAccess()'/'restartMonitor()'/
    // 'categoriesChanged()' strings in vendor .rodata — and both are
    // symbol-invisible dead members anyway).
    void prepareDirectAccess();
    QString installLocationsString();

    QCopBridge *qcopBridge;
    // np1000 vendor restructure (np1501 RE, 06-opie.md round 27z-add45): the
    // TransferServer/PackageHandler pointer members are REMOVED — the vendor
    // qpe has no TransferServer/PackageHandler classes (transferserver.cpp /
    // packageslave.cpp are not compiled) and the vendor Server ctor/timerEvent
    // member offsets prove it: qcopBridge@0x9c, QDate last_today_show@0xa0
    // (Qt2 QDate is POLYMORPHIC — vptr + jd, 8 bytes), tid_xfer@0xa8. Keeping
    // last_today_show (the vendor kept it: the ctor stores the QDate vtable +
    // QDate::currentDate().jd) and dropping the two pointers reproduces the
    // vendor layout exactly.
    QDate last_today_show;
    int tid_xfer;
    /* ### FIXME two below### */
//    int tid_today;
//    TempScreenSaverMonitor *tsmMonitor;
    StorageInfo *storage;
    SyncDialog *syncDialog;
    AppLauncher *appLauncher;
    DocumentList *docList;
    ServerInterface *serverGui;

    int pendingFlushes;
    bool directAccessRun;
    QueuedRequestRunner *qrr;

    Opie::Core::OProcess *process;
};


#endif // DESKTOP_H

