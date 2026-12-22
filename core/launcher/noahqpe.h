/* noahqpe.h - qpe as the app launcher only, for host-native builds
 * (noah-qws; compiled with -DNOAH_QPE_CLIENT): a client of noah-qws's
 * window server, without the device's own server and hardware parts
 * (noahqpe.cpp has the list). */
#ifndef NOAHQPE_H
#define NOAHQPE_H

#ifdef NOAH_QPE_CLIENT
#include <qobject.h>
#include <qstringlist.h>
#include <qcstring.h>

class Launcher;
class DocumentList;
class AppLauncher;

/* The part of Server (server.h) that connects the launcher's pieces. */
class NoahQpe : public QObject
{
    Q_OBJECT
public:
    NoahQpe();
    ~NoahQpe();

    Launcher *gui() const { return m_gui; }

private slots:
    void applicationLaunched( int pid, const QString &app );
    void applicationTerminated( int pid, const QString &app );
    void applicationConnected( const QString &app );

private:
    Launcher *m_gui;
    DocumentList *m_docList;
    AppLauncher *m_appLauncher;
};

/* AppLauncher is about to start @args (program and arguments) from @dir:
 * the program's host path, or null when there is nothing to start - it has
 * no native build (a popup says so), or runs already without having been
 * started by this launcher, and was raised (given the document @doc). */
QCString noahQpeProgram( const QStringList &args, const QString &doc, const QString &dir );
#endif

#endif
