/* nk2mp3.cpp — NK2Mp3 (the vendor's MP3 player object) — round 8eZ (§38ej,
 * 2026-12-17). See nk2mp3.h for the class map, the QValueList<QString>
 * decode, the delay-slot/stub-trampoline argument mechanism, and the play()
 * blueprint. THE §9c MECHANISM USED HERE: the import slots hold STUB
 * addresses (the §9c stub preserves a0-a3), so the vendor's JALR-delay-slot
 * argument setups (C1's operator=(m_str, "") + InitMp3(&m_str); PlayFile's
 * playmp3(file); stop()'s operator=) are valid — the callee sees the
 * delay-slot-adjusted registers. */

#include "nk2mp3.h"
#include <qevent.h>        /* QTimerEvent */
#include <qapplication.h>  /* qApp->processEvents (PlayFile's tail) */
#include <unistd.h>        /* usleep (stop's wait loop) */
#include <stdio.h>         /* printf (PlayFile's error path) */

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
    /* The members construct first (declaration order): m_list (the vendor
     * @0x4bcd10-0x4bcd94: sh = new QValueListPrivate — count = 1, sentinel
     * self-linked, nodes = 0; the vendor's libqt ALSO inits sentinel.data =
     * shared_null data (ref++) — our tree leaves it uninitialized — the
     * documented vendor-QT patch difference), m_str (the vendor @0x4bcd98-
     * 0x4bcda8: d = shared_null ?: makeSharedNull, ref++ — our QString()
     * default ctor @qstring.h:644 EXACT). m_state/m_timerId:
     * uninitialized (matches the vendor — and NOTE: the 8fB §38el fix —
     * the members sit at +36/+40/+44/+48 EXACT (the first members after
     * the 36-B QObject; 8eZ's m_reserved[28] fabrication removed). */
    m_timerId = 0;      /* @0x4bcdb0 — sw zero,48(s2) */
    m_str = "";         /* @0x4bcdc0 — operator=(m_str, "") — a no-op (d ==
                           shared_null) — literal; the a0 = m_str rides the
                           JALR delay slot (@0x4bcdc4 move a0,s0 — valid via
                           the stub trampoline) */
    int r = InitMp3();  /* @0x4bcdd8 — the vendor passes a0 = &m_str (the
                           delay-slot move @0x4bcdc4 persists) — InitMp3(void)
                           ignores it */
    if (r != 1)
        m_state = 2;    /* @0x4bcdec-f4 — the machine stores r (@0x4bcdec)
                           then 2 (@0x4bcdf4) — the first store is dead
                           (overwritten) — literal: only the =2 survives */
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
    /* @0x4be644 (5464 B) — the ENTRY GATE decoded EXACTLY; the BODY
     * stubbed (round 8fA §38ek).
     *
     * THE GATE: s0 = m_state ([this+36] @0x4be680); if (m_state == 1) →
     * the body @0x4be6c8; else return m_state (@0x4be694). The body is
     * mode-dispatched on a2 (= mode — play is a MEMBER: a0 = this, a1 =
     * file, a2 = mode): case 1 → 0x4becb4; case <2 (0) → 0x4bed68; case 2
     * → 0x4be9d4; case 3 → 0x4bef10; default → the codec path:
     * QTextCodec::codecForName("GBK" @0x5CCDF0 — the anchor 0x5D0000 -
     * 12816) + toUnicode (the GBK char*→QString conversion — the 5
     * conversion sites) + the list COW rebuild (4be71c-...) + ...
     *
     * THE UNREACHABILITY PROOF (the §38ek finding): m_state == 1 is never
     * legitimately set — C1 leaves it UNINITIALIZED when InitMp3() == 1
     * (the success path stores NOTHING — the beq @0x4bcde8 skips both
     * stores; the failure path stores 2) and C1 stores 2 otherwise;
     * stop()'s wait loop stores the usleep result (0 on success) but only
     * RUNS when m_state == 1 (circular); no other method writes +36; no
     * setter exists (m_state is private). The body (5300+ B) therefore
     * requires heap coincidence at construction — the gate's early return
     * is the ONLY observable behavior. (NK2Mp3 is in fact never even
     * constructed in the vendor binary.)
     *
     * THE BODY BLUEPRINT (the call-graph scan — 8eZ §38ej): 5×
     * codecForName + 5× toUnicode; QValueList<QString>::append (the 944-B
     * symbol — the list build), detach ×5 (0x4bfc50 — the 472-B symbol —
     * COW copies), operator[] (the 600-B symbol — reads); stop ×2
     * (@0x4bc980); QObject::startTimer ×1 (the id → m_timerId);
     * PauseMp3Play ×1; IsMp3OnIdle ×1; new(12)×27/delete×29 (the inlined
     * node ops); QString copy-ctor ×14; deleteSelf ×9; makeSharedNull ×7;
     * the anchor "" ×5. → The three QValueList<QString> template symbols
     * are BODY-ONLY — they stay vendor-only (3 of the 825; the body decode
     * deferred as unreachable dead code). */
    (void)file;
    (void)mode;
    if (m_state == 1) {
        /* The body @0x4be6c8 — the mode switch + the playback logic —
         * stubbed (unreachable — the proof above). */
    }
    return m_state;   /* @0x4be694 — the early return (the only reachable
                         path; the body's return value is undecoded — the
         skeleton returns m_state on both paths — documented) */
}

int NK2Mp3::stop()
{
    /* @0x4bc980 (664 B — DECODED COMPLETE). m_list.sh is a PRIVATE member
     * of QValueList → the offset cast (the established pattern). */
    QValueListPrivate<QString>** psh =
        (QValueListPrivate<QString>**)(void*)&m_list;
    QValueListPrivate<QString>* sh = *psh;

    if (sh->count == 1) {              /* @0x4bc9b0-9b8 — the sole-owner case */
        sh->clear();                   /* @0x4bca60-4bcaf4 — the vendor INLINED
                                          QValueListPrivate::clear() (qvaluelist.h):
                                          nodes = 0; walk node->next deleting each
                                          node (the ~QString(data) gives EXACTLY
                                          the vendor's ref--/shared_null-zero/
                                          deleteSelf per node); sentinel
                                          self-relink — byte-for-byte the same */
        if (m_state != 1)              /* @0x4bcaf8-4bcb00 */
            return m_state;            /*   → the epilogue (@0x4bca40: v0 = m_state) */
    } else {
        /* @0x4bc9c0-4bca3c — the rebuild (count > 1 — a shared list — COW):
         * the old count-- (raw), a FRESH EMPTY private installed (NOT a copy
         * — unlike timerEvent's rebuild; the vendor's sentinel.data =
         * shared_null init — our documented diff), the old sh left for its
         * other owners. */
        sh->count--;                   /* @0x4bc9c4-9d0 */
        *psh = new QValueListPrivate<QString>;   /* @0x4bca30 — this+40 = new */
    }

    /* @0x4bcb40-4bcb6c — the wait loop: while (!IsMp3OnIdle()) { StopMp3();
     * m_state = usleep(...); } — the vendor's IsMp3OnIdle a0 is stale on
     * every entry (harmless — IsMp3OnIdle(void) reads globals); StopMp3's
     * a0 = &m_str (the delay-slot addiu @0x4bcb58 — StopMp3(void) ignores);
     * the usleep arg = the STALE s0 | 0x86A0 (@0x4bcb24 ori) — the lui
     * s0,0x1 @0x4bcb0c that would make it 0x186A0 = 100000 is DEAD CODE
     * (unreachable — the beqz @0x4bcb54 lands at 0x4bcb10, past it; nothing
     * branches to 0x4bcb0c) — a vendor codegen bug on the dead-class path;
     * the intent = usleep(100000) (100 ms). */
    while (!IsMp3OnIdle()) {
        StopMp3();                     /* @0x4bcb10-18 */
        m_state = usleep(100000);      /* @0x4bcb24-34 — sw v0,36(s3) — the usleep result */
    }

    m_str = "";                        /* @0x4bcb5c-6c — operator=(m_str, "") —
                                          the a1 = "" rides the JALR delay slot
                                          (@0x4bcb6c addiu a1,a1,-3200): the
                                          anchor slot gp-32736 = 0x644700 (a
                                          .got DATA slot — the first 88 .got
                                          entries are non-imports) holds
                                          0x5D0000 (the "de" string — the
                                          embedded-data anchor); the target =
                                          0x5D0000 - 3200 = 0x5CF380 = "" —
                                          valid via the stub trampoline */
    return m_state;                    /* @0x4bcb70 — v0 = [s3+36] */
}

void NK2Mp3::PlayFile(const char* file)
{
    /* @0x4bcc18 (176 B — DECODED COMPLETE): { if (!IsMp3OnIdle()) stop();
     * r = playmp3(file); if (r) printf("ERROR: PlayMp3File result is %d\n",
     * r); qApp->processEvents() (the tail jr @0x4bccac) }. The playmp3(file)
     * a0 = file rides the JALR delay slot (@0x4bcc68 move a0,s1 — s1 = file
     * saved @0x4bcc44) — valid via the stub trampoline. The fmt @0x5CF360 =
     * "ERROR: PlayMp3File result is %d\n" — the same anchor slot (gp-32736 =
     * 0x644700 = 0x5D0000); the addiu -3232 @0x4bcc80 recovers 0x5CF360 —
     * it is the BEQZ @0x4bcc7c's delay slot (executes on both paths — before
     * printf's jalr @0x4bcc84 — valid). */
    if (!IsMp3OnIdle())
        stop();                        /* @0x4bcc54/b4 — stop(this) */
    int r = playmp3(file);             /* @0x4bcc5c-68 */
    if (r)
        printf("ERROR: PlayMp3File result is %d\n", r);   /* @0x4bcc70-88 */
    qApp->processEvents();             /* @0x4bcc94-ac — the qApp slot (gp-28624
                                          = 0x0 — the loader-filled zero slot —
                                          the a0 = [slot] double-deref — the
                                          established qApp pattern); the tail jr */
}

int NK2Mp3::playMp3(const char* file)
{
    /* @0x4bfb9c (180 B — DECODED COMPLETE) — STATIC (see the header note:
     * the only caller VLEDraw::Draw_baoxiansi @0x584390 sets a0 = the file
     * and nothing else; the mangling is static/non-static-identical). The
     * vendor's codegen: C1(&temp) via the delay slot (@0x4bfbcc move a0,s1 —
     * a DIRECT local call — the delay slot executes before the target ✓);
     * play(&temp, file, 0) — a0 = &temp @0x4bfbd4, a1 = s0 = file (the
     * saved a0), a2 = 0 via the delay slot (@0x4bfbe8); D1(&temp) @0x4bfbfc;
     * return the play result (@0x4bfc04 move v0,s0) + the _Unwind_Resume
     * cleanup @0x4bfc24. */
    NK2Mp3 temp;
    return temp.play(file, 0);
}

void NK2Mp3::timerEvent(QTimerEvent* e)
{
    /* @0x4bdfa4 (1696 B — the reachable half DECODED; the dead thicket
     * blueprinted — see the header note). */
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
        m_str = "";                    /* @0x4be080-4be094 — operator=(m_str, "")
                                          — the a1 = "" via the delay slot
                                          (@0x4be094) — the stub trampoline */
        m_timerId = 0;                 /* @0x4be0a0 — the JALR delay-slot store
                                          (sw zero,48(s6)) of the b @0x4be09c */
    } else {
        if (!IsMp3OnIdle())            /* @0x4be0a4-4be0b8 */
            return;
        /* @0x4be0c0-4be0d4 + 4be1c8: the vendor checks sh->count < 2 → skip
         * the rebuild, else the COW rebuild (the inlined QValueListPrivate
         * copy-ctor — WITH the a0 = 12 codegen bug @4be190 — dead-path
         * proof) — then m_str = first->data (operator=(m_str, &sh->node->
         * next->data) @4be1cc-4be1e8). first() = detach + read — detach
         * checks count > 1 — EQUIVALENT. */
        m_str = m_list.first();
        /* THE DEAD THICKET (omitted — needs play() to have run): two more
         * COW cycles (4be208/4be310) + QTextCodec::codecForName/fromUnicode
         * + QGArray + qWarning (4be480-4be534) + the makeSharedNull paths
         * (4be548/4be564/4be580) — blueprint §38ej. */
    }
}

/* round 8eZ — the .moc include (MOCGROUPS): Q_OBJECT, no signals/slots →
 * className @0x5bf890 (24 B), staticMetaObject @0x5bf934 (176 B),
 * initMetaObject @0x5bfa9c (176 B), metaObject @0x5bfb50 (28 B),
 * metaObjE @0x765620 (4 B) + _ZTV @0x642c90 (68 B — the QObject slot set
 * with timerEvent replaced; NO new slots — play/stop/PlayFile/playMp3 are
 * non-virtual) — the identical surface. */
#include "nk2mp3.moc"
