/*
 * commonfuncs.cpp: the player of acsync, see vntplay.h: files, sound, text and the waiting
 * for the end of a sentence. The three windows (crazywidget, listenwidget, dialogwidget)
 * call it from their threads.
 */
#include <qpe/qpeapplication.h>

#include <qdatetime.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qobject.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

// RE: the vendor's engine sees it as volatile (it is read again each time), the windows do not
#define iCurSelBn iCurSelBnPlain
#define ac_scroll ac_scrollPlain
#include "vntplay.h"
#undef iCurSelBn
#undef ac_scroll
volatile NM_LONG iCurSelBn = -1;
#include "acwidget.h"
#include "glyphs.h"
#ifdef NOAH_HOST_PORT
#include <pthread.h>
#include <systhread.h>
#include <qwidget.h>
#include <qpe/noahrootfs.h>
#include "../../noah-libs/libOSAL/noahgui.h"
#endif

extern "C" {
#include "glyphs.inc"
unsigned char CHWIDTH[3] = { 8, 6, 8 };
T_RULE RULE[3] = { { 62, 0x20, 2, 16, 32 }, { 95, 0x21, 2, 16, 32 }, { 255, 1, 1, 16, 16 } };
unsigned char *pCharAll[3] = { CUSTOM_CHAR_PY, CUSTOM_CHAR_YB, CUSTOM_CHAR_TS };
}

/* librecorder */
extern "C" {
int InitRecordWAV();
int DestroyRecordWAV();
int RecordWAVFile( char *file );
int StopRecordWAV();
int PauseRecordWAV();
int ContinueRecordWAV();
int InitPlayWAV();
int DestroyPlayWAV();
int PlayWAVFile( char *file );
int StopPlayWAV();
int PausePlayWAV();
int ContinuePlayWAV();
}

T_VntPlay m_tVntPlay;
T_Lyric m_tLyric;
T_TNTFile m_tTNTFile;
T_NWCFile m_tNWCFile;
volatile NM_LONG ac_scroll;
NM_LONG iNodeNum;

#ifdef NOAH_HOST_PORT
#define VP_HOST(name) NOAH_PATH_C( name )
#else
#define VP_HOST(name) name
#endif
#define VP_FAIL 1
#define VP_NO_MEMORY 10
#define VP_CUT_CHAR 11
#define VP_WAV "/tmp/test%d.wav"
#define VP_FL_WAV "/tmp/VP_RecordFL.wav"
#define VP_LOG(line) \
    printf( "***liuyx***filenameis:%s;functionname is:%s; line:%d\n", "src/CommonFuncs.cpp", "NM_LoadFileVntPlay", line )
/* ms; NM_GetTickCount() counts 10 ms */
#define VP_MS ( NM_GetTickCount() * 10 )
#define VP_IS_LETTER(c) ( ( (c) >= 'A' && (c) <= 'Z' ) || ( (c) >= 'a' && (c) <= 'z' ) )
/* a Chinese character of GBK, by its two bytes, without the signs; vendor: of those that
 * begin with 0xfe only some */
#define VP_IS_CHINESE(c1, c2) \
    ( ( ( ( (c1) >= 0x81 && (c1) <= 0xa0 && (c2) >= 0x40 && (c2) != 0xff ) \
          || ( (c1) >= 0xaa && (c1) <= 0xaf && (c2) >= 0x40 && (c2) <= 0xa0 ) \
          || ( (c1) >= 0xb0 && (c1) <= 0xf7 && (c2) >= 0x40 && (c2) != 0xff ) \
          || ( (c1) >= 0xf8 && (c1) <= 0xfd && (c2) >= 0x40 && (c2) <= 0xa0 ) ) && (c2) != 0x7f ) \
      || ( (c1) == 0xfe && (c2) >= 0x40 && (c2) <= 0x4f ) \
      || ( (c1) == 0xfe && (c2) >= 0x50 && (c2) <= 0x5d ) \
      || ( (c1) == 0xfe && (c2) >= 0x60 && (c2) <= 0x6d ) \
      || ( (c1) == 0xfe && (c2) >= 0x70 && (c2) <= 0x7c ) \
      || ( (c1) == 0xfe && (c2) >= 0x80 && (c2) <= 0x8d ) \
      || ( (c1) == 0xfe && (c2) >= 0x90 && (c2) <= 0x9d ) \
      || ( (c1) == 0xfe && (c2) == 0xa0 ) )

/* the place of the list of choices: rows of 18 above y = 183 */
#define VP_LIST_LEFT ( 100 + ( AC_W - 294 ) / 2 )
#define VP_LIST_RIGHT ( 200 + ( AC_W - 294 ) / 2 )
#define VP_LIST_BOTTOM ( AC_H - 1 )
#define VP_LIST_ROW 18
#define VP_LIST_FRAME(rc, n) \
    rc.left = VP_LIST_LEFT; \
    rc.top = VP_LIST_BOTTOM - ( n ) * VP_LIST_ROW; \
    rc.right = VP_LIST_RIGHT; \
    rc.bottom = VP_LIST_BOTTOM;
#define VP_LIST_RECT(rc, i, n) \
    rc.left = VP_LIST_LEFT; \
    rc.top = VP_LIST_BOTTOM - ( ( n ) + 1 - ( i ) ) * VP_LIST_ROW; \
    rc.right = VP_LIST_RIGHT; \
    rc.bottom = VP_LIST_BOTTOM - ( ( n ) - ( i ) ) * VP_LIST_ROW;

/* ---- the sentences ---- */

/* Fills the empty links of the tree with the nodes before and after. */
void FirstOrderThreading( T_TNTFileNode **pre, T_TNTFileNode *node )
{
    if ( !node )
        return;
    node->noLeft = !node->left;
    node->noRight = !node->right;
    if ( *pre ) {
        if ( ( *pre )->noRight == 1 )
            ( *pre )->right = node;
        if ( node->noLeft == 1 )
            node->left = *pre;
    }
    *pre = node;
    if ( !node->noLeft )
        FirstOrderThreading( pre, node->left );
    if ( !node->noRight )
        FirstOrderThreading( pre, node->right );
}

T_TNTFileNode *FirstOrderSuc( T_TNTFileNode *node )
{
    if ( !node )
        return 0;
    if ( !node->noLeft )
        return node->left;
    return node->right;
}

T_TNTFileNode *FirstOrderPre( T_TNTFileNode *node )
{
    T_TNTFileNode *p = 0;

    if ( !node )
        return 0;
    if ( node->noLeft == 1 )
        return node->left;
    p = node->parent;
    if ( !p )
        return p;
    if ( p->noLeft )
        return p;
    if ( node == p->left )
        return p;
    p = p->left;
    while ( !p->noRight )
        p = p->right;
    return p;
}

void ReplaceStr( const char *text, char from, char to )
{
    for ( char *p = (char *)text; *p; p++ ) {
        if ( *p == from )
            *p = to;
    }
}

unsigned char FirstOrderBiTreeTraverse( T_TNTFileNode *node, unsigned char ( *visit )( T_TNTFileNode * ) )
{
    if ( !node )
        return 1;
    visit( node );
    FirstOrderBiTreeTraverse( node->left, visit );
    FirstOrderBiTreeTraverse( node->right, visit );
    return 0;
}

int SetAnode( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        VP_LRC( vnt )->a = VP_LRC( vnt )->cur;
        break;
    case VP_TNT:
        VP_TREE( vnt )->a = VP_TREE( vnt )->cur;
        break;
    }
    return 0;
}

int SetBnode( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        VP_LRC( vnt )->b = VP_LRC( vnt )->cur;
        break;
    case VP_TNT:
        VP_TREE( vnt )->b = VP_TREE( vnt )->cur;
        break;
    }
    return 0;
}

int CompareIsBnodeEnd( T_VntPlay *vnt )
{
    switch ( vnt->kind ) {
    case VP_LYRIC:
        return VP_LRC( vnt )->cur == VP_LRC( vnt )->b;
    case VP_TNT:
        return VP_TREE( vnt )->cur == VP_TREE( vnt )->b;
    }
    return 0;
}

int SetCurNode( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        if ( !VP_LRC( vnt )->a )
            return VP_FAIL;
        VP_LRC( vnt )->cur = VP_LRC( vnt )->a;
        break;
    case VP_TNT:
        if ( !VP_TREE( vnt )->a )
            return VP_FAIL;
        VP_TREE( vnt )->cur = VP_TREE( vnt )->a;
        break;
    }
    return 0;
}

int SetStartBnode( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        if ( !VP_LRC( vnt )->a )
            return VP_FAIL;
        VP_LRC( vnt )->cur = VP_LRC( vnt )->b;
        break;
    case VP_TNT:
        if ( !VP_TREE( vnt )->a )
            return VP_FAIL;
        VP_TREE( vnt )->cur = VP_TREE( vnt )->b;
        break;
    }
    return 0;
}

NM_LONG NM_GetCurPageValue( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        return VP_LRC( vnt )->cur->number;
    case VP_TNT:
        return VP_TREE( vnt )->cur->number;
    case VP_NWC:
        return VP_DIALOGUE( vnt )->cur->number;
    }
    return 0;
}

/* 1: there is no next one */
int NM_NextPageVntPlay( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_Lyric *lyric = VP_LRC( vnt );
        if ( lyric->last == lyric->cur )
            return 1;
        lyric->cur = lyric->cur->next;
        break;
    }
    case VP_TNT: {
        T_TNTFile *tnt = VP_TREE( vnt );
        T_TNTFileNode *node = FirstOrderSuc( tnt->cur );
        if ( !node )
            return 1;
        tnt->cur = node;
        break;
    }
    case VP_NWC: {
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        if ( nwc->cur == nwc->last )
            return 1;
        nwc->cur = nwc->cur->next;
        break;
    }
    }
    return 0;
}

int NM_LastPageVntPlay( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    if ( vnt->state == 10 )
        return 1;
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_Lyric *lyric = VP_LRC( vnt );
        if ( lyric->first == lyric->cur )
            return 1;
        lyric->cur = lyric->cur->prev;
        break;
    }
    case VP_TNT: {
        T_TNTFile *tnt = VP_TREE( vnt );
        T_TNTFileNode *node = FirstOrderPre( tnt->cur );
        if ( !node )
            return 1;
        tnt->cur = node;
        break;
    }
    case VP_NWC: {
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        if ( nwc->cur == nwc->first )
            return 1;
        nwc->cur = nwc->cur->prev;
        break;
    }
    }
    return 0;
}

/* How many sentences from from (0: the first) to to (0: the last)? */
NM_LONG NM_CountPagesNum( T_VntPlay *vnt, void *from, void *to )
{
    NM_LONG n = 0;

    if ( !vnt || !vnt->data )
        return 0;
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_Lyric *lyric = VP_LRC( vnt );
        if ( !from )
            from = lyric->first;
        if ( !to )
            to = lyric->last;
        while ( from && to && from != to ) {
            from = ( (T_LyricNode *)from )->next;
            n++;
        }
        return n;
    }
    case VP_TNT:
        return VP_TREE( vnt )->header.count;
    case VP_NWC: {
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        if ( !from )
            from = nwc->first;
        if ( !to )
            to = nwc->last;
        while ( from && to && from != to ) {
            from = ( (T_NWCFileNode *)from )->next;
            n++;
        }
        return n;
    }
    }
    return 0;
}

/* Never called; the name is ours. */
int NM_NoPages()
{
    return 0;
}

int setHeadNode( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        VP_LRC( vnt )->cur = VP_LRC( vnt )->first;
        break;
    case VP_TNT:
        VP_TREE( vnt )->cur = VP_TREE( vnt )->root;
        break;
    case VP_NWC:
        VP_DIALOGUE( vnt )->cur = VP_DIALOGUE( vnt )->first;
        break;
    }
    return 0;
}

int setEndNode( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        VP_LRC( vnt )->cur = VP_LRC( vnt )->last;
        break;
    case VP_TNT:
        VP_TREE( vnt )->cur = VP_TREE( vnt )->last;
        break;
    case VP_NWC:
        VP_DIALOGUE( vnt )->cur = VP_DIALOGUE( vnt )->last;
        break;
    }
    return 0;
}

/* The next one of the random order; 1: all have been played. */
int setRandomNode( T_VntPlay *vnt )
{
    static NM_LONG index;
    NM_LONG number = 0;

    if ( !vnt || !vnt->data )
        return VP_FAIL;
    if ( index >= vnt->count ) {
        index = 0;
        return 1;
    }
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_Lyric *lyric = VP_LRC( vnt );
        number = vnt->random[index];
        T_LyricNode *p = lyric->first;
        NM_LONG n = 0;
        while ( number != n && p->next ) {
            p = p->next;
            n = p->number;
        }
        index++;
        lyric->cur = p;
        break;
    }
    case VP_TNT: {
        T_TNTFile *tnt = VP_TREE( vnt );
        number = vnt->random[index];
        T_TNTFileNode *p = tnt->root;
        if ( number ) {
            while ( p ) {
                p = FirstOrderSuc( p );
#ifndef __mips__
                if ( !p )
                    break;
#endif
                if ( p->number == number )
                    break;
            }
        }
        index++;
#ifndef __mips__
        if ( !p )
            p = tnt->root;
#endif
        tnt->cur = p;
        break;
    }
    case VP_NWC: {
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        number = vnt->random[index];
        T_NWCFileNode *p = nwc->first;
        NM_LONG n = 0;
        while ( number != n && p->next ) {
            p = p->next;
            n = p->number;
        }
        index++;
        nwc->cur = p;
        break;
    }
    }
    return 0;
}

NM_LONG NM_GetCustomCharWidth( NM_LONG type )
{
    if ( type < 0 || type >= 3 )
        return 8;
    return CHWIDTH[type];
}

/* Never called; the condition is QWidget's isVisible() turned round? */
int NM_IsHidden( QWidget *w )
{
    if ( !w )
        return 0;
    return !( w->testWState( 2 ) );
}

/* libAbstractLayer wants it from the player. */
extern "C" QPainter *NM_GetNeplayerMemDC()
{
    return 0;
}

/* ---- the prompts ---- */

int AC_OnKeyOk( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    if ( vnt->state == VP_ACT_SELECT ) {
        T_VntHead *head = (T_VntHead *)vnt->data;
        T_Role *role = head->roles;
        for ( NM_LONG i = 0; i < vnt->actorSel && role; i++ )
            role = role->next;
        head->actor = role;
        m_tVntPlay.state = VP_PLAYING;
        return 0;
    }
    if ( vnt->state == VP_FL_PROMPT ) {
        switch ( vnt->promptSel ) {
        case 0:
            vnt->answer = 2;
            vnt->state = VP_PLAYING;
            break;
        case 1:
            vnt->answer = 3;
            vnt->state = VP_PLAYING;
            break;
        case 2:
            vnt->answer = 4;
            vnt->state = VP_PLAYING;
            break;
        case 3:
            vnt->answer = 0;
            vnt->state = VP_PLAYING;
            break;
        case 4:
            vnt->answer = 1;
            vnt->state = VP_PLAYING;
            break;
        }
    }
    if ( vnt->state == VP_ACT_PROMPT ) {
        switch ( vnt->promptSel ) {
        case 0:
            vnt->answer = 0;
            vnt->state = VP_PLAYING;
            break;
        case 1:
            vnt->answer = 1;
            vnt->state = VP_PLAYING;
            break;
        case 2:
            vnt->answer = 2;
            vnt->state = VP_PLAYING;
            break;
        }
    }
    return 0;
}

int AC_LBUTTONUPOnActorSelect( T_VntPlay *vnt, NM_LONG x, NM_LONG y )
{
    NM_RECT rc[4];
    short i = 0;
    short n = 0;

    if ( !vnt )
        return VP_FAIL;
    n = vnt->roleCount;
    if ( !( (T_VntHead *)vnt->data )->roles )
        return VP_FAIL;
    for ( i = 0; i < n; i++ ) {
        rc[i].left = VP_LIST_LEFT;
        rc[i].top = ( n - i ) * -VP_LIST_ROW + VP_LIST_BOTTOM;
        rc[i].right = VP_LIST_RIGHT;
        rc[i].bottom = rc[i].top + VP_LIST_ROW;
    }
    if ( vnt->state == VP_ACT_SELECT ) {
        for ( i = 0; i < n; i++ ) {
            if ( NM_PtInRect( &rc[i], x, y ) ) {
                T_VntHead *head = (T_VntHead *)vnt->data;
                T_Role *role = head->roles;
                for ( int k = 0; k < i && role; k++ )
                    role = role->next;
                head->actor = role;
                m_tVntPlay.state = VP_PLAYING;
                return 0;
            }
        }
        return VP_NO_MEMORY;
    }
    return VP_FAIL;
}

#define VP_ANSWER(n) \
    vnt->answer = n; \
    vnt->state = VP_PLAYING; \
    return 0;

int AC_LBUTTONUPOnACReadPrompt( T_VntPlay *vnt, NM_LONG x, NM_LONG y )
{
    NM_RECT rc[4];

    if ( !vnt )
        return VP_FAIL;
    VP_LIST_FRAME( rc[0], 3 )
    for ( short i = 1; i < 4; i++ ) {
        VP_LIST_RECT( rc[i], i, 3 )
    }
    if ( vnt->state == VP_ACT_PROMPT ) {
        if ( NM_PtInRect( &rc[1], x, y ) ) {
            VP_ANSWER( 0 )
        }
        if ( NM_PtInRect( &rc[2], x, y ) ) {
            VP_ANSWER( 1 )
        }
        VP_ANSWER( 2 )
    }
    return VP_FAIL;
}

int AC_LBUTTONUPOnFLReadPrompt( T_VntPlay *vnt, NM_LONG x, NM_LONG y )
{
    NM_RECT rc[6];

    if ( !vnt )
        return VP_FAIL;
    VP_LIST_FRAME( rc[0], 5 )
    for ( short i = 1; i < 6; i++ ) {
        VP_LIST_RECT( rc[i], i, 5 )
    }
    if ( vnt->state == VP_FL_PROMPT ) {
        if ( NM_PtInRect( &rc[1], x, y ) ) {
            vnt->state = VP_PLAYING;
            vnt->answer = 0;
            return 0;
        }
        if ( NM_PtInRect( &rc[2], x, y ) ) {
            VP_ANSWER( 1 )
        }
        if ( NM_PtInRect( &rc[3], x, y ) ) {
            VP_ANSWER( 2 )
        }
        if ( NM_PtInRect( &rc[4], x, y ) ) {
            VP_ANSWER( 3 )
        }
        VP_ANSWER( 4 )
    }
    return VP_FAIL;
}

/* Never called. */
void NM_SetVntFontSize( T_VntPlay *vnt, NM_LONG size )
{
    QFont font;

    vnt->fontSize = size;
    font = NM_GetCurFont( vnt->memDC );
    NM_SetFontSize( &font, size );
    vnt->font = NM_CreateLogFontIndirect( &font );
    NM_SelectFont( vnt->memDC, vnt->font );
}

/* ---- texts ---- */

/* The last four characters */
char *NM_GetExtName( char *name )
{
    if ( !name )
        return 0;
    if ( strlen( name ) < 5 )
        return 0;
    return name + strlen( name ) - 4;
}

/* The sign 02 and the two bytes that follow it become an apostrophe. */
void NM_Delet_O2( char *text )
{
    unsigned short i = 0, k = 0;
    unsigned short len = strlen( text );

    for ( i = 0; i < len; i++ ) {
        text[k] = text[i];
        if ( text[k] == 2 ) {
            text[k] = '\'';
            i += 2;
        }
        k++;
    }
    text[k] = 0;
}

/* Without the texts "\n" */
void NM_Delet_N( char *text )
{
    unsigned short i = 0, k = 0;
    unsigned short len = strlen( text );

    for ( i = 0; i < len; i++ ) {
        text[k] = text[i];
        if ( text[k] == '\\' && text[i + 1] == 'n' ) {
            i++;
            k--;
        }
        k++;
    }
    text[k] = 0;
}

int AC_FLPromtProess( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_LEAVE;
    while ( vnt->state == VP_FL_PROMPT || vnt->state == VP_ACT_PROMPT )
        usleep( 5000 );
    return 0;
}

/* Does the user speak the current sentence? */
int IsRolePlay()
{
    if ( m_tVntPlay.kind == VP_LYRIC ) {
        T_Lyric *lyric = VP_LRC( &m_tVntPlay );
        if ( lyric->cur->role && lyric->actor )
            return !strcmp( lyric->cur->role->name, lyric->actor->name );
        return 0;
    }
    if ( m_tVntPlay.kind == VP_NWC ) {
        T_NWCFile *nwc = VP_DIALOGUE( &m_tVntPlay );
        if ( nwc && nwc->cur->role && nwc->actor )
            return !strcmp( nwc->cur->role->name, nwc->actor->name );
    }
    return 0;
}

/* Never called. The kind of a file by its name. */
int NM_GetFileType( T_VntPlay *vnt, char *name )
{
    char ext[5] = { 0 };

    if ( !vnt || !name )
        return VP_FAIL;
    if ( strlen( name ) < 5 )
        return VP_FAIL;
    char *p = NM_GetExtName( name );
    ext[0] = p[0];
    if ( p[1] >= 'A' && p[1] <= 'Z' )
        ext[1] = p[1] + 32;
    else
        ext[1] = p[1];
    if ( p[2] >= 'A' && p[2] <= 'Z' )
        ext[2] = p[2] + 32;
    else
        ext[2] = p[2];
    if ( p[3] >= 'A' && p[3] <= 'Z' )
        ext[3] = p[3] + 32;
    else
        ext[3] = p[3];
    ext[4] = 0;
    if ( !strcmp( ext, ".mp3" ) ) {
        vnt->soundKind = 0;
        vnt->kind = VP_LYRIC;
        return 0;
    }
    if ( !strcmp( ext, ".vnt" ) ) {
        vnt->soundKind = 0;
        vnt->kind = VP_TNT;
        return 0;
    }
    if ( !strcmp( ext, ".nwf" ) ) {
        vnt->soundKind = 1;
        vnt->kind = VP_NWF;
        return 0;
    }
    if ( !strcmp( ext, ".nwc" ) ) {
        vnt->kind = VP_NWC;
        vnt->soundKind = 0;
        return 0;
    }
    if ( !strcmp( ext, ".nws" ) ) {
        vnt->kind = VP_NWC;
        vnt->soundKind = 0;
        return 0;
    }
    vnt->soundKind = 2;
    vnt->kind = VP_NWS;
    return VP_FAIL;
}

T_Role *RoleAssigned( T_VntPlay *vnt, const char *name )
{
    T_Role *role = ( (T_VntHead *)vnt->data )->roles;

    while ( role ) {
        if ( !strcmp( role->name, name ) )
            break;
        role = role->next;
    }
    return role;
}

int NM_InitVntPlayVar( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    memset( vnt, 0, sizeof( T_VntPlay ) );
    vnt->show = VP_SHOW_BOTH;
    vnt->fontSize = 16;
    vnt->state = VP_PLAYING;
    vnt->order = 0;
    vnt->dc = 0;
    vnt->memDC = 0;
    vnt->font = 0;
    vnt->fp = 0;
    vnt->len = 0;
    vnt->reserved1 = 0;
    vnt->soundPos = 0;
    vnt->soundLen = 0;
    vnt->time = 0;
    vnt->start = 0;
    vnt->mp3On = 0;
    vnt->reserved2 = 0;
    vnt->data = 0;
    vnt->rowH = 0;
    vnt->rows = 0;
    vnt->random = 0;
    vnt->count = -1;
    vnt->recordNo = 0;
    vnt->koreanFirst = 0;
    vnt->noChinese = 0;
    vnt->ready = 1;
    memset( &vnt->wordRect, 0, sizeof( NM_RECT ) );
    vnt->answer = 0;
    vnt->roleCount = 0;
    vnt->isLast = 0;
    vnt->moved = 0;
    vnt->stopped = 0;
    vnt->promptShown = 0;
    vnt->textColor = 0;
    return 0;
}

/* ---- sound ---- */

int NM_ContinueSound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    if ( vnt->soundKind == 0 )
        return ContinueMp3Play();
#ifndef __mips__
    return vnt->soundKind;              /* RE: no return; the register held this */
#endif
}

int NM_StopSound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    StopMp3();
    DestroyMp3();
    vnt->mp3On = 0;
    return 0;
}

void *Malloc( unsigned int size )
{
    return malloc( size );
}

/* ---- .nwc: tables of places (3 bytes, counted from 64 or 82); a lesson has units, those
 * parts, those items, and an item sentences ---- */

#define VP_READ3(n, base) \
    fread( &n, 3, 1, fp ); \
    n += base;
#define VP_SEEK3(n, base) \
    VP_READ3( n, base ) \
    fseek( fp, n, SEEK_SET );

#ifdef __mips__
#define VP_SIZE(size)
#else
#define VP_SIZE(size) , size
#endif
/* Row row of the texts at place: buf is as long as the longest */
static void nwcText( FILE *fp, NM_LONG place, NM_LONG row, char *buf VP_SIZE( NM_LONG size ) )
{
    int base = 0;
    char c;
    NM_LONG i = 0;
    NM_LONG n = 0;

    if ( !fp )
        return;
    fseek( fp, 67, SEEK_SET );
    VP_READ3( base, 64 )
    fseek( fp, base + place, SEEK_SET );
    while ( 1 ) {
#ifndef __mips__                // Vendor bug: neither the end of the file nor the length is checked
        if ( fread( &c, 1, 1, fp ) != 1 || n >= size - 1 )
            break;
#else
        fread( &c, 1, 1, fp );
#endif
        if ( c == '\r' ) {
            i++;
            if ( i > row )
                break;
        } else if ( !c )
            break;
        else if ( i == row ) {
            buf[n] = c;
            n++;
        }
    }
    buf[n] = 0;
}

static int nwcSentences( FILE *fp, NM_LONG place )
{
    int base = 0;
    int unused = 0;
    int n = 0;

    if ( !fp )
        return 0;
    fseek( fp, 70, SEEK_SET );
    VP_READ3( base, 64 )
    VP_READ3( unused, 64 )
    fseek( fp, base + place, SEEK_SET );
    fread( &n, 1, 1, fp );
    return n;
}

static void nwcItem( FILE *fp, NM_LONG unit, NM_LONG part, NM_LONG item, int *text, int *chinese, int *sound )
{
    int units = 0, items = 0, parts = 0, n = 0;

    if ( !fp )
        return;
    fseek( fp, 64, SEEK_SET );
    VP_READ3( units, 64 )
    fseek( fp, units + unit * 3 + 1, SEEK_SET );
    VP_SEEK3( parts, 82 )
    fseek( fp, parts + part * 4 + 1, SEEK_SET );
    fread( &n, 1, 1, fp );
    VP_READ3( items, 82 )
    fseek( fp, items + item * 9 + 1, SEEK_SET );
    fread( &n, 3, 1, fp );
    *text = n;
    fread( &n, 3, 1, fp );
    *chinese = n;
    fread( &n, 3, 1, fp );
    *sound = n;
}

static int nwcItems( FILE *fp, NM_LONG unit, NM_LONG part )
{
    int n = 0, units = 0, items = 0, parts = 0, type = 0;

    if ( !fp )
        return 0;
    fseek( fp, 64, SEEK_SET );
    VP_READ3( units, 64 )
    fseek( fp, units + unit * 3 + 1, SEEK_SET );
    VP_SEEK3( parts, 82 )
    fseek( fp, parts + part * 4 + 1, SEEK_SET );
    fread( &type, 1, 1, fp );
    if ( type == 4 )
        return -1;
    VP_SEEK3( items, 82 )
    fread( &n, 1, 1, fp );
    return n;
}

static int nwcParts( FILE *fp, NM_LONG unit )
{
    int n = 0, units = 0, parts = 0;

    if ( !fp )
        return 0;
    fseek( fp, 64, SEEK_SET );
    VP_READ3( units, 64 )
    fseek( fp, units + unit * 3 + 1, SEEK_SET );
    VP_SEEK3( parts, 82 )
    fread( &n, 1, 1, fp );
    return n;
}

static int nwcUnits( FILE *fp )
{
    int n = 0, units = 0;

    if ( !fp )
        return 0;
    fseek( fp, 64, SEEK_SET );
    VP_SEEK3( units, 64 )
    fread( &n, 1, 1, fp );
    return n;
}

int DestroyNWC( T_NWCFile *nwc )
{
    if ( !nwc )
        return VP_FAIL;
    T_NWCFileNode *node = nwc->first;
    while ( node ) {
        T_NWCFileNode *next = node->next;
        free( node );
        node = next;
    }
    T_Role *role = nwc->roles;
    while ( role ) {
        T_Role *next = role->next;
        free( role );
        role = next;
    }
    return 0;
}

void ReleaseLRC( T_Lyric *lyric )
{
    if ( !lyric )
        return;
    T_LyricNode *node = lyric->first;
    while ( node ) {
        T_LyricNode *next = node->next;
        node->role = 0;
        free( node );
        node = next;
    }
    T_Role *role = lyric->roles;
    while ( role ) {
        T_Role *next = role->next;
        free( role );
        role = next;
    }
    lyric->first = 0;
    lyric->last = 0;
    lyric->roles = 0;
    lyric->lastRole = 0;
    lyric->actor = 0;
    lyric->reserved = 0;
    memset( lyric, 0, sizeof( T_Lyric ) );
}

unsigned char PostOrderBiTreeTraverse( T_TNTFileNode *node )
{
    while ( node ) {
        T_TNTFileNode *next = FirstOrderSuc( node );
        free( node );
        node = next;
    }
    return 0;
}

int DestroyBiTree( T_TNTFile *tnt )
{
    if ( !tnt )
        return VP_FAIL;
    T_Role *role = tnt->roles;
    while ( role ) {
        T_Role *next = role->next;
        free( role );
        role = next;
    }
    return PostOrderBiTreeTraverse( tnt->root );
}

/* Never called. */
int Free( void *p )
{
    if ( p )
        free( p );
    return 0;
}

int NM_StopRecord( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
    case VP_TNT:
    case VP_NWC:
        StopRecordWAV();
        DestroyRecordWAV();
        break;
    }
    return 0;
}

int NM_ContinueRecord( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
    case VP_TNT:
    case VP_NWC:
        ContinueRecordWAV();
        break;
    }
    return 0;
}

int NM_PauseRecord( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
    case VP_TNT:
    case VP_NWC:
        PauseRecordWAV();
        break;
    }
    return 0;
}

int NM_StopPlayRecord( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    StopPlayWAV();
    DestroyPlayWAV();
    return 0;
}

int NM_ContinuePlayRecord( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    ContinuePlayWAV();
    return 0;
}

int NM_PausePlayRecord( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    PausePlayWAV();
    return 0;
}

/* Plays file, if it is there. */
#define VP_PLAY_WAV \
    FILE *fp = fopen( VP_HOST( file ), "rb" ); \
    if ( fp ) { \
        InitPlayWAV(); \
        PlayWAVFile( file ); \
        fclose( fp ); \
    } else \
        printf( "no exist the file :%s=\n", file ); \
    return 0;

int NM_PlayRecord( T_VntPlay *vnt )
{
    char file[128];

    if ( !vnt )
        return VP_FAIL;
    memset( file, 0, sizeof( file ) );
    sprintf( file, VP_WAV, vnt->recordNo );
    vnt->recordNo++;
    VP_PLAY_WAV
}

int NM_SetPageVntPlay( T_VntPlay *vnt, int page )
{
    NM_LONG n = 0;
    int i = 0;

    if ( !vnt || !vnt->data )
        return VP_FAIL;
    n = NM_CountPagesNum( &m_tVntPlay, 0, 0 );
    printf( "-------PageNum=%d------\n", page );
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_Lyric *lyric = VP_LRC( vnt );
        T_LyricNode *p = 0;
        if ( page >= n ) {
            p = lyric->last;
            if ( !p )
                return 0;
        } else if ( page == 0 ) {
            p = lyric->first;
            if ( !p )
                return 0;
        } else {
            p = lyric->first;
            if ( !p )
                return 0;
            for ( i = 0; i < page; i++ ) {
                if ( p )
                    p = p->next;
            }
        }
        lyric->cur = p;
        break;
    }
    case VP_TNT: {
        T_TNTFile *tnt = VP_TREE( vnt );
        T_TNTFileNode *p = FirstOrderSuc( tnt->cur );
        if ( !p )
            return 1;
        tnt->cur = p;
        break;
    }
    case VP_NWC: {
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        T_NWCFileNode *p = 0;
        if ( page >= n ) {
            p = nwc->last;
            if ( !p )
                return 0;
        } else if ( page == 0 ) {
            p = nwc->first;
            if ( !p )
                return 0;
        } else {
            p = nwc->first;
            if ( !p )
                return 0;
            for ( i = 0; i < page; i++ ) {
                if ( p )
                    p = p->next;
            }
        }
        nwc->cur = p;
        break;
    }
    }
    return 0;
}

int NM_PlayFLRecord( T_VntPlay *vnt )
{
    char file[128];

    if ( !vnt )
        return VP_FAIL;
    memset( file, 0, sizeof( file ) );
    strcpy( file, VP_FL_WAV );
    VP_PLAY_WAV
}

/* Records into file; name puts its name there. */
#define VP_RECORD_WAV(name) \
    StopRecordWAV(); \
    InitRecordWAV(); \
    name; \
    remove( VP_HOST( file ) ); \
    RecordWAVFile( file );

int NM_RecordVoice( T_VntPlay *vnt )
{
    char file[128];

    if ( !vnt )
        return VP_FAIL;
    memset( file, 0, sizeof( file ) );
    switch ( vnt->kind ) {
    case VP_LYRIC:
    case VP_TNT:
    case VP_NWC:
        VP_RECORD_WAV( sprintf( file, VP_WAV, vnt->recordNo ); vnt->recordNo++ )
        break;
    }
    return 0;
}

int NM_RecordFLVoice( T_VntPlay *vnt )
{
    char file[128];

    if ( !vnt )
        return VP_FAIL;
    memset( file, 0, sizeof( file ) );
    switch ( vnt->kind ) {
    case VP_LYRIC:
    case VP_TNT:
    case VP_NWC:
        VP_RECORD_WAV( strcpy( file, VP_FL_WAV ) )
        break;
    }
    return 0;
}

/* ---- text on the screen; related to the functions of the same names in libNeplayerEngine ---- */

unsigned char NM_GetTextWidth( QPainter *dc, unsigned char *text, NM_LONG len, NM_LONG *width )
{
    if ( !text )
        return VP_FAIL;
    int fit = 0;
    int unit = 0;
    NM_SIZE size = { 0, 0 };
    NM_LONG i = 0;
    NM_LONG w = 0;
    *width = 0;
    while ( i < len ) {
        unsigned char *p = text + i;
        NM_GetTextFirstUnitLen( p, 1, &unit );
        if ( len - i < unit )
            return VP_FAIL;
        if ( unit == 1 && *p == '\t' ) {
            /* a tab: four spaces */
            char space = ' ';
            unsigned char status = NM_GetTextExtentPoint( dc, &space, 1, 0x7fffffff, &fit, 0, 0, &size );
            if ( status )
                return status;
            size.cx *= 4;
        } else if ( unit == 1 && ( *p == '\r' || *p == '\n' || *p == 0 ) )
            size.cx = 0;
        else
            NM_GetTextExtentPoint( dc, (const char *)p, unit, 0x7fffffff, &fit, 0, 0, &size );
        w += size.cx;
        *width = w;
        i += unit;
    }
    return 0;
}

/* The word or character at *x, *y of a text shown in left to bottom; the one of
 * libNeplayerEngine has more kinds of characters. */
static const char *wordAt( const char *text, QPainter *dc, NM_RECT r, NM_LONG rowH, NM_LONG *x, NM_LONG *y )
{
    const unsigned char *p = 0;
    NM_LONG px = r.left;
    NM_LONG py = r.top;
    NM_LONG i = 0;
    NM_LONG row = 0;
    NM_LONG w = 0;
    int n = 0;
    NM_LONG cw = 0;

    if ( *x < r.left || *x > r.right || *y < r.top || *y > r.bottom )
        return 0;
    row = ( *y - r.top ) / rowH + 1;
    while ( text[i] && ( py < ( row - 1 ) * rowH + r.top || ( py >= ( row - 1 ) * rowH + r.top && py < row * rowH + r.top && px < *x ) ) ) {
        p = (const unsigned char *)( text + i );
        if ( *p == 6 || *p == 8 ) {
            w = NM_GetCustomCharWidth( *p - 6 );
            n = 2;
        } else if ( *p == 7 ) {
            w = NM_GetCustomCharWidth( *p - 6 );
            n = 2;
            while ( p[n] != 7 ) {
                w += NM_GetCustomCharWidth( p[n] - 6 );
                n++;
            }
            n++;
        } else {
            NM_GetTextFirstUnitLen( p, 1, &n );
            NM_GetTextWidth( dc, (unsigned char *)p, n, &w );
            if ( n == 1 ) {
                if ( *p == '\r' ) {
                    px = 0;
                    py += rowH;
                } else if ( VP_IS_LETTER( *p ) ) {
                    NM_LONG word = w;
                    while ( VP_IS_LETTER( p[n] ) ) {
                        NM_GetTextWidth( dc, (unsigned char *)p + n, 1, &cw );
                        word += cw;
                        n++;
                    }
                    w = word;
                }
            }
        }
        px += w;
        i += n;
        if ( px > r.right ) {
            px = w;
            py += rowH;
        }
    }
    if ( py >= row * rowH + r.top )
        return 0;
    if ( i > 0 && text[i] ) {
        i -= n;
        *x = px - w;
        *y = py;
    }
    return text + i;
}

/* The word at x, y of a text shown in *r; *r becomes the place of the word. */
extern "C" void get_words_from_screen( const char *text, QPainter *dc, NM_RECT *r, NM_LONG rowH, NM_LONG x,
                                       NM_LONG y, char *word, NM_LONG size )
{
    const char *from = text;
    const char *to = text;
    NM_LONG w = 0;
    NM_RECT rc = { 0, 0, 0, 0 };

    if ( size <= 0 ) {
        memcpy( r, &rc, sizeof( rc ) );
        return;
    }
    *word = 0;
    if ( !size || !text || !word || !dc ) {
        memcpy( r, &rc, sizeof( rc ) );
        return;
    }
    to = wordAt( text, dc, *r, rowH, &x, &y );
    if ( !to ) {
        memcpy( r, &rc, sizeof( rc ) );
        return;
    }
    from = to;
    rc.left = rc.right = x;
    rc.top = rc.bottom = y;
    if ( VP_IS_LETTER( *to ) ) {
        while ( VP_IS_LETTER( *to ) ) {
            NM_GetTextWidth( dc, (unsigned char *)to, 1, &w );
            rc.right += w;
            to++;
        }
        rc.bottom += rowH;
    } else {
        int n = 0;
        /* vendor: from - word is no length */
        NM_GetTextFirstUnitLen( (const unsigned char *)from, size - ( from - word ), &n );
        NM_GetTextWidth( dc, (unsigned char *)from, n, &w );
        to = from + n;
        rc.right += w;
        rc.bottom += rowH;
    }
    memcpy( word, from, to - from > size - 1 ? size - 1 : to - from );
    word[to - from > size - 1 ? size - 1 : to - from] = 0;
    memcpy( r, &rc, sizeof( rc ) );
}

/* The bytes of text that fit in width. A word is only cut if it is alone in the row and
 * cut is set. */
unsigned char NM_TypeSet( QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG len, NM_BOOL cut, NM_LONG *fit )
{
    NM_LONG i = 0;
    NM_LONG sum = 0;
    int stop = 0;

    if ( !text )
        return VP_FAIL;
    *fit = 0;
    while ( i < len && !stop ) {
        unsigned char *p = text + i;
        unsigned char status;
        if ( VP_IS_LETTER( *p ) ) {
            NM_LONG w = 0;
            NM_LONG n = 0;
            NM_LONG one;
            NM_LONG k;
            while ( i + n < len && VP_IS_LETTER( p[n] ) )
                n++;
            k = i + n;
            status = NM_GetTextWidth( dc, p, n, &w );
            if ( status )
                return status;
            if ( sum + w <= width ) {
                sum += w;
                i = k;
                continue;
            }
            if ( !cut || i != 0 )
                break;
            one = 0;
            for ( ; i < n; i++ ) {
                status = NM_GetTextWidth( dc, p + i, 1, &one );
                if ( status )
                    return status;
                if ( sum + one > width ) {
                    stop = 1;
                    break;
                }
                sum += one;
            }
        } else if ( *p == '\r' ) {
            if ( p[1] == '\n' )
                i += 2;
            else
                i++;
            break;
        } else if ( *p == '\n' ) {
            i++;
            break;
        } else if ( *p == 0 ) {
            i++;
        } else {
            NM_LONG unit = 0;
            NM_LONG w = 0;
            status = NM_GetTextFirstUnitLen( p, 1, (int *)&unit );
            if ( status ) {
                i++;
                if ( status != 12 )
                    return status;
                continue;
            }
            if ( len - i < unit )
                return VP_CUT_CHAR;
            status = NM_GetTextWidth( dc, p, unit, &w );
            if ( status )
                return status;
            if ( sum + w > width ) {
                if ( i == 0 && cut )
                    i = unit;
                break;
            }
            sum += w;
            i += unit;
        }
    }
    *fit = i;
    return 0;
}

/* The rows of the current sentence and of its translation */
int NM_TypeSetVntPlay( T_VntPlay *vnt )
{
    NM_LONG fit = 0;
    char *text = 0;
    char **rows = 0;
    char **chineseRows = 0;
    T_TNTFile *tnt = 0;
    T_Lyric *lyric = 0;
    T_NWCFile *nwc = 0;
    int chinese = 0;
    int i;

    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        lyric = VP_LRC( vnt );
        if ( lyric->cur && lyric->cur->typeset == 1 )
            return 0;
        rows = lyric->cur->rows;
        chineseRows = lyric->cur->chineseRows;
        text = lyric->cur->text;
        NM_Delet_N( text );
        break;
    case VP_TNT:
        tnt = VP_TREE( vnt );
        if ( tnt->cur->typeset == 1 )
            return 0;
        rows = tnt->cur->rows;
        chineseRows = tnt->cur->chineseRows;
        text = tnt->cur->text;
        break;
    case VP_NWC:
        nwc = VP_DIALOGUE( vnt );
        if ( nwc->cur->typeset == 1 )
            return 0;
        rows = nwc->cur->rows;
        chineseRows = nwc->cur->chineseRows;
        text = nwc->cur->text;
        NM_Delet_O2( text );
        break;
    default:
        return 0;
    }
again:
    i = 0;
    while ( *text && i < VP_ROWS ) {
        if ( !chinese )
            rows[i] = text;
        else
            chineseRows[i] = text;
        if ( NM_TypeSet( vnt->memDC, AC_W - 1, (unsigned char *)text, strlen( text ), NM_FALSE, &fit ) )
            break;
        text += fit;
        /* vendor: the last one is behind the end */
#ifndef __mips__
        if ( i + 1 < VP_ROWS )
#endif
        if ( !chinese )
            rows[i + 1] = text;
        else
            chineseRows[i + 1] = text;
        i++;
    }
    if ( chinese )
        return 0;
    text = 0;
    switch ( vnt->kind ) {
    case VP_LYRIC:
        text = lyric->cur->chinese;
        if ( !*text ) {
            vnt->noChinese = 1;
            return 0;
        }
        vnt->noChinese = 0;
        NM_Delet_N( text );
        break;
    case VP_TNT:
        text = tnt->cur->chinese;
        break;
    case VP_NWC:
        text = nwc->cur->chinese;
        break;
    }
    chinese = 1;
    goto again;
}

int NM_DrawCustomChar( QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG ch, NM_LONG type )
{
    unsigned short row = 0, col = 0, bit = 0;
    unsigned char dots = 0, mask = 0;
    QRgb color = 0;

    type -= 6;
    ch -= RULE[type].nFirst;            /* vendor: before type is checked */
    if ( type < 0 || type >= 3 )
        return VP_FAIL;
    if ( ch < 0 || ch > RULE[type].nMax )
        return VP_FAIL;
    if ( NM_GetBkMode( dc ) == 1 ) {
        QRgb brush = NM_SetBrushColor( dc, NM_GetBkColor( dc ) );
        NM_FillBox( dc, x, y, CHWIDTH[type], 16 );
        NM_SetBrushColor( dc, brush );
    }
    color = NM_GetTextColor( dc );
    if ( type == 1 )
        y += 3;
    ch *= RULE[type].nSize;
    for ( row = 0; row < RULE[type].nRows; row++ ) {
        NM_LONG px = x;
        for ( col = 0; col < RULE[type].nRowBytes; col++ ) {
            mask = 0x80;
            dots = pCharAll[type][ch];
            for ( bit = 0; bit < 8; bit++ ) {
                if ( dots & mask )
                    NM_SetPixel( dc, px, y, color );
                px++;
                mask >>= 1;
            }
            ch++;
        }
        y++;
    }
    return 0;
}

/* ---- playing ---- */

int NM_PauseSound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    return PauseMp3Play();
}

/* C, as in libAbstractLayer; the one for a file number below is C++. */
extern "C" int NM_GetFileLen( FILE *fp )
{
    if ( !fp )
        return -1;
    fseek( fp, 0, SEEK_END );
    return ftell( fp );
}

/* Never called; the name is ours. Puts data into the file at pos. */
int NM_InsertIntoFile( FILE *fp, NM_LONG pos, const void *data, NM_LONG len )
{
    if ( !fp || !data || !len )
        return 0;
    NM_LONG rest = NM_GetFileLen( fp );
    fseek( fp, 0, SEEK_SET );
    if ( !rest || !pos ) {
        fseek( fp, 0, SEEK_SET );
        return fwrite( data, 1, len, fp );
    }
    rest -= pos;
    if ( !rest ) {
        fseek( fp, pos, SEEK_SET );
        return fwrite( data, 1, len, fp );
    }
    void *buf = Malloc( rest );
    if ( !buf )
        return 0;
    memset( buf, 0, rest );
    fseek( fp, pos, SEEK_SET );
    fread( buf, 1, rest, fp );
    fseek( fp, pos, SEEK_SET );
    fwrite( data, 1, len, fp );
    fwrite( buf, 1, rest, fp );
    free( buf );
    return len;
}

#define VP_INIT_MP3 \
    NM_StopSound( vnt ); \
    if ( !vnt->mp3On ) { \
        if ( InitMp3() ) \
            vnt->mp3On = 1; \
    } \
    if ( !vnt->mp3On ) \
        return 0;
/* a part of a .vnt file, from and to in units of 100 ms; its bytes are XORed with 255 */
#define VP_PLAY_VNT(from, to) \
    char *path = vnt->path; \
    FILE *fp = fopen( VP_HOST( path ), "rb" ); \
    if ( !fp ) \
        return 0; \
    fseek( fp, 0, SEEK_END ); \
    NM_LONG len = ftell( fp ); \
    fclose( fp ); \
    PlayMP3_File( path, 0, len, from, to, 255 );
#define VP_END 100000           /* 100 ms: to the end */

/* The current sentence only */
int NM_PlayCycleSound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    if ( vnt->kind == VP_TNT ) {
        T_TNTFileNode *node = VP_TREE( vnt )->cur;
        NM_LONG from = node->time;
        T_TNTFileNode *next = FirstOrderSuc( node );
        if ( !next )
            return 0;
        VP_INIT_MP3
        NM_LONG to = next->time;
        VP_PLAY_VNT( from / 10, to / 10 )
    } else if ( vnt->kind == VP_LYRIC ) {
        VP_INIT_MP3
        T_LyricNode *node = VP_LRC( vnt )->cur;
        NM_LONG from = node->time;
        if ( !node->next )
            return 0;
        NM_LONG to = node->next->time;
        FILE *fp = fopen( VP_HOST( vnt->path ), "rb" );
        if ( !fp )
            return 0;
        fclose( fp );
        playABmp3( vnt->path, from / 100, to / 100 );
    }
    return 0;
}

int NM_PlayABSound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    VP_INIT_MP3
    if ( vnt->kind == VP_LYRIC ) {
        T_LyricNode *a = VP_LRC( vnt )->a;
        T_LyricNode *b = VP_LRC( vnt )->b;
        NM_LONG from = a->time;
        NM_LONG to = 0;
        if ( b->next )
            to = b->next->time / 100;
        else
            to = b->time / 100;
        if ( a == b )
            to = a->next->time / 100;   /* vendor: a may be the last one */
        playABmp3( vnt->path, from / 100, to );
    } else if ( vnt->kind == VP_TNT ) {
        T_TNTFile *tnt = VP_TREE( vnt );
        NM_LONG from = tnt->a->time;
        NM_LONG to = 5000;
        T_TNTFileNode *next = FirstOrderSuc( tnt->b );
        if ( next )
            to = next->time / 10;
        VP_PLAY_VNT( from / 10, to )
    }
    return 0;
}

/* From the current sentence on */
int NM_PlayASound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    VP_INIT_MP3
    switch ( vnt->kind ) {
    case VP_LYRIC:
        playABmp3( vnt->path, VP_LRC( vnt )->cur->time / 100, VP_END );
        break;
    case VP_TNT: {
        NM_LONG from = VP_TREE( vnt )->cur->time;
        VP_PLAY_VNT( from / 10, VP_END )
        break;
    }
    }
    return 0;
}

/* From the beginning; of a dialogue the current sentence */
int NM_PlaySound( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    NM_StopSound( vnt );
    if ( !vnt->mp3On ) {
        if ( InitMp3() )
            vnt->mp3On = 1;
    }
    switch ( vnt->soundKind ) {
    case 0:
        if ( !vnt->mp3On )
            return 0;
        if ( vnt->kind == VP_LYRIC ) {
            playmp3( vnt->path );
        } else if ( vnt->kind == VP_TNT ) {
            VP_PLAY_VNT( 0, VP_END )
        }
        break;
    case 1: {
        if ( !vnt->mp3On )
            return 0;
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        char *path = vnt->path;
        FILE *fp = fopen( VP_HOST( path ), "rb" );
        if ( !fp )
            return 0;
        fclose( fp );
        PlayMP3_File( path, nwc->cur->sound, nwc->cur->soundLen, 0, 999999, 0 );
        break;
    }
    }
    return 0;
}

/* Every sentence once, in random order */
void NM_Random( T_VntPlay *vnt )
{
    srand( time( 0 ) );
    memset( vnt->random, 0, ( vnt->count + 1 ) * sizeof( NM_LONG ) );
    for ( NM_LONG i = 0; i < vnt->count; i++ ) {
        NM_LONG k;
        vnt->random[i] = rand() % vnt->count;
        do {
            for ( k = 0; k < i; k++ ) {
                if ( vnt->random[k] == vnt->random[i] ) {
                    vnt->random[i] = rand() % vnt->count;
                    break;
                }
            }
        } while ( k < i );
    }
}

/* Start and length of the current sentence; of the last one up to the end of the sound */
int NM_CountUnitTimeOut( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    if ( !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_LyricNode *node = VP_LRC( vnt )->cur;
        if ( node->next ) {
            vnt->time = node->next->time - node->time;
            vnt->start = node->time;
            vnt->isLast = 0;
        } else {
            vnt->start = node->time;
            if ( getTotalTime() )
                vnt->time = getTotalTime() * 100 - vnt->start;
            else
                vnt->time = 5000;
            vnt->isLast = 1;
        }
        break;
    }
    case VP_TNT: {
        T_TNTFileNode *node = VP_TREE( vnt )->cur;
        if ( !node )
            return VP_FAIL;
        T_TNTFileNode *next = FirstOrderSuc( node );
        if ( next ) {
            vnt->time = next->time - node->time;
            vnt->start = node->time * 10;
            vnt->time *= 10;
            vnt->isLast = 0;
        } else {
            vnt->start = node->time * 10;
            vnt->isLast = 1;
            if ( getTotalTime() )
                vnt->time = getTotalTime() * 100 - vnt->start;
            else
                vnt->time = 5000;
        }
        break;
    }
    case VP_NWC:
        if ( !VP_DIALOGUE( vnt )->cur )
            return VP_FAIL;
        if ( VP_DIALOGUE( vnt )->cur->next )
            vnt->time = 2000;
        break;
    }
    return 0;
}

int NM_DestroyVntPlay( T_VntPlay *vnt )
{
    char cmd[256];

    if ( !vnt )
        return VP_FAIL;
    if ( vnt->memDC ) {
        NM_DeleteMemDC( vnt->memDC );
        vnt->memDC = 0;
    }
    if ( vnt->dc ) {
        NM_ReleaseDC( vnt->dc );
        vnt->dc = 0;
    }
    if ( vnt->font ) {
        NM_DestroyLogFont( vnt->font );
        vnt->font = 0;
    }
    if ( vnt->fp ) {
        fclose( vnt->fp );
        vnt->fp = 0;
    }
#ifdef NOAH_HOST_PORT
    if ( vnt->fd > 0 ) {
#else
    if ( vnt->fd >= 0 ) {               /* vendor: 0 at the first call, so it closes stdin */
#endif
        close( vnt->fd );
        vnt->fd = -1;
    }
    if ( vnt->random ) {
        free( vnt->random );
        vnt->random = 0;
    }
    switch ( vnt->kind ) {
    case VP_LYRIC:
        if ( vnt->data )
            ReleaseLRC( VP_LRC( vnt ) );
        break;
    case VP_TNT:
        DestroyBiTree( VP_TREE( vnt ) );
        break;
    case VP_NWC:
        DestroyNWC( VP_DIALOGUE( vnt ) );
        break;
    }
#ifdef NOAH_HOST_PORT
    noahRemoveTmp( "test*.wav;VP_RecordFL.wav" );
#else
    sprintf( cmd, "rm %s*.wav", "/tmp/" );
    system( cmd );
#endif
    memset( vnt, 0, sizeof( T_VntPlay ) );
    return 0;
}

int NM_GetFileLen( NM_LONG fd )
{
    struct stat st;

    fstat( fd, &st );
    return st.st_size;
}

int NM_CreateVntPlay( T_VntPlay *vnt, NM_LONG fd, FILE *fp, QWidget *w )
{
    if ( !vnt || !fp || !w )
        return VP_FAIL;
    QFont font;
    vnt->dc = NM_GetDC( w );
    if ( !vnt->dc )
        return VP_FAIL;
    vnt->memDC = NM_CreateCompatibleDCEx( vnt->dc, AC_W, AC_H );
    if ( !vnt->memDC )
        return VP_FAIL;
    vnt->fp = fp;
    vnt->len = NM_GetFileLen( fp );
    fseek( fp, 0, SEEK_SET );
    vnt->fd = fd;
    vnt->soundLen = NM_GetFileLen( fd );
    vnt->soundPos = 0;
    lseek( fd, 0, SEEK_SET );
    return 0;
}

/* Never called; the name is ours. */
int NM_FileExists( const char *name )
{
    return access( name, F_OK ) == 0;
}

/* Like the one of libAbstractLayer, but with rop */
extern "C" void NM_BitBlt( QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, unsigned int rop )
{
    bitBlt( dst->device(), dx, dy, src->device(), x, y, w, h, (Qt::RasterOp)rop, FALSE );
}

/* ---- loading ---- */

#define VP_ADD_ROLE(head, role) \
    if ( !( head )->lastRole ) \
        ( head )->roles = ( head )->lastRole = role; \
    else { \
        ( head )->lastRole->next = role; \
        ( head )->lastRole = role; \
    }

#ifndef __mips__
#define VP_BOUND(n, size) if ( ( n ) > (NM_LONG)( size ) - 1 ) n = ( size ) - 1;
#endif
/* A text of a .tnt file: "role: text", or the translation, "role(two bytes: colon of GBK)text" */
int ExtractRolefromText( T_VntPlay *vnt, T_TNTFileNode *node, char *text )
{
    static T_Role *role;

    if ( !vnt || !vnt->data || !node || !text )
        return VP_FAIL;
#ifndef __mips__
    if ( !( (T_VntHead *)vnt->data )->roles )
        role = 0;                       /* vendor: one of the file before */
#endif
    char mark[3] = { 0 };
    mark[0] = 0xa3;
    mark[1] = 0xba;
    char *p = strstr( text, mark );
    if ( p ) {
        if ( role ) {
#ifndef __mips__
            qstrncpy( role->chinese, text, QMIN( p - text + 1, VP_NAME ) );
#else
            memmove( role->chinese, text, p - text );
#endif
            memmove( node->chinese, p + 2, strlen( text ) + ( text - p ) - 2 );
            node->chinese[strlen( text ) + ( text - p ) - 2] = 0;
        }
        return 0;
    }
    unsigned char c1 = text[0];
    unsigned char c2 = text[1];
    if ( VP_IS_CHINESE( c1, c2 ) ) {
        memmove( node->chinese, text, strlen( text ) );
        node->chinese[strlen( text )] = 0;
        return 0;
    }
    mark[0] = ':';
    mark[1] = ' ';
    mark[2] = 0;
    p = strstr( text, mark );
    NM_LONG n = p - text;
    if ( n == (NM_LONG)strlen( text ) - 2 || !p ) {
        memmove( node->text, text, strlen( text ) );
        node->text[strlen( text )] = 0;
        return 0;
    }
    char name[VP_NAME];
    memset( name, 0, sizeof( name ) );
    memset( name, 0, sizeof( name ) );
#ifndef __mips__
    if ( n >= (NM_LONG)sizeof( name ) )      /* vendor: length not checked */
        n = sizeof( name ) - 1;
#endif
    memmove( name, text, n );
    role = RoleAssigned( vnt, name );
    if ( !role ) {
        role = (T_Role *)Malloc( sizeof( T_Role ) );
        if ( !role )
            return VP_NO_MEMORY;
        memset( role, 0, sizeof( T_Role ) );
        role->next = 0;
        strcpy( role->name, name );
        VP_ADD_ROLE( (T_VntHead *)vnt->data, role )
    }
    memmove( node->text, p + 2, strlen( text ) + ( text - p ) - 2 );
    node->text[strlen( text ) + ( text - p ) - 2] = 0;
    node->role = role;
    return 0;
}

/* The node at place of a .tnt file and all below it */
void MakeTree( T_VntPlay *vnt, T_TNTFileNode *parent, T_TNTFileNode **node, NM_LONG place )
{
    T_TNTRecord record;
    char text[VP_TEXT];
    int n;

    memset( text, 0, sizeof( text ) );
    if ( !*node ) {
        *node = (T_TNTFileNode *)Malloc( sizeof( T_TNTFileNode ) );
        if ( !*node )
            return;
    }
    memset( *node, 0, sizeof( T_TNTFileNode ) );
    ( *node )->time = 0;
    memset( ( *node )->text, 0, VP_TEXT );
    memset( ( *node )->chinese, 0, VP_TEXT );
    ( *node )->left = 0;
    ( *node )->right = 0;
    ( *node )->parent = parent;
    ( *node )->number = iNodeNum;
    iNodeNum++;
#ifndef __mips__
    if ( iNodeNum > 20000 )              /* a damaged file: nodes in a circle */
        return;
#endif
    fseek( vnt->fp, place, SEEK_SET );
    memset( &record, 0xff, sizeof( record ) );
    if ( fread( &record, 1, sizeof( record ), vnt->fp ) != sizeof( record ) )
        return;
#ifndef __mips__
    VP_BOUND( record.textLen, VP_TEXT )
#endif
    if ( record.textLen > 0 ) {
        fseek( vnt->fp, record.text, SEEK_SET );
#ifdef __mips__
        n = fread( text, 1, record.textLen, vnt->fp );  /* vendor: length not checked */
#else
        n = fread( text, 1, record.textLen < (NM_FILE_LONG)sizeof( text ) ? (int)record.textLen : (int)sizeof( text ) - 1, vnt->fp );
#endif
        text[n] = 0;
        ReplaceStr( text, '\r', ' ' );
        ExtractRolefromText( vnt, *node, text );
    }
    if ( record.chineseLen > 0 ) {
        fseek( vnt->fp, record.text + record.textLen, SEEK_SET );
#ifndef __mips__
        if ( record.chineseLen >= (NM_FILE_LONG)sizeof( text ) )
            record.chineseLen = sizeof( text ) - 1;
#endif
        n = fread( text, 1, record.chineseLen, vnt->fp );
        text[n] = 0;
        ReplaceStr( text, '\r', ' ' );
        ExtractRolefromText( vnt, *node, text );
    }
    ( *node )->time = record.time;
    if ( record.left != -1 )
        MakeTree( vnt, *node, &( *node )->left, record.left );
    if ( record.right != -1 )
        MakeTree( vnt, *node, &( *node )->right, record.right );
}

/* Never called; the name is ours. Waits ms, but not if the program ends. */
void NM_Wait( NM_DWORD ms )
{
    QTime t;

    t.start();
    do {
        if ( iCurSelBn == -1 )
            break;
        if ( t.elapsed() > 10 )
            usleep( 500 );
    } while ( (NM_DWORD)abs( t.elapsed() ) < ms );
}

/* ---- the lists of choices on the screen ---- */

#ifdef __mips__
#define VP_FREE_FONT(font)      /* vendor: never freed */
#else
#define VP_FREE_FONT(font) NM_DestroyLogFont( font );
#endif
/* font: the size of the lists and hints for a while */
#define VP_SET_FONT(size) \
    NM_SetFontSize( &font, size ); \
    { QFont *pf = NM_CreateLogFontIndirect( &font ); \
    NM_SelectFont( vnt->memDC, pf ); VP_FREE_FONT( pf ) }
#define VP_SMALL_FONT \
    font = NM_GetCurFont( vnt->memDC ); \
    VP_SET_FONT( 16 )
#define VP_DRAW_FRAME(rc) \
    NM_Rectangle( mem, rc.left, rc.top, rc.right, rc.bottom ); \
    if ( vnt->textColor == -1 ) \
        NM_SetBrushColor( mem, 0 ); \
    else \
        NM_SetBrushColor( mem, 0xffffff ); \
    NM_FillBox( mem, rc.left + 1, rc.top + 1, rc.right - rc.left - 1, rc.bottom - rc.top - 1 ); \
    NM_SetBrushColor( mem, NM_RGB2Pixel( mem, 0, 255, 255 ) );
#define VP_MARK_ROW(rc) \
    NM_FillBox( mem, rc.left + 1, rc.top + 1, rc.right - rc.left - 1, rc.bottom - rc.top );
#define VP_SHOW_SCREEN \
    if ( mem != dc ) \
        NM_BitBlt( mem, 0, 0, AC_W, AC_H, dc, 4, 4, 0 );

/* Which role is the user's? */
int AC_DrawActSelectOnScreen( T_VntPlay *vnt )
{
    NM_RECT rc[5];
    QPainter *dc = vnt->dc;
    QPainter *mem = 0;
    QFont font;
    T_Role *role = ( (T_VntHead *)vnt->data )->roles;
    short i = 0;
    short n = vnt->roleCount;

    if ( !role )
        return 0;
    rc[0].left = VP_LIST_LEFT;
    rc[0].top = n * -VP_LIST_ROW + VP_LIST_BOTTOM;
    rc[0].right = VP_LIST_RIGHT;
    rc[0].bottom = VP_LIST_BOTTOM;
    for ( i = 1; i < n + 1; i++ ) {
        rc[i].left = VP_LIST_LEFT;
        rc[i].top = ( n - i ) * -VP_LIST_ROW + VP_LIST_BOTTOM - VP_LIST_ROW;
        rc[i].right = VP_LIST_RIGHT;
        rc[i].bottom = ( n - i ) * -VP_LIST_ROW + VP_LIST_BOTTOM;
    }
    mem = vnt->memDC;
    if ( !mem )
        mem = dc;
    VP_SMALL_FONT
    VP_DRAW_FRAME( rc[0] )
    switch ( vnt->actorSel ) {
    case 0:
        VP_MARK_ROW( rc[1] )
        break;
    case 1:
        VP_MARK_ROW( rc[2] )
        break;
    case 2:
        VP_MARK_ROW( rc[3] )
        break;
    case 3:
        VP_MARK_ROW( rc[4] )
        break;
    }
    QTextCodec *codec;
    if ( vnt->charset == VP_GBK )
        codec = QTextCodec::codecForName( "gbk" );
    else if ( vnt->charset == VP_KOREAN )
        codec = QTextCodec::codecForName( "eucKR" );
    else
        codec = QTextCodec::codecForName( "ISO8859-2" );
    for ( i = 1; i < n + 1; i++ ) {
        {
            QString s = codec->toUnicode( role->name, strlen( role->name ) );
            QRect r( rc[i].left, rc[i].top - 1, rc[i].right - rc[i].left, rc[i].bottom - rc[i].top + 2 );
            mem->drawText( r, 36, s, s.length() );
        }
        role = role->next;
        if ( !role )
            break;
    }
    VP_SHOW_SCREEN
    VP_SET_FONT( vnt->fontSize )
    return 0;
}

/* ---- loading ---- */

#ifdef __mips__
#define VP_TAG(to, from, end) memmove( to, from, end - ( from ) );
#else                                   /* vendor: length not checked */
#define VP_TAG(to, from, end) \
    if ( end >= ( from ) ) \
        qstrncpy( to, from, QMIN( end - ( from ) + 1, (int)sizeof( to ) ) );
#endif
/* A line of a .lrc file: [tag:value], or [min:s.1/100 s]...text, or more of the text before */
int makeOneLyric( T_VntPlay *vnt, const char *line )
{
    static T_Role *role;
    char mark[3] = { 0 };
    T_Lyric *lyric = VP_LRC( vnt );

    if ( !lyric || !line )
        return VP_FAIL;
    const char *p = strchr( line, '[' );
    if ( !p ) {
        if ( line[0] == '\r' && line[1] == '\n' && strlen( line ) == 2 )
            return 0;
        T_LyricNode *node = lyric->last;
#ifndef __mips__
        if ( !node || strlen( node->text ) + strlen( line ) >= sizeof( node->text ) )
            return 0;
#endif
        memmove( node->text + strlen( node->text ), line, strlen( line ) );
        return 0;
    }
    const char *colon = strchr( line, ':' );
    if ( !colon )
        return VP_FAIL;
    const char *end = strchr( line, ']' );
    if ( !end )
        return VP_FAIL;
    char tag[3] = { 0 };
    memmove( tag, p + 1, 2 );
    if ( !strcmp( tag, "ti" ) ) {
        VP_TAG( lyric->title, p + 4, end )
        return 0;
    }
    if ( !strcmp( tag, "ar" ) ) {
        VP_TAG( lyric->artist, p + 4, end )
        return 0;
    }
    if ( !strcmp( tag, "al" ) ) {
        VP_TAG( lyric->album, p + 4, end )
        return 0;
    }
    if ( !strcmp( tag, "by" ) ) {
        VP_TAG( lyric->by, p + 4, end )
        return 0;
    }
    if ( !strcmp( tag, "of" ) ) {
        char number[10] = { 0 };
        VP_TAG( number, colon + 1, end )
        lyric->offset = atoi( number );
        return 0;
    }
    if ( !strcmp( tag, "au" ) ) {
#ifndef __mips__
        if ( !lyric->last )
            return 0;
#endif
        memmove( lyric->last->chinese, end + 1, strlen( line ) + ( line - end ) - 1 );
        return 0;
    }
    int min = 0, sec = 0, part = 0;
    QString s( line );
    if ( sscanf( s.ascii(), "[%d:%d.%d]", &min, &sec, &part ) != 3
         && sscanf( s.ascii(), "[%d:%d]", &min, &sec ) != 2 ) {
        printf( "-------pcLyricLine=%s-----------\n", line );
        return 0;
    }
    NM_LONG times[17];
    int n = 0;
#ifdef __mips__
    while ( sscanf( s.ascii(), "[%d:%d.%d]", &min, &sec, &part ) == 3 ) {
#else
    while ( sscanf( s.ascii(), "[%d:%d.%d]", &min, &sec, &part ) == 3 && n < 17 ) {
#endif
#ifndef __mips__
        if ( n == 16 )
            break;
        for ( int digits = s.find( ']' ) - s.find( '.' ) - 1; digits > 0 && digits < 3; digits++ )
            part *= 10;                 /* now it is ms */
#endif
        /* vendor: part, hundredths, is taken for ms */
        times[n] = ( min * 60 + sec ) * 1000 + part;
        n++;
        s.remove( 0, s.find( ']' ) + 1 );
    }
    /* vendor: no place for the third number; the one of the call before was still on the stack */
#ifdef __mips__
#define VP_PART
#else
#define VP_PART , &part
#endif
#ifdef __mips__
    while ( sscanf( s.ascii(), "[%d:%d.%d]", &min, &sec VP_PART ) == 2 ) {
#else
    while ( sscanf( s.ascii(), "[%d:%d.%d]", &min, &sec VP_PART ) == 2 && n < 17 ) {
#endif
#ifndef __mips__
        if ( n == 17 )
            break;
#endif
        times[n] = ( min * 60 + sec ) * 1000;
        n++;
        s.remove( 0, s.find( ']' ) + 1 );
    }
    for ( int i = 0; i < n; i++ ) {
        T_LyricNode *node = (T_LyricNode *)Malloc( sizeof( T_LyricNode ) );
        memset( node, 0, sizeof( T_LyricNode ) );   /* vendor: before it is checked */
        if ( !node )
            return VP_FAIL;
        memset( node->text, 0, sizeof( node->text ) );
        memset( node->chinese, 0, sizeof( node->chinese ) );
        node->time = 0;
        node->prev = 0;
        node->next = 0;
        node->role = 0;
        times[i] -= lyric->offset;
        node->time = times[i];
        if ( !lyric->last ) {
            lyric->last = node;
            lyric->first = node;
        } else {
            T_LyricNode *next = lyric->first;
            while ( next ) {
                if ( node->time < next->time ) {
                    if ( next->prev ) {
                        node->prev = next->prev;
                        next->prev->next = node;
                    } else {
                        node->prev = 0;
                        lyric->first = node;
                    }
                    node->next = next;
                    next->prev = node;
                    iNodeNum++;
                    break;
                }
                next = next->next;
            }
            if ( !next ) {
                lyric->last->next = node;
                node->prev = lyric->last;
                node->number = iNodeNum;
                lyric->last = node;
                iNodeNum++;
            }
        }
        mark[0] = ':';
        mark[1] = ' ';
        mark[2] = 0;
        const char *text = strstr( end, mark );
        if ( text ) {
            char name[VP_NAME];
            memset( name, 0, sizeof( name ) );
            memset( name, 0, sizeof( name ) );
#ifndef __mips__
            memmove( name, end + 1, QMIN( text - end - 1, VP_NAME - 1 ) );
#else
            memmove( name, end + 1, text - end - 1 );
#endif
            role = RoleAssigned( vnt, name );
            if ( !role ) {
                role = (T_Role *)Malloc( sizeof( T_Role ) );
                if ( !role )
                    return VP_NO_MEMORY;
                memset( role, 0, sizeof( T_Role ) );
                role->next = 0;
                strcpy( role->name, name );
                VP_ADD_ROLE( lyric, role )
            }
            memmove( node->text, text + 2, strlen( line ) - ( text - line ) - 2 );
            node->role = role;
        } else
            strcpy( node->text, s.ascii() );
    }
    return 0;
}

/* In small letters */
static inline void lower( char *text )
{
    unsigned int len = strlen( text );
    unsigned int i = 0;

    for ( i = 0; i < len; i++ ) {
        if ( *text >= 'A' && *text <= 'Z' )
            *text += 32;
        text++;
    }
}

static inline char nwcCharset( FILE *fp )
{
    char *name = (char *)Malloc( 40 );
    if ( !name )
        return 99;
    memset( name, 0, 40 );
    if ( !fp )
        return 99;
    fseek( fp, 38, SEEK_SET );
    fread( name, 1, 26, fp );
    lower( name );
    if ( strstr( name, ".nwc" ) || strstr( name, ".nws" ) ) {
        char charset;
        fseek( fp, 34, SEEK_SET );
        fread( &charset, 1, 1, fp );
        return charset;                 /* vendor: name is not freed */
    }
    free( name );
    return 99;
}

/* The sentences of all items */
static inline int nwcCount( FILE *fp )
{
    int count = 0;
    int chinese = 0, text = 0, sound = 0;
    int units = nwcUnits( fp );

    for ( int unit = 0; unit < units; unit++ ) {
        int parts = nwcParts( fp, unit );
        for ( int part = 0; part < parts; part++ ) {
            int items = nwcItems( fp, unit, part );
            for ( int item = 0; item < items; item++ ) {
                nwcItem( fp, unit, part, item, &text, &chinese, &sound );
                count += nwcSentences( fp, sound );
            }
        }
    }
    return count;
}

/* The name before the colon of a text, at most 11 characters and no digits */
static inline void nwcRole( const char *text, char *name )
{
    char *buf = (char *)Malloc( 12 );
    int i = 0;

    if ( !buf )
        return;
    while ( text[i] ) {
        if ( text[i] == ':' ) {
            if ( i > 0 ) {
                buf[i] = 0;
                strcpy( name, buf );
            }
            free( buf );
            return;
        }
        if ( text[i] >= '0' && text[i] <= '9' )
            break;
        if ( i == 11 )
            break;
        buf[i] = text[i];
        i++;
    }
    name[0] = 0;
    free( buf );
}

static inline void nwcSound( FILE *fp, NM_LONG place, NM_LONG row, T_NWCFileNode *node )
{
    int places = 0, sounds = 0, sound = 0, len = 0;

    if ( !fp )
        return;
    fseek( fp, 70, SEEK_SET );
    VP_READ3( places, 64 )
    VP_READ3( sounds, 64 )
    fseek( fp, places + place + row * 3 + 1, SEEK_SET );
    fread( &sound, 3, 1, fp );
    fseek( fp, sound + sounds, SEEK_SET );
    fread( &len, 3, 1, fp );
    node->sound = sound + 3 + sounds;
    node->soundLen = len;
}

/* Sentence number of all: its item's places and its row there */

/* Sentence number of all: its texts, its role and the place of its sound */
static inline void nwcNode( T_VntPlay *vnt, int number, T_NWCFileNode *node )
{
    FILE *fp = vnt->fp;
    int chinese = 0, text = 0, sound = 0;

    node->number = number;
    int k = 0;
    int units = nwcUnits( fp );
    for ( int unit = 0; unit < units; unit++ ) {
        int parts = nwcParts( fp, unit );
        for ( int part = 0; part < parts; part++ ) {
            int items = nwcItems( fp, unit, part );
            for ( int item = 0; item < items; item++ ) {
                nwcItem( fp, unit, part, item, &text, &chinese, &sound );
                int rows = nwcSentences( fp, sound );
                for ( int row = 0; row < rows; row++ ) {
                    if ( k == number ) {
                        char name[VP_NAME] = { 0 };
                        nwcText( fp, text, row, node->text VP_SIZE( sizeof( node->text ) ) );
                        nwcRole( node->text, name );
                        if ( name[0] ) {
                            T_Role *role = ( (T_VntHead *)vnt->data )->roles;
                            while ( role ) {
                                if ( !strcmp( role->name, name ) )
                                    break;
                                role = role->next;
                            }
                            if ( !role ) {
                                role = (T_Role *)Malloc( sizeof( T_Role ) );
                                memset( role, 0, sizeof( T_Role ) );
                                strcpy( role->name, name );
                                T_VntHead *head = (T_VntHead *)vnt->data;
                                if ( !head->lastRole ) {
                                    head->lastRole = role;
                                    head->roles = role;
                                } else
                                {
                                    head->lastRole->next = role;    /* vendor: lastRole stays, so there are only two */
#ifndef __mips__
                                    head->lastRole = role;
#endif
                                }
                            }
                            node->role = role;
                        } else
                            node->role = 0;
                        nwcText( fp, chinese, row, node->chinese VP_SIZE( sizeof( node->chinese ) ) );
                        nwcSound( fp, sound, row, node );
                        return;
                    }
                    k++;
                }
            }
        }
    }
}


unsigned char NM_LoadFileVntPlay( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    switch ( vnt->kind ) {
    case VP_LYRIC: {
        T_Lyric *lyric = VP_LRC( vnt );
        char line[VP_TEXT];
        NM_LONG n = 0;
        memset( lyric, 0, sizeof( T_Lyric ) );
        vnt->charset = VP_LATIN;
        memset( line, 0, sizeof( line ) );
        fseek( vnt->fp, 0, SEEK_SET );
        iNodeNum = 0;
        while ( !feof( vnt->fp ) ) {
            memset( line, 0, sizeof( line ) );
            if ( !fgets( line, sizeof( line ), vnt->fp ) ) {
                VP_LOG( 1517 );
                break;
            }
            if ( makeOneLyric( vnt, line ) == 1 ) {
                VP_LOG( 1523 );
                return VP_FAIL;
            }
        }
#ifndef __mips__
        if ( !lyric->first )
            return VP_FAIL;
#endif
        T_LyricNode *node = lyric->first;
#ifdef __mips__
        while ( node || n <= iNodeNum ) {   /* vendor: a file without texts crashes */
#else
        while ( node ) {
#endif
            node->number = n;
            n++;
            node = node->next;
        }
        lyric->cur = lyric->first;
        vnt->count = iNodeNum + 1;
        break;
    }
    case VP_TNT: {
        T_TNTFile *tnt = VP_TREE( vnt );
        T_TNTFileNode *pre;
        memset( tnt, 0, sizeof( T_TNTFile ) );
        memset( &tnt->header, 0, sizeof( T_TNTHeader ) );
        tnt->root = 0;
        vnt->charset = VP_LATIN;
        fread( &tnt->header, sizeof( T_TNTHeader ), 1, vnt->fp );
        iNodeNum = 0;
        MakeTree( vnt, 0, &tnt->root, sizeof( T_TNTHeader ) );
#ifndef __mips__
        if ( !tnt->root )
            return VP_FAIL;
        vnt->count = iNodeNum;          /* vendor: one more, which the random order did not find */
#else
        vnt->count = iNodeNum + 1;
#endif
        tnt->cur = tnt->root;
        tnt->root->typeset = 0;
        pre = 0;
        FirstOrderThreading( &pre, tnt->root );
        T_TNTFileNode *node = tnt->root;
        while ( node ) {
            T_TNTFileNode *next = FirstOrderSuc( node );
            if ( !next )
                break;
            node = next;
        }
        tnt->last = node;
        break;
    }
    case VP_NWC: {
        T_NWCFile *nwc = VP_DIALOGUE( vnt );
        char names[4][VP_NAME];
        int count;
        memset( nwc, 0, sizeof( T_NWCFile ) );
        nwc->cur = 0;
        nwc->first = 0;
        nwc->last = 0;
        nwc->roles = 0;
        nwc->lastRole = 0;
        nwc->actor = 0;
        nwc->reserved = 0;
        vnt->charset = nwcCharset( vnt->fp );
        count = nwcCount( vnt->fp );
        if ( count <= 0 )
            return VP_FAIL;
        memset( names, 0, sizeof( names ) );
        vnt->count = count;
        for ( int i = 0; i < count; i++ ) {
            T_NWCFileNode *node = (T_NWCFileNode *)Malloc( sizeof( T_NWCFileNode ) );
            if ( !node )
                return VP_FAIL;
            memset( node, 0, sizeof( T_NWCFileNode ) );
            nwcNode( vnt, i, node );
            if ( nwc->last ) {
                nwc->last->next = node;
                node->prev = nwc->last;
                nwc->last = node;
            } else {
                nwc->first = node;
                nwc->last = node;
            }
        }
        nwc->cur = nwc->first;
        nwc->cur->typeset = 0;
        break;
    }
    }
    vnt->random = (NM_LONG *)malloc( ( vnt->count + 1 ) * sizeof( NM_LONG ) );
    memset( vnt->random, 0, ( vnt->count + 1 ) * sizeof( NM_LONG ) );
    return 0;
}

int NM_InitVntPlay( T_VntPlay *vnt )
{
    if ( !vnt || !vnt->memDC )
        return VP_FAIL;
    vnt->rowH = NM_GetFontHeight( vnt->memDC ) + 2;
    if ( !vnt->rowH )
        vnt->rows = 1;
    else
        vnt->rows = 160 / vnt->rowH;
    return NM_LoadFileVntPlay( vnt );
}

/* file: the sound of a song or .vnt file (becomes the name of the text), or a dialogue */
int InitVntData( T_VntPlay *vnt, QWidget *w, QString &file )
{
    QString ext;
    QString sound( file );
    NM_LONG fd;
    FILE *fp;

    if ( !vnt )
        return VP_FAIL;
    NM_DestroyVntPlay( vnt );
    NM_InitVntPlayVar( vnt );
    fd = open( VP_HOST( sound.ascii() ), O_RDONLY );
    ext = file.right( 4 ).lower();
    vnt->soundKind = 0;
    memset( vnt->path, 0, sizeof( vnt->path ) - 1 );
#ifdef NOAH_HOST_PORT
    qstrncpy( vnt->path, sound.ascii(), sizeof( vnt->path ) );
#else
    strcpy( vnt->path, sound.ascii() );
#endif
    if ( ext.compare( QString( ".mp3" ) ) == 0 ) {
        file.replace( file.length() - 4, 4, QString( ".lrc" ) );
        vnt->kind = VP_LYRIC;
    } else if ( ext.compare( QString( ".vnt" ) ) == 0 ) {
        file.replace( file.length() - 4, 4, QString( ".tnt" ) );
        vnt->kind = VP_TNT;
    } else if ( ext.compare( QString( ".nwc" ) ) == 0 || ext.compare( QString( ".nws" ) ) == 0 ) {
        vnt->soundKind = 1;
        vnt->kind = VP_NWC;
    }
    fp = fopen( VP_HOST( file.ascii() ), "rb" );
    if ( !fp ) {
        if ( vnt->kind == VP_LYRIC || vnt->kind == VP_TNT )
            printf( "------------LRC file is no exit--------------\n" );
#ifndef __mips__
        if ( fd >= 0 )
            close( fd );
#endif
        return VP_FAIL;
    }
    if ( vnt->kind == VP_LYRIC )
        vnt->data = &m_tLyric;
    else if ( vnt->kind == VP_TNT )
        vnt->data = &m_tTNTFile;
    else
        vnt->data = &m_tNWCFile;
    if ( NM_CreateVntPlay( vnt, fd, fp, w ) ) {
        NM_DestroyVntPlay( vnt );
        return VP_FAIL;
    }
    if ( NM_InitVntPlay( vnt ) )
        return VP_FAIL;
    return 0;
}

/* ---- the screen ---- */

/* rows of a text for NM_ACTextOutLen() and NM_RowTextOut() */
enum { VP_TEXT_GBK = 0, VP_TEXT_LATIN = 1, VP_TEXT_KOREAN = 2 };

#define VP_TEXT_OUT(x, codec, text, len) \
    { \
        QString s = codec->toUnicode( text, len ); \
        dc->drawText( x, y + dc->fontMetrics().ascent() - 2, s ); \
    }
/* n bytes of text by way of part, at column x of the line */
#define VP_PART_OUT(set, name, text, n, x) \
    NM_GetTextExtentPoint( dc, text, n, 0x7fffffff, 0, 0, 0, &size ); \
    memcpy( part, text, n ); \
    set QTextCodec::codecForName( name )->toUnicode( part, n ); \
    memset( part, 0, sizeof( part ) ); \
    dc->drawText( x, y + dc->fontMetrics().ascent() - 2, s ); \
    w += size.cx;

/* len bytes of text; in Korean dialogues the sign 02 stands before each Korean character of a
 * text in GBK */
NM_BOOL NM_ACTextOutLen( QPainter *dc, NM_LONG x, NM_LONG y, const char *text, NM_LONG len, NM_LONG charset )
{
    QTextCodec *codec;

    if ( !dc )
        return NM_FALSE;
    if ( !text )
        return NM_FALSE;
    if ( charset == VP_TEXT_GBK )
        codec = QTextCodec::codecForName( "gbk" );
    else if ( charset == VP_TEXT_LATIN )
        codec = QTextCodec::codecForName( "ISO8859-2" );
    else if ( charset == VP_TEXT_KOREAN )
        codec = QTextCodec::codecForName( "eucKR" );
    if ( m_tVntPlay.charset == VP_KOREAN && charset == VP_TEXT_GBK ) {
        char part[255] = { 0 };
        char buf[255] = { 0 };
        NM_LONG marks[255] = { 0 };
        NM_SIZE size;
        NM_LONG n;
        NM_LONG count = 0;
        NM_LONG i = 0;
        NM_LONG k = 0;
        NM_LONG w = 0;
        size.cx = 0;
        size.cy = 0;
        unsigned long m = strlen( text ) < (unsigned long)len ? strlen( text ) : len;
        n = m;
#ifdef __mips__
        if ( m > 255 )
            n = 255;
        strcpy( buf, text );            /* vendor: length not checked */
#else
        if ( m > 254 )
            n = 254;
        strncpy( buf, text, sizeof( buf ) - 1 );
#endif
        for ( i = 0, k = 0; i < n; i++ ) {
            buf[k] = buf[i];
            if ( buf[k] == 2 ) {
                marks[count++] = k;
                k--;
            }
            k++;
        }
        buf[k] = 0;
        if ( count ) {
            for ( i = 0; i < count; i++ ) {
                if ( i == 0 ) {
                    if ( m_tVntPlay.koreanFirst == 1 ) {
                        VP_PART_OUT( QString s =, "eucKR", buf, 2, x )
                        m_tVntPlay.koreanFirst = 0;
                    } else {
                        VP_PART_OUT( QString s =, "gbk", buf, marks[0], x )
                        VP_PART_OUT( s =, "eucKR", buf + marks[0], 2, x + w )
                    }
                    if ( marks[count - 1] == (NM_LONG)strlen( buf ) ) {
                        count--;
                        m_tVntPlay.koreanFirst = 1;
                    }
                } else {
                    VP_PART_OUT( QString s =, "gbk", buf + marks[i - 1] + 2, marks[i] - marks[i - 1] - 2, x + w )
                    VP_PART_OUT( s =, "eucKR", buf + marks[i], 2, x + w )
                }
            }
#ifdef __mips__
            n = marks[count - 1];
#else
            n = count ? marks[count - 1] : (NM_LONG)strlen( buf );
#endif
            if ( n + 2 < strlen( buf ) - 1 )
                VP_TEXT_OUT( x + w, QTextCodec::codecForName( "gbk" ), buf + n + 2, strlen( buf ) - n - 2 )
        } else
            VP_TEXT_OUT( x, codec, buf, (unsigned long)len <= strlen( buf ) ? len : strlen( buf ) )
    } else
        VP_TEXT_OUT( x, codec, text, (unsigned long)len <= strlen( text ) ? len : strlen( text ) )
    return NM_TRUE;
}

/* Text with the custom characters */
int NM_RowTextOut( QPainter *dc, NM_LONG x, NM_LONG y, unsigned char *text, NM_LONG len, NM_BOOL custom,
                   NM_LONG charset )
{
    NM_LONG i = 0;
    NM_LONG w = 0;
    NM_LONG mode = 0;

    if ( !text )
        return VP_FAIL;
    if ( custom )
        mode = 7;
    while ( i < len ) {
        unsigned char *p = text + i;
        if ( mode == 7 ) {
            if ( *p == 7 ) {
                mode = 0;
                i++;
            } else {
                NM_DrawCustomChar( dc, x + w, y, *p, 7 );
                w += NM_GetCustomCharWidth( 1 );
                i++;
            }
        } else if ( *p == 7 ) {
            mode = 7;
            i++;
        } else if ( *p == 6 || *p == 8 ) {
            NM_DrawCustomChar( dc, x + w, y, p[1], *p );
            w += NM_GetCustomCharWidth( p[1] - 6 );     /* vendor: p[1] */
            i += 2;
        } else if ( *p == '\r' || *p == '\n' )
            break;
        else {
            int unit = 0;
            NM_SIZE size;
            size.cx = 0;
            size.cy = 0;
            NM_LONG left = len - i;
            NM_LONG n = 0;
            while ( n < left ) {
                if ( p[n] == 6 )
                    break;
                if ( p[n] == 7 )
                    break;
                if ( p[n] == 8 )
                    break;
                if ( p[n] == '\r' )
                    break;
                if ( p[n] == '\n' )
                    break;
                NM_GetTextFirstUnitLen( p + n, left - n, &unit );
                n += unit;
            }
            NM_GetTextExtentPoint( dc, (const char *)p, n, 0x7fffffff, 0, 0, 0, &size );
            NM_ACTextOutLen( dc, x + w, y, (const char *)p, n, charset );
            w += size.cx;
            i += n;
        }
    }
    return 0;
}

/* The picture behind the texts; from y the same place as of the window */
#ifdef NOAH_HOST_RESIZE         /* the window has it in its size */
#define VP_BACKGROUND(y, h) \
    const QPixmap *background = ( (QWidget *)vnt->dc->device() )->backgroundPixmap(); \
    if ( background ) \
        vnt->memDC->drawPixmap( 0, y, *background, 4, ( y ) + 4, AC_W, h );
#else
#define VP_BACKGROUND(y, h) \
    QPixmap background( 320, 214 ); \
    background.convertFromImage( \
        QImage( QString( QPEApplication::qpeDir() += QString( "pics/np1000/Acsync/" ) ) + acPictures.back ) ); \
    vnt->memDC->drawPixmap( 0, y, background, 4, ( y ) + 4, 294, h );
#endif

/* The current sentence, and hint below it */
int NM_DrawVntPlay( T_VntPlay *vnt, const char *hint )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    NM_LONG charset = VP_TEXT_GBK;
    char **rows = 0;
    int show = 0;
    int both = 0;
    T_TNTFile *tnt = 0;
    T_Lyric *lyric = 0;
    T_NWCFile *nwc = 0;
    NM_LONG y = 0;
    QPainter *dc = vnt->dc;
    QPainter *mem = vnt->memDC ? vnt->memDC : dc;
    memset( &vnt->wordRect, 0, sizeof( NM_RECT ) );
    if ( vnt->textColor == -1 )
        NM_SetTextColor( mem, 0xffffff );
    else
        NM_SetTextColor( mem, 0 );
    VP_BACKGROUND( 0, AC_H )
    switch ( vnt->kind ) {
    case VP_LYRIC:
        lyric = VP_LRC( vnt );
        if ( !lyric )
            return VP_FAIL;
        if ( vnt->show != VP_SHOW_BOTH ) {
            if ( vnt->show == VP_SHOW_TEXT ) {
                rows = lyric->cur->rows;
                show = 1;
            } else if ( vnt->show == VP_SHOW_CHINESE ) {
                if ( !vnt->noChinese ) {
                    rows = lyric->cur->chineseRows;
                    show = 1;
                }
            }
        } else {
            both = 1;
            rows = lyric->cur->rows;
            show = 1;
        }
        break;
    case VP_TNT:
        tnt = VP_TREE( vnt );
        if ( !tnt )
            return VP_FAIL;
        if ( vnt->show == VP_SHOW_BOTH ) {
            both = 1;
            rows = tnt->cur->rows;
            show = 1;
        } else if ( vnt->show == VP_SHOW_TEXT ) {
            rows = tnt->cur->rows;
            show = 1;
        } else if ( vnt->show == VP_SHOW_CHINESE ) {
            rows = tnt->cur->chineseRows;
            show = 1;
        }
        break;
    case VP_NWC:
        nwc = VP_DIALOGUE( vnt );
        if ( !nwc )
            return VP_FAIL;
        if ( vnt->show != VP_SHOW_BOTH ) {
            if ( vnt->show == VP_SHOW_TEXT ) {
                rows = nwc->cur->rows;
                show = 1;
                if ( vnt->charset == VP_GBK )
                    charset = VP_TEXT_GBK;
                else if ( vnt->charset == VP_KOREAN )
                    charset = VP_TEXT_KOREAN;
                else
                    charset = VP_TEXT_LATIN;
            } else if ( vnt->show == VP_SHOW_CHINESE ) {
                rows = nwc->cur->chineseRows;
                show = 1;
            }
        } else {
            both = 1;
            rows = nwc->cur->rows;
            show = 1;
            if ( vnt->charset == VP_GBK )
                charset = VP_TEXT_GBK;
            else if ( vnt->charset == VP_KOREAN )
                charset = VP_TEXT_KOREAN;
            else
                charset = VP_TEXT_LATIN;
        }
        break;
    }
again:
    if ( show && rows ) {
        for ( int i = 0; i < VP_ROWS; i++ ) {
            NM_LONG n;
            if ( !rows[i] || !*rows[i] )
                break;
            if ( rows[i + 1] )
                n = strlen( rows[i] ) - strlen( rows[i + 1] );
            else
                n = strlen( rows[i] );
            if ( n <= 0 || y >= AC_H - 4 )
                break;
            NM_RowTextOut( mem, 1, y, (unsigned char *)rows[i], n, NM_FALSE, charset );
            y += vnt->rowH;
        }
    }
    if ( both ) {
        switch ( vnt->kind ) {
        case VP_LYRIC:
            if ( !lyric )
                return VP_FAIL;
            both = 0;
            if ( !vnt->noChinese ) {
                rows = lyric->cur->chineseRows;
                goto again;
            }
            break;
        case VP_TNT:
            if ( !tnt )
                return VP_FAIL;
            both = 0;
            rows = tnt->cur->chineseRows;
            goto again;
        case VP_NWC:
            if ( !nwc )
                return VP_FAIL;
            both = 0;
            charset = VP_TEXT_GBK;
            rows = nwc->cur->chineseRows;
            goto again;
        }
    }
    if ( m_tVntPlay.promptShown == 1
         && ( m_tVntPlay.state == VP_FL_PROMPT || m_tVntPlay.state == VP_ACT_SELECT
              || m_tVntPlay.state == VP_ACT_PROMPT ) )
        return 0;
    if ( hint && *hint ) {
        NM_LONG w = 0;
        QFont font;
        VP_SMALL_FONT
        NM_GetTextWidth( mem, (unsigned char *)hint, strlen( hint ), &w );
        NM_LONG x = ( AC_W - w ) / 2;
        VP_BACKGROUND( AC_H - 30, 30 )
        NM_GetFontHeight( mem );
        NM_TextOutLen( mem, x, AC_H - 18, hint, strlen( hint ) );
        VP_SET_FONT( vnt->fontSize )
    }
    if ( mem != dc )
        NM_BitBlt( mem, 0, 0, AC_W, AC_H, dc, 4, 4, 0 );
    return 0;
}

int NM_PlayCurPageVntPlay( T_VntPlay *vnt, const char *hint )
{
    if ( !vnt || !vnt->data )
        return VP_FAIL;
    NM_CountUnitTimeOut( vnt );
    NM_TypeSetVntPlay( vnt );
    if ( NM_DrawVntPlay( vnt, hint ) )
        return VP_FAIL;
    return 0;
}

int NM_DrawHintStr( T_VntPlay *vnt, const char *hint )
{
    NM_LONG w = 0;
    QFont font;

    if ( !vnt || !vnt->data || !hint )
        return VP_FAIL;
    QPainter *dc = vnt->dc;
    QPainter *mem = vnt->memDC ? vnt->memDC : dc;
    VP_SMALL_FONT
    NM_GetTextWidth( mem, (unsigned char *)hint, strlen( hint ), &w );
    NM_LONG x = ( AC_W - w ) / 2;
    VP_BACKGROUND( AC_H - 32, 32 )
    NM_GetFontHeight( mem );
    NM_TextOutLen( mem, x, AC_H - 18, hint, strlen( hint ) );
    if ( mem != dc )
        NM_BitBlt( mem, 0, AC_H - 32, AC_W, 32, dc, 4, AC_H - 28, 0 );
    VP_SET_FONT( vnt->fontSize )
    return 0;
}

int NM_ClearHint( T_VntPlay *vnt )
{
    QPainter *dc = vnt->dc;
    QPainter *mem = vnt->memDC;

    if ( !mem )
        mem = dc;
    NM_GetFontHeight( mem );
    VP_BACKGROUND( AC_H - 16, 16 )
    if ( mem != dc )
        NM_BitBlt( mem, 0, AC_H - 16, AC_W, 16, dc, 4, AC_H - 12, 0 );
    return 0;
}

/* Never called; the name is ours. out 0: only the length */
int NM_gbk_conv_to_utf8( const char *in, char *out )
{
    QString s;
    unsigned int len = 0;

    s = QTextCodec::codecForName( "gbk" )->toUnicode( in );
    QCString text;
    text = s.utf8();
    const char *p = text.data();
    if ( p )
        len = strlen( p );
    if ( out )
        memmove( out, p, len );
    return len;
}

/* After the role play */
int AC_DrawACPromtOnScreen( T_VntPlay *vnt )
{
    QPainter *dc = vnt->dc;
    char again[50] = { 0 };
    char compare[50] = { 0 };
    char leave[50] = { 0 };
    NM_RECT rc[4];
    QPainter *mem = 0;
    QFont font;

    VP_GBK_TEXT( again, "again act" );
    VP_GBK_TEXT( compare, "again act compare" );
    VP_GBK_TEXT( leave, "exit act" );
    VP_LIST_FRAME( rc[0], 3 )
    for ( short i = 1; i < 4; i++ ) {
        VP_LIST_RECT( rc[i], i, 3 )
    }
    mem = vnt->memDC;
    if ( !mem )
        mem = dc;
    VP_SMALL_FONT
    VP_DRAW_FRAME( rc[0] )
    switch ( vnt->promptSel ) {
    case 0:
        VP_MARK_ROW( rc[1] )
        break;
    case 1:
        VP_MARK_ROW( rc[2] )
        break;
    case 2:
        VP_MARK_ROW( rc[3] )
        break;
    }
    NM_DrawText( mem, again, -1, &rc[1], 36 );
    NM_DrawText( mem, compare, -1, &rc[2], 36 );
    NM_DrawText( mem, leave, -1, &rc[3], 36 );
    VP_SHOW_SCREEN
    VP_SET_FONT( vnt->fontSize )
    return 0;
}

/* After reading a sentence */
int AC_DrawFLPromtOnScreen( T_VntPlay *vnt )
{
    QPainter *dc = vnt->dc;
    char again[50] = { 0 };
    char compare[50] = { 0 };
    char leave[50] = { 0 };
    char before[50] = { 0 };
    char next[50] = { 0 };
    NM_RECT rc[6];
    QPainter *mem = 0;
    QFont font;

    VP_GBK_TEXT( again, "again reread" );
    VP_GBK_TEXT( compare, "again reread compare" );
    VP_GBK_TEXT( leave, "exit reread" );
    VP_GBK_TEXT( before, "FLReadForward" );
    VP_GBK_TEXT( next, "FLReadNext" );
    VP_LIST_FRAME( rc[0], 5 )
    for ( short i = 1; i < 6; i++ ) {
        VP_LIST_RECT( rc[i], i, 5 )
    }
    mem = vnt->memDC;
    if ( !mem )
        mem = dc;
    VP_SMALL_FONT
    VP_DRAW_FRAME( rc[0] )
    switch ( vnt->promptSel ) {
    case 0:
        VP_MARK_ROW( rc[3] )
        break;
    case 1:
        VP_MARK_ROW( rc[4] )
        break;
    case 2:
        VP_MARK_ROW( rc[5] )
        break;
    case 3:
        VP_MARK_ROW( rc[1] )
        break;
    case 4:
        VP_MARK_ROW( rc[2] )
        break;
    }
    NM_DrawText( mem, before, -1, &rc[1], 36 );
    NM_DrawText( mem, next, -1, &rc[2], 36 );
    NM_DrawText( mem, again, -1, &rc[3], 36 );
    NM_DrawText( mem, compare, -1, &rc[4], 36 );
    NM_DrawText( mem, leave, -1, &rc[5], 36 );
    VP_SHOW_SCREEN
    VP_SET_FONT( vnt->fontSize )
    return 0;
}

int AC_OnKeyUpPrompt( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    if ( vnt->state == VP_FL_PROMPT ) {
        switch ( vnt->promptSel ) {
        case 0:
            vnt->promptSel = 4;
            break;
        case 1:
            vnt->promptSel = 0;
            break;
        case 2:
            vnt->promptSel = 1;
            break;
        case 3:
            vnt->promptSel = 2;
            break;
        case 4:
            vnt->promptSel = 3;
            break;
        }
        AC_DrawFLPromtOnScreen( vnt );
    } else if ( vnt->state == VP_ACT_PROMPT ) {
        switch ( vnt->promptSel ) {
        case 0:
            vnt->promptSel = 2;
            break;
        case 1:
            vnt->promptSel = 0;
            break;
        case 2:
            vnt->promptSel = 1;
            break;
        }
        AC_DrawACPromtOnScreen( vnt );
    } else if ( vnt->state == VP_ACT_SELECT ) {
        switch ( vnt->roleCount ) {
        case 1:
            vnt->actorSel = 0;
            break;
        case 2:
            switch ( vnt->actorSel ) {
            case 0:
                vnt->actorSel = 1;
                break;
            case 1:
                vnt->actorSel = 0;
                break;
            }
            break;
        case 3:
            switch ( vnt->actorSel ) {
            case 0:
                vnt->actorSel = 2;
                break;
            case 1:
                vnt->actorSel = 0;
                break;
            case 2:
                vnt->actorSel = 1;
                break;
            }
            break;
        case 4:
            switch ( vnt->actorSel ) {
            case 0:
                vnt->actorSel = 3;
                break;
            case 1:
                vnt->actorSel = 0;
                break;
            case 2:
                vnt->actorSel = 1;
                break;
            case 3:
                vnt->actorSel = 2;
                break;
            }
            break;
        }
        AC_DrawActSelectOnScreen( vnt );
    }
    return 0;
}

int AC_OnKeyDownPrompt( T_VntPlay *vnt )
{
    if ( !vnt )
        return VP_FAIL;
    if ( vnt->state == VP_FL_PROMPT ) {
        switch ( vnt->promptSel ) {
        case 0:
            vnt->promptSel = 1;
            break;
        case 1:
            vnt->promptSel = 2;
            break;
        case 2:
            vnt->promptSel = 3;
            break;
        case 3:
            vnt->promptSel = 4;
            break;
        case 4:
            vnt->promptSel = 0;
            break;
        }
        AC_DrawFLPromtOnScreen( vnt );
    } else if ( vnt->state == VP_ACT_PROMPT ) {
        switch ( vnt->promptSel ) {
        case 0:
            vnt->promptSel = 1;
            break;
        case 1:
            vnt->promptSel = 2;
            break;
        case 2:
            vnt->promptSel = 0;
            break;
        }
        AC_DrawACPromtOnScreen( vnt );
    } else if ( vnt->state == VP_ACT_SELECT ) {
        switch ( vnt->roleCount ) {
        case 1:
            vnt->actorSel = 0;
            break;
        case 2:
            switch ( vnt->actorSel ) {
            case 0:
                vnt->actorSel = 1;
                break;
            case 1:
                vnt->actorSel = 0;
                break;
            }
            break;
        case 3:
            switch ( vnt->actorSel ) {
            case 0:
                vnt->actorSel = 1;
                break;
            case 1:
                vnt->actorSel = 2;
                break;
            case 2:
                vnt->actorSel = 0;
                break;
            }
            break;
        case 4:
            switch ( vnt->actorSel ) {
            case 0:
                vnt->actorSel = 1;
                break;
            case 1:
                vnt->actorSel = 2;
                break;
            case 2:
                vnt->actorSel = 3;
                break;
            case 3:
                vnt->actorSel = 0;
                break;
            }
            break;
        }
        AC_DrawActSelectOnScreen( vnt );
    }
    return VP_FAIL;                     /* vendor: always */
}

/* ---- waiting for the end of a sentence; all in the threads ---- */

/* The hint of a pause: also kept in vnt, for the windows */
#define VP_SET_HINT(where) \
    NM_DrawHintStr( where, text ); \
    memset( vnt->hint, 0, sizeof( vnt->hint ) ); \
    strcpy( vnt->hint, text );
#define VP_NO_HINT \
    memset( text, 0, sizeof( text ) ); \
    NM_DrawHintStr( vnt, text ); \
    memset( vnt->hint, 0, sizeof( vnt->hint ) );
/* While the pause lasts; stop: another sentence has been chosen, so stop the sound */
#define VP_WAIT_PAUSE(stop) \
    while ( vnt->state == VP_PAUSED ) { \
        if ( t.elapsed() > 10 ) \
            usleep( 500 ); \
        if ( vnt->state == VP_STOPPED || iCurSelBn == -1 ) \
            return VP_LEAVE; \
        stop \
    }
#define VP_STOP_PAUSED(stop) \
    if ( vnt->stopped == 1 && paused == 1 ) { \
        stop \
        paused = 0; \
    }
#define VP_STOP_MP3 \
    StopMp3(); \
    DestroyMp3();

int playNwsDelay( T_VntPlay *vnt )
{
    QTime t;

    t.start();
    while ( !IsMp3OnIdle() ) {
        if ( iCurSelBn == -1 )
            return VP_LEAVE;
        if ( t.elapsed() > 10 )
            usleep( 1000 );
        if ( ac_scroll )
            return ac_scroll;
        if ( vnt->state == VP_PAUSED ) {
            char text[128];
            memset( text, 0, sizeof( text ) );
            VP_GBK_TEXT( text, "pauseing ..." );
            VP_SET_HINT( vnt )
            NM_PauseSound( vnt );
            VP_WAIT_PAUSE( )
            VP_NO_HINT
            ContinueMp3Play();
        } else if ( vnt->state == VP_STOPPED )
            return VP_LEAVE;
    }
    return ac_scroll;
}

/* Recording for ms */
int recordProcess( T_VntPlay *vnt, NM_DWORD ms )
{
    if ( !vnt )
        return VP_LEAVE;
    QTime t;
    int paused = 0;
    NM_DWORD start = VP_MS;
    t.start();
    while ( VP_MS <= start + ms ) {
        if ( iCurSelBn == -1 )
            return VP_LEAVE;
        if ( t.elapsed() > 10 )
            usleep( 500 );
        if ( vnt->state == VP_PAUSED ) {
            char text[128];
            NM_DWORD tick = VP_MS;
            memset( text, 0, sizeof( text ) );
            VP_GBK_TEXT( text, "pause recording ..." );
            VP_SET_HINT( vnt )
            if ( !vnt->stopped ) {
                NM_PauseRecord( vnt );
                paused = 1;
            } else
                NM_StopRecord( vnt );

            VP_WAIT_PAUSE( VP_STOP_PAUSED( NM_StopRecord( vnt ); printf( "---------test-----------\n" ); ) )
            if ( iCurSelBn == 2 ) {
                VP_GBK_TEXT( text, "Recording ..." );
            } else if ( iCurSelBn == 3 ) {
                VP_GBK_TEXT( text, "ActRecording ..." );
            }
            VP_SET_HINT( vnt )
            if ( vnt->moved ) {
                vnt->moved = 0;
                VP_STOP_MP3
                if ( iCurSelBn == 2 )
                    NM_RecordFLVoice( vnt );
                else if ( iCurSelBn == 3 )
                    NM_RecordVoice( vnt );
                start = VP_MS;
            } else {
                NM_ContinueRecord( vnt );
                start += VP_MS - tick;
            }
        } else if ( vnt->state == VP_STOPPED )
            return VP_LEAVE;
        else if ( vnt->state == 1 ) {
            vnt->state = VP_PLAYING;
            return 6;
        }
    }
    return ac_scroll;
}

/* The recorded voice; ms: as long as the sentence */
int playRecord( T_VntPlay *vnt, NM_DWORD ms )
{
    char text[128];

    if ( !vnt )
        return VP_LEAVE;
    memset( text, 0, sizeof( text ) );
    QTime t;
    int paused = 0;
    NM_DWORD start = VP_MS;
    t.start();
    while ( VP_MS <= start + ms ) {
        if ( t.elapsed() > 10 )
            usleep( 500 );
        if ( vnt->state == VP_PAUSED ) {
            NM_DWORD tick = VP_MS;
            if ( !vnt->stopped ) {
                NM_PausePlayRecord( vnt );
                paused = 1;
            } else
                NM_StopPlayRecord( vnt );

            VP_GBK_TEXT( text, "pause play record" );
            VP_SET_HINT( &m_tVntPlay )
            VP_WAIT_PAUSE( VP_STOP_PAUSED( NM_StopPlayRecord( vnt ); ) )
            memset( text, 0, sizeof( text ) );
            VP_GBK_TEXT( text, "Listening record..." );
            VP_SET_HINT( &m_tVntPlay )
            if ( vnt->moved ) {
                vnt->moved = 0;
                VP_STOP_MP3
                if ( iCurSelBn == 2 )
                    NM_PlayFLRecord( vnt );
                else if ( iCurSelBn == 3 )
                    NM_PlayRecord( vnt );
                start = VP_MS;
            } else {
                NM_ContinuePlayRecord( vnt );
                start += VP_MS - tick;
            }
        } else if ( vnt->state == VP_STOPPED )
            return VP_LEAVE;
    }
    return ac_scroll;
}

int rereadProcess( T_VntPlay *vnt, NM_DWORD ms )
{
    NM_DWORD start = VP_MS;
    QTime t;
    int paused = 0;

    t.start();
    while ( VP_MS <= start + ms ) {
        if ( t.elapsed() > 10 )
            usleep( 500 );
        if ( iCurSelBn == -1 )
            return VP_LEAVE;
        if ( ac_scroll )
            return ac_scroll;
        switch ( vnt->state ) {
        case VP_PAUSED: {
            char text[128];
            NM_DWORD tick = VP_MS;
            memset( text, 0, sizeof( text ) );
            if ( !vnt->stopped ) {
                NM_PauseSound( vnt );
                paused = 1;
            } else {
                VP_STOP_MP3
            }
            VP_GBK_TEXT( text, "reread pause..." );
            VP_SET_HINT( vnt )
            VP_WAIT_PAUSE( VP_STOP_PAUSED( VP_STOP_MP3 ) )
            VP_NO_HINT
            if ( vnt->moved ) {
                NM_PlayASound( vnt );
                vnt->moved = 0;
                start = VP_MS;
            } else {
                NM_ContinueSound( vnt );
                start += VP_MS - tick;
            }
            break;
        }
        case VP_STOPPED:
            return VP_LEAVE;
        }
    }
    return 1;
}

int RreadplayProcess( T_VntPlay *vnt, NM_DWORD ms )
{
    NM_DWORD start = VP_MS;
    QTime t;
    int paused = 0;

    t.start();
    while ( VP_MS <= start + ms ) {
        if ( t.elapsed() > 10 )
            usleep( 500 );
        if ( iCurSelBn == -1 )
            return VP_LEAVE;
        if ( ac_scroll )
            return ac_scroll;
        if ( vnt->state == VP_PAUSED ) {
            char text[128];
            NM_DWORD tick = VP_MS;
            memset( text, 0, sizeof( text ) );
            if ( !vnt->stopped ) {
                NM_PauseSound( vnt );
                paused = 1;
            } else {
                VP_STOP_MP3
            }
            VP_GBK_TEXT( text, "pauseing ..." );
            VP_SET_HINT( vnt )
            VP_WAIT_PAUSE( VP_STOP_PAUSED( VP_STOP_MP3 ) )
            memset( text, 0, sizeof( text ) );
            if ( iCurSelBn == 3 ) {
                VP_GBK_TEXT( text, "mread..." );
            } else if ( iCurSelBn == 4 ) {
                VP_GBK_TEXT( text, "a-b reread..." );
            }
            VP_SET_HINT( vnt )
            if ( vnt->moved ) {
                NM_PlayASound( vnt );
                vnt->moved = 0;
                start = VP_MS;
            } else {
                NM_ContinueSound( vnt );
                start += VP_MS - tick;
            }
        } else if ( vnt->state == VP_STOPPED )
            return VP_LEAVE;
    }
    return ac_scroll;
}

/* Until the sound is ms behind the start of the sentence */
int playProcess( T_VntPlay *vnt, NM_DWORD ms )
{
    NM_GetTickCount();
    QTime t;
    int paused = 0;

    t.start();
    while ( ms + vnt->start > (NM_DWORD)( getCurTime() * 100 ) ) {
        if ( !getCurTime() && vnt->isLast == 1 )
            break;
        if ( t.elapsed() > 10 )
            usleep( 500 );
        if ( iCurSelBn == -1 )
            return VP_LEAVE;
        if ( ac_scroll )
            return ac_scroll;
        if ( vnt->state == VP_PAUSED ) {
            char text[128];
            NM_GetTickCount();
            memset( text, 0, sizeof( text ) );
            if ( !vnt->stopped ) {
                NM_PauseSound( vnt );
                paused = 1;
            } else {
                VP_STOP_MP3
            }
            VP_GBK_TEXT( text, "pauseing ..." );
            VP_SET_HINT( vnt )
            VP_WAIT_PAUSE( VP_STOP_PAUSED( VP_STOP_MP3 ) )
            VP_NO_HINT
            if ( iCurSelBn != 0 && iCurSelBn != 5 ) {
                VP_GBK_TEXT( text, "Listening primary voice..." );
                NM_DrawHintStr( vnt, text );
                strcpy( vnt->hint, text );
            }
            if ( vnt->moved ) {
                NM_PlayASound( vnt );
                vnt->moved = 0;
            } else {
                NM_ContinueSound( vnt );
                NM_GetTickCount();
            }
        } else if ( vnt->state == VP_STOPPED )
            return VP_LEAVE;
    }
    return ac_scroll;
}

/* ---- the words of a text; nobody calls these ---- */

/* The name is ours. */
int NM_unicode_conv_to_gbk( const char *in, char *out )
{
    QCString text;
    int len = 0;
    QString s( in );

    text = QTextCodec::codecForName( "gbk" )->fromUnicode( s );
    const char *p = text.data();
    if ( p )
        len = strlen( p );
    if ( out ) {
        memmove( out, p, len );
        out[len] = 0;
    }
    return len;
}

/* The length; out 0: only that */
int NM_utf8_conv_to_gbk( const unsigned char *in, char *out )
{
    QString s;
    int len = 0;

    s = QString::fromUtf8( (const char *)in );
    QCString text;
    text = QTextCodec::codecForName( "gbk" )->fromUnicode( s );
    const char *p = text.data();
    if ( p )
        len = strlen( p );
    if ( out )
        memmove( out, p, len );
    return len;
}

enum { VP_LETTER = 0, VP_CHINESE = 1, VP_DIGIT = 2, VP_SPACE = 3, VP_OTHER = 4 };

/* The first character of a text in UTF-8 */
int NM_GetWordType( const unsigned char *text )
{
    int unit = 0;
    int type = VP_OTHER;

    if ( !*(const char *)text )
        return type;
    NM_GetTextFirstUnitLen( text, 1, &unit );
    if ( unit == 3 ) {
        int len = NM_utf8_conv_to_gbk( text, 0 );
        if ( !len )
            return type;
        char *gbk = (char *)Malloc( len + 1 );
        if ( !gbk )
            return type;
        NM_utf8_conv_to_gbk( text, gbk );
        gbk[len] = 0;
        unsigned char c1 = gbk[0];
        unsigned char c2 = gbk[1];
        if ( VP_IS_CHINESE( c1, c2 ) )
            type = VP_CHINESE;
        free( gbk );
        return type;
    } else if ( unit == 1 ) {
        if ( VP_IS_LETTER( *text ) )
            type = VP_LETTER;
        else if ( *text >= '0' && *text <= '9' )
            type = VP_DIGIT;
        else if ( *text == ' ' )
            type = VP_SPACE;
    }
    return type;
}

/* The name is ours. As wordAt(), but without the custom characters */
const char *NM_GetWordAt( const char *text, QPainter *dc, NM_RECT *r, NM_LONG rowH, NM_LONG *x, NM_LONG *y )
{
    const unsigned char *p = 0;
    NM_LONG px = r->left;
    NM_LONG py = r->top;
    NM_LONG i = 0;
    NM_LONG row = 0;
    NM_LONG w = 0;
    int n = 0;
    NM_LONG cw = 0;

    if ( !text || !dc )
        return 0;
    if ( *x < r->left || *x > r->right || *y < r->top || *y > r->bottom )
        return 0;
    row = ( *y - r->top ) / rowH + 1;
    while ( text[i] && ( py < ( row - 1 ) * rowH + r->top || ( py >= ( row - 1 ) * rowH + r->top && py < row * rowH + r->top && px < *x ) ) ) {
        p = (const unsigned char *)( text + i );
        NM_GetTextFirstUnitLen( p, 1, &n );
        NM_GetWordType( p );
        NM_GetTextWidth( dc, (unsigned char *)p, n, &w );
        if ( n == 1 ) {
            if ( *p == '\r' ) {
                px = 0;
                py += rowH;
            } else if ( VP_IS_LETTER( *p ) ) {
                NM_LONG word = w;
                while ( VP_IS_LETTER( p[n] ) ) {
                    NM_GetTextWidth( dc, (unsigned char *)p + n, 1, &cw );
                    word += cw;
                    n++;
                }
                w = word;
            }
        }
        px += w;
        i += n;
        if ( px > r->right ) {
            px = w;
            py += rowH;
        }
    }
    if ( py >= row * rowH + r->top )
        return 0;
    if ( i > 0 && text[i] ) {
        i -= n;
        *x = px - w;
        *y = py;
    }
    return text + i;
}

#ifdef NOAH_HOST_PORT
/* ---- the threads, see acwidget.h ---- */

static CSysThread *acThread;
static bool acRunning;
static bool acAgain;

static void *acRun( void * )
{
    noahGuiLock();
    do {
        acAgain = false;
        acThread->run();
    } while ( acAgain );
    acRunning = false;
    noahGuiUnlock();
    return 0;
}

void acInit()
{
    noahGuiInit();
    NM_AL_Adapter_Init();
}

bool acStopped()
{
    return iCurSelBn == -1 || m_tVntPlay.state == VP_STOPPED;
}

void acSleep( unsigned long us )
{
    if ( noahGuiIsMain() && m_tVntPlay.state == VP_STOPPED ) {
        while ( acRunning )
            noahGuiSleep( 2000 );
    } else
        noahGuiSleep( QMAX( us, 5000 ) );
}

void acStart( CSysThread *thread )
{
    if ( !noahGuiIsMain() ) {
        acAgain = true;
        return;
    }
    while ( acRunning )
        noahGuiSleep( 2000 );
    acThread = thread;
    acRunning = true;
    pthread_t id;
    if ( pthread_create( &id, 0, acRun, 0 ) == 0 )
        pthread_detach( id );
    else
        acRunning = false;
}
#endif

#ifdef NOAH_HOST_RESIZE
int acTextWidth()
{
    return m_tVntPlay.dc ? QMAX( ( (QWidget *)m_tVntPlay.dc->device() )->width() - 26, 294 ) : 294;
}

int acTextHeight()
{
    return m_tVntPlay.dc ? QMAX( ( (QWidget *)m_tVntPlay.dc->device() )->height() - 30, 184 ) : 184;
}

void acResize()
{
    if ( !m_tVntPlay.memDC )
        return;
    QFont font = NM_GetCurFont( m_tVntPlay.memDC );
    NM_DeleteMemDC( m_tVntPlay.memDC );
    m_tVntPlay.memDC = NM_CreateCompatibleDCEx( m_tVntPlay.dc, AC_W, AC_H );
    NM_SelectFont( m_tVntPlay.memDC, &font );
}
#endif
