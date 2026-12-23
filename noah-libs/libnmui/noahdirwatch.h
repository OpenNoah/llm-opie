/* noahdirwatch.h - the file dialogs' watch on their directory (dnotify), for
 * host-native builds (noah-qws, -DNOAH_HOST_PORT).
 *
 * The vendor's rebuild the list inside the signal handler, wherever the
 * program is: a crash now and then when a file appears.  Here the handler
 * writes to a pipe and the event loop refreshes the list, not while a dialog
 * or a menu over it may need the selected item. */
#ifndef NOAHDIRWATCH_H
#define NOAHDIRWATCH_H
#if defined( NOAH_HOST_PORT ) && !defined( _WIN32 )
#define NOAH_DIR_WATCH
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <qapplication.h>
#include <qsocketnotifier.h>

static int noahDirPipe[2] = { -1, -1 };
static int noahDirFd = -1;

static void noahDirSignal( int, siginfo_t *, void * )
{
	const int e = errno;
	if ( write( noahDirPipe[1], "", 1 ) < 0 )
		;				// full: enough of them
	errno = e;
}

class NoahDirWatch : public QSocketNotifier
{
public:
	/* parent: the dialog; refresh() refreshes its list. */
	NoahDirWatch( QWidget * parent, void (*refresh)() )
		: QSocketNotifier( openPipe(), Read, parent ), m_refresh( refresh )
	{
		struct sigaction sa;
		sa.sa_sigaction = noahDirSignal;
		sigemptyset( &sa.sa_mask );
		sa.sa_flags = SA_SIGINFO | SA_RESTART;
		sigaction( SIGRTMIN + 1, &sa, 0 );
	}
	/* Instead of open() without close(). */
	static int openDir( const char * path )
	{
		if ( noahDirFd >= 0 )
			::close( noahDirFd );
		return noahDirFd = ::open( path, O_RDONLY | O_CLOEXEC );
	}
	bool event( QEvent * e )
	{
		if ( e->type() == QEvent::SockAct ) {
			char buf[64];
			while ( read( noahDirPipe[0], buf, sizeof( buf ) ) == (int) sizeof( buf ) )
				;
		} else if ( e->type() == QEvent::Timer ) {
			killTimers();
		} else {
			return QSocketNotifier::event( e );
		}
		QWidget * modal = QApplication::activeModalWidget();
		if ( QApplication::activePopupWidget() || ( modal && modal != parent() ) ) {
			killTimers();
			startTimer( 300 );
		} else {
			m_refresh();
		}
		return TRUE;
	}

private:
	static int openPipe()
	{
		if ( noahDirPipe[0] < 0 && pipe2( noahDirPipe, O_NONBLOCK | O_CLOEXEC ) != 0 )
			noahDirPipe[0] = -1;
		return noahDirPipe[0];
	}
	void (*m_refresh)();
};
#endif
#endif
