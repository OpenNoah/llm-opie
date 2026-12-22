/*
 * autoscreen.cpp: AutoScreen, the page-by-page reader (see autoscreen.h).
 * Reconstructed from the vendor library (NP1501).
 */
#include <dlfcn.h>
#include <qtimer.h>
#include <qscrollbar.h>
#include "autoscreen.h"
#include <qpe/noahrootfs.h>
#include "nmqtextview.h"
#include "nmqrichtext_p.h"

typedef int (*TTSGetCurrentStateFn)();

/* One object: the vendor addresses the handle as the function pointer + 4. */
static struct {
    TTSGetCurrentStateFn getCurrentState;
    void *lib;
} s_tts;

void AutoScreen::stopTimer()
{
    if ( m_timer )
        m_timer->stop();
    if ( m_view )
        m_view->setVScrollBarMode( QScrollView::Auto );
}

int dl_TTS_GetCurrentState()
{
    if ( !s_tts.getCurrentState ) {
        void *lib = s_tts.lib;
        if ( !lib ) {
            lib = dlopen( NOAH_PATH_C( "/opt/QtPalmtop/lib/libTTS.so" ), RTLD_LAZY );
            s_tts.lib = lib;
            if ( !lib )
                return -1;
        }
        s_tts.getCurrentState = (TTSGetCurrentStateFn)dlsym( lib, "TTS_GetCurrentState" );
        if ( !s_tts.getCurrentState )
            return -1;
    }
    return s_tts.getCurrentState();
}

AutoScreen::~AutoScreen()
{
    if ( m_timer ) {
        delete m_timer;
        m_timer = 0;
    }
    ttsfunc_dlclose();
}

/* Not identical: the vendor has the function's end twice. */
bool ttsfunc_dlclose()
{
    if ( !s_tts.lib )
        return TRUE;
    if ( dlclose( s_tts.lib ) == 0 ) {
        s_tts.getCurrentState = 0;
        s_tts.lib = 0;
        return TRUE;
    }
    return FALSE;
}

AutoScreen::AutoScreen()
    : QObject( 0, 0 ), m_view( 0 ), m_end( 0, 0 ), m_player( 0 ), m_timer( 0 )
{
    m_timer = new QTimer( this, "" );
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( doAutoScreen() ) );
}

void AutoScreen::procScrollScreen( NMQTextView *view, TTSPlayer *player )
{
#ifdef NOAH_HOST_PORT           /* no speech engine: the first page says so */
    player->playTTS( view->visibleText(), TRUE );
    return;
#endif
    QString text( "" );
    m_player = player;
    m_view = view;
    view->setVScrollBarMode( QScrollView::AlwaysOff );
    int min = m_view->verticalScrollBar()->minValue();
    m_view->verticalScrollBar()->setValue( min );
    text = view->visibleText();
    player->playTTS( text, TRUE );
    int dy = m_view->verticalScrollBar()->lineStep() * 2 / 3;
    m_end = QPoint( m_view->visibleWidth(), m_view->visibleHeight() - dy )
            + QPoint( m_view->contentsX(), m_view->contentsY() );
    /* Vendor quirk: read and dropped. */
    m_view->verticalScrollBar()->value();
    m_view->verticalScrollBar()->maxValue();
    m_timer->start( 2000, FALSE );
}

QString AutoScreen::getVisibleTxt( QPoint start )
{
    if ( !m_view )
        return QString::null;
    int dy = m_view->verticalScrollBar()->lineStep() * 2 / 3;
    QPoint from( start.x(), start.y() );
    QPoint end = QPoint( m_view->visibleWidth(), m_view->visibleHeight() - dy )
                 + QPoint( m_view->contentsX(), m_view->contentsY() );
    m_end = end;
    NMQRichTextIterator it( m_view->richText() );
    it.goTo( from );
    NMQRichTextIterator it2( m_view->richText() );
    it2.goTo( end );
    QString text( "" );
    while ( it.position() < it2.position() && it.right( FALSE ) )
        text += it.text();
    return text;
}

void AutoScreen::doAutoScreen()
{
    if ( !m_view || !m_player )
        return;
    QString text( "" );
    if ( dl_TTS_GetCurrentState() == 0 ) {
        if ( m_view->verticalScrollBar()->value() == m_view->verticalScrollBar()->maxValue() ) {
            m_view->setVScrollBarMode( QScrollView::Auto );
            m_timer->stop();
            emit finishAutoScreen();
        } else {
            m_view->scrollBy( 0, m_view->visibleHeight() );
            text = getVisibleTxt( m_end );
            m_player->playTTS( text, FALSE );
        }
    }
}
