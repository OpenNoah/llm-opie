// noah-qws: libplayer.so is loaded only if it is there ("make flash", over
// Ruffle); without it films stay empty.  It has no swf_get_size().
#ifndef HOSTSWF_H
#define HOSTSWF_H
#include <dlfcn.h>

static void *hostSwf( const char *name )
{
    static void *lib = dlopen( "libplayer.so", RTLD_LAZY );
    return lib ? dlsym( lib, name ) : 0;
}
#define HOSTSWF( type, name, args, call, none ) \
    static type host_##name args \
    { static type (*f) args = (type (*) args)hostSwf( #name ); return f ? f call : none; }
HOSTSWF( void *, swf_reent_new, (), (), 0 )
HOSTSWF( int, swf_play_url, ( void *p, const char *file ), ( p, file ), -1 )
HOSTSWF( int, swf_set_size, ( void *p, int w, int h ), ( p, w, h ), -1 )
HOSTSWF( int, swf_play, ( void *p, int a, int b ), ( p, a, b ), -1 )
HOSTSWF( int, swf_mouse_down, ( void *p, int x, int y ), ( p, x, y ), -1 )
HOSTSWF( int, swf_mouse_up, ( void *p, int x, int y ), ( p, x, y ), -1 )
HOSTSWF( int, swf_mouse_move, ( void *p, int x, int y, int down ), ( p, x, y, down ), -1 )
#undef HOSTSWF
static void host_swf_reent_free( void *p )
{
    static void (*f)( void * ) = (void (*)( void * ))hostSwf( "swf_reent_free" );
    if ( f && p ) f( p );
}
static void host_swf_set_ui( void *p, swf_ui *ui )
{
    static void (*f)( void *, swf_ui * ) = (void (*)( void *, swf_ui * ))hostSwf( "swf_set_ui" );
    if ( f && p ) f( p, ui );
}
#define swf_reent_new host_swf_reent_new
#define swf_reent_free host_swf_reent_free
#define swf_set_ui host_swf_set_ui
#define swf_play_url host_swf_play_url
#define swf_set_size host_swf_set_size
#define swf_play host_swf_play
#define swf_mouse_down host_swf_mouse_down
#define swf_mouse_up host_swf_mouse_up
#define swf_mouse_move host_swf_mouse_move
#endif
