/* nk2mp3.cpp: a play queue over libmadplayer. */
#include <qmetaobject.h>
#include "nk2mp3.h"
#include <qevent.h>        /* QTimerEvent */
#include <qapplication.h>  /* qApp->processEvents (PlayFile's tail) */
#include <qtextcodec.h>   /* the "GBK" file-name conversions */
#include <unistd.h>        /* usleep (stop's wait loop) */
#include <stdio.h>         /* printf (PlayFile's error path) */
#include <qpe/noahrootfs.h>

/* The libmadplayer API — the vendor imports these as unmangled C symbols
 * (dynsym: InitMp3/DestroyMp3/StopMp3/PauseMp3Play/IsMp3OnIdle/playmp3);
 * our reconstruction (noah-libs/libmadplayer/mp3wrap.c) defines them and
 * the rootfs libmadplayer.so exports all six (-lmadplayer is in LIBS).
 * All take void (the vendor's a0/a1 at the call sites are junk — the
 * libAbstractLayer copies confirmed: they read globals, ignoring the args). */
extern "C" {
    int InitMp3(void);
    int DestroyMp3(void);
    int StopMp3(void);
    int PauseMp3Play(void);
    int IsMp3OnIdle(void);
    int playmp3(char const* path);
}

NK2Mp3::NK2Mp3()
{
    m_timerId = 0;      /* @0x4bcdb0 — sw zero,48(s2) */
    m_str = "";
    m_state = InitMp3();
    if (m_state != 1)
        m_state = 2;
}

NK2Mp3::~NK2Mp3()
{
    stop();          /* @0x4bd488 — the vptr re-store before it (4bd474-4bd48c)
                        is compiler-automatic */
    DestroyMp3();    /* @0x4bd4a0 — the vendor passes a0 = this — DestroyMp3(void) */
    /* The members then destroy in reverse declaration order — matching the
     * vendor: m_str (the QString dtor @4bd4a8-4bd4e8: ref-- → 0 → {if
     * d == shared_null → shared_null = 0; deleteSelf} — qstring.h:651 EXACT),
     * m_list (~QValueList → derefAndDelete @4bd4f0-4bd620 — the walk+delete
     * nodes + delete sentinel + delete sh), then ~QObject (the tail call
     * @4bd62c). D0 (@0x4bdba8 1020 B = D1 + the delete) is automatic. */
}

int NK2Mp3::play(const char* file, int mode)
{
    if (m_state != 1)
        return m_state;
    switch (mode) {
    case 0:
        m_list.append(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    case 1:
        m_list.prepend(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    case 2:
        if (!IsMp3OnIdle()) {
            PauseMp3Play();
            QString cur = m_str;
            QValueList<QString> saved = m_list;
            stop();
            m_list = saved;
            m_list.prepend(cur);
        }
        m_list.prepend(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    case 3:
        stop();
        m_list.append(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    default:
        m_list.append(QTextCodec::codecForName("GBK")->toUnicode(file));
        break;
    }
    if (m_timerId == 0)
        m_timerId = startTimer(100);
    return m_state;
}


int NK2Mp3::stop()
{
    m_list.clear();
    if (m_state != 1)
        return m_state;
    while (!IsMp3OnIdle()) {
        m_state = StopMp3();
        usleep(100000);
    }
    m_str = "";
    return m_state;
}

void NK2Mp3::PlayFile(const char* file)
{
    if (!IsMp3OnIdle())
        stop();                        /* @0x4bcc54/b4 — stop(this) */
    int r = playmp3(NOAH_PATH_C( file ));  /* @0x4bcc5c-68 */
    if (r)
        printf("ERROR: PlayMp3File result is %d\n", r);   /* @0x4bcc70-88 */
    qApp->processEvents();             /* @0x4bcc94-ac — the qApp slot (gp-28624
                                          = 0x0 — the loader-filled zero slot —
                                          the a0 = [slot] double-deref — the
                                          established qApp pattern); the tail jr */
}

int NK2Mp3::playMp3(const char* file)
{
    NK2Mp3 temp;
    return temp.play(file, 0);
}

void NK2Mp3::timerEvent(QTimerEvent* e)
{
    /* @0x4bdfa4 (1696 B — identical, 2026-12-18). */
    if (e->timerId() != m_timerId) {   /* @0x4bdfe0-4bdfec — [e+12] vs [this+48] */
        QObject::timerEvent(e);        /* @0x4bdfc-4e008 — dynsym[874] =
                                          QObject::timerEvent (the qualified
                                          base call — the zero GOT slot
                                          gp-28904, loader-filled) */
        return;
    }
    if (m_list.isEmpty()) {            /* @0x4be038-4be048 — sh->nodes == 0 */
        if (!IsMp3OnIdle())            /* @0x4be050-4be064 */
            return;
        killTimer(m_timerId);          /* @0x4be06c-4be078 */
        m_str = "";
        m_timerId = 0;
    } else {
        if (!IsMp3OnIdle())            /* @0x4be0a4-4be0b8 */
            return;
        /* @0x4be0c0..4be1e8: first() = the inline detach (COW copy when
         * shared) + operator=(m_str, &sh->node->next->data). */
        m_str = m_list.first();
        /* The rest (Ghidra + objdump, 2026-12-18; the old "dead thicket /
         * codegen bug a0 = 12" reading was operator new(12) for the copied
         * nodes). The qWarning @0x4be4a0 is Qt's Q_ASSERT in
         * QValueListPrivate::remove. */
        m_list.remove(m_list.begin());
        PlayFile(QTextCodec::codecForName("GBK")->fromUnicode(m_str));
    }
}

