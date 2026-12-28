// acwidget.h: what CrazyWidget, ListenWidget and DialogWidget have in common
#ifndef ACWIDGET_H
#define ACWIDGET_H

#ifdef NOAH_HOST_PORT
#include <unistd.h>
#include <qpe/noahresize.h>
class CSysThread;
/* The windows' threads: one lock (libOSAL's noahgui.h) lets only one of the thread and the
 * program's main thread run.  It changes hands in usleep() and while the main thread waits for
 * events.  In the main thread usleep() with the state VP_STOPPED waits until the thread has
 * ended; the vendor hoped for that. */
void acInit();
void acSleep( unsigned long us );
void acStart( CSysThread *thread );     // from the thread itself: runs it again at its end
bool acStopped();
#define usleep(us) acSleep( us )
#endif

/* The place of the text in a window: 4, 4 and this size */
#ifdef NOAH_HOST_RESIZE
int acTextWidth();
int acTextHeight();
void acResize();                        // the window has another size
#define AC_W acTextWidth()
#define AC_H acTextHeight()

/* The buttons spread over the lower edge, the text and the scroll bar get the rest. */
inline void acLayout( NoahStretch &s, QWidget *w, QWidget *scroll )
{
    noahOwnLayout( w );
    s.repeatRow( 100 );
    s.repeatColumn( 0, 188, 160 );
    for ( int x = 39; x < 300; x += 40 )
        s.repeatColumn( 188, 214, x );
    s.stretch( scroll );
}
#else
#define AC_W 294
#define AC_H 184
#endif

// The pictures of the buttons: normal, pressed, disabled. In every object that uses one of
// them, as in the vendor's.
static const struct {
    char play[3][20];
    char pause[3][20];
    char stop[3][20];
    char b[3][20];
    char ab[3][20];
    char a[3][20];
    char converse[3][20];
    char eng[3][20];
    char chi[3][20];
    char act[3][20];
    char follow[3][20];
    char readagain[3][20];
    char font[3][20];
    char times3[3][20];
    char inorder[3][20];
    char disorder[3][20];
    char repeat[3][20];
    char foreign[3][20];
    char chi_eng[3][20];
    char original[3][20];
    char button[3][20];
    char volume[3][20];
    char chi_for[3][20];
    char back[20];
} acPictures = {
    { "play.png", "play_clk.png", "play_gry.png" },
    { "pause.png", "pause_clk.png", "pause_gry.png" },
    { "stop.png", "stop_clk.png", "stop_gry.png" },
    { "b.png", "b_clk.png", "b_gry.png" },
    { "ab.png", "ab_clk.png", "ab_gry.png" },
    { "a.png", "a_clk.png", "a_gryv" },         // RE: vendor bug: no such file
    { "converse.png", "converse_clk.png", "converse_gry.png" },
    { "eng.png", "eng_clk.png", "eng_gry.png" },
    { "chi.png", "chi_clk.png", "chi_gry.png" },
    { "act.png", "act_clk.png", "act_gry.png" },
    { "follow.png", "follow_clk.png", "follow_gry.png" },
    { "readagain.png", "readagain_clk.png", "readagain_gry.png" },
    { "font.png", "font_clk.png", "font_gry.png" },
    { "3times.png", "3times_clk.png", "3times_gry.png" },
    { "inorder.png", "inorder_clk.png", "inorder_gry.png" },
    { "disorder.png", "disorder_clk.png", "disorder_gry.png" },
    { "repeat.png", "repeat_clk.png", "repeat_gry.png" },
    { "foreign.png", "foreign_clk.png", "foreign_gry.png" },
    { "chi_eng.png", "chi_eng_clk.png", "chi_eng_gry.png" },
    { "original.png", "original_clk.png", "original_gry.png" },
    { "button.png", "button_clk.png", "button_gry.png" },
    { "volume.png", "volume_clk.png", "volume_gry.png" },
    { "chi_for.png", "chi_for_clk.png", "chi_for_gry.png" },
    "bg.png"
};
#define AC_PICTURES(name) acPictures.name[0], acPictures.name[1], acPictures.name[2]

// RE: vendor bug: only the size of a pointer, not the text
#define AC_NOHINT memset( m_tVntPlay.hint, 0, sizeof( char * ) )

// events of mainProc() (another thread) to its window
enum { AC_DRAW = 1001, AC_SCROLL = 1002 };
#define AC_POST(type) QApplication::postEvent( this, new QCustomEvent( type ) )

// iCurSelBn, the button that is down; the tables have the enabled buttons for each
enum { AC_PLAY, AC_STOP, AC_READ, AC_ACT, AC_REREAD, AC_ORDER };
enum { AC_REPEAT = 3, AC_AB = 4 };      // ListenWidget

#define AC_LOG(file, function, line) \
    printf( "***liuyx***filenameis:%s;functionname is:%s; line:%d\n", file, function, line )

#endif
