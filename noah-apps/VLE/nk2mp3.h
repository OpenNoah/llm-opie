#ifndef NK2MP3_H
#define NK2MP3_H

#include <qobject.h>
#include <qstring.h>
#include <qvaluelist.h>

class QTimerEvent;

/* NK2Mp3 — the vendor's MP3 player object (a PLAIN QObject — not a widget;
 * vtable 68 B @0x642c90+8).
 *
 * ROUND 8eZ (§38ej, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (C1 @0x4bccc8 928 B, D1 @0x4bd448 992 B, D0 @0x4bdba8 1020 B, play
 * @0x4be644 5464 B — STUBBED + blueprinted, timerEvent @0x4bdfa4 1696 B,
 * stop @0x4bc980 664 B, PlayFile @0x4bcc18 176 B, playMp3 @0x4bfb9c
 * 180 B — STATIC, the moc @0x5bf890-0x5bfb78, _ZTV @0x642c90 68 B).
 *
 * THE LAYOUT (the offsets proven by C1/D1/stop/timerEvent/play):
 *   +0..+35  the QObject subobject — QObject : Qt (qobject.h:58) and
 *            sizeof(QObject) = **36** in this toolchain (the Qt base
 *            carries the +8..+35 state — PROVEN empirically in 8fB: the
 *            VLECanvasView C1 member placement (m_timer@548 with the
 *            296-B VLEDraw placeholder ⇒ 216+332) + the QWidget MI
 *            (QPaintDevice@+36 — the secondary vptr). 8eZ's "m_reserved
 *            [28] @+8..+35" was a FABRICATION from the wrong QObject = 8
 *            assumption — REMOVED in 8fB (§38el): the vendor's NK2Mp3
 *            members (+36/+40/+44/+48) are the FIRST members after
 *            QObject — no reserved region. (The vendor's NK2Mp3 is never
 *            constructed at run time — the offset shift was unobservable;
 *            the fix lands the layout EXACT.)
 *   +36  int m_state — C1: if (InitMp3() != 1) m_state = 2 (the machine's
 *            intermediate m_state = r store @0x4bcdec is overwritten by the
 *            = 2 @0x4bcdf4 — dead — literal: only the =2 survives); stop's
 *            wait loop: m_state = StopMp3() (the store @0x4bcb34 is in
 *            usleep's delay slot; corrected 2026-12-18); D1/stop return it.
 *   +40  QValueList<QString> m_list — THE +40 BLOCK DECODED (8eZ): the
 *            12-B "header" = QValueListPrivate<QString> {count@0 (QShared),
 *            node(sentinel)@4, nodes@8} and the 12-B "node" =
 *            QValueListNode<QString> {next@0, prev@4, data@8} (sizeof 12 —
 *            no vtable, Q_TEMPLATEDLL undefined). C1 = the default
 *            QValueList() (sh = new QValueListPrivate — the vendor's libqt
 *            ALSO inits sentinel.data = shared_null data (ref++) — our
 *            tree's QValueListPrivate() leaves it uninitialized — VENDOR-QT
 *            PATCH DIFFERENCE, unobservable: nodes == 0 ⇒ data never read
 *            except first() — which needs a non-empty list — which needs
 *            play() — never run). D1 = the member dtor (~QValueList →
 *            derefAndDelete → the walk+delete node + delete sentinel +
 *            delete sh — matches the vendor 4bd4f0-4bd620). stop()'s
 *            count==1 teardown = QValueListPrivate::clear() INLINED (nodes
 *            = 0; walk node->next deleting each node — the ~QString(data)
 *            gives EXACTLY the vendor's ref--/shared_null-zero/deleteSelf
 *            per node; sentinel self-relink — qvaluelist.h clear()).
 *   +44  QString m_str — C1: default-constructed (d = shared_null ?:
 *            makeSharedNull, ref++ — the vendor's inline pattern) then
 *            m_str = "" (operator=(const char*) @0x4bcdc0 — a no-op, d ==
 *            shared_null); D1: the standard QString dtor (ref-- → 0 →
 *            {if d == shared_null → shared_null = 0; deleteSelf} — the
 *            qstring.h:651 inline EXACT).
 *   +48  int m_timerId — C1: = 0; timerEvent compares it with
 *            e->timerId() ([e+12] in the vendor — our tree's timerId()
 *            offset is self-consistent); killTimer(m_timerId); = 0 via the
 *            delay-slot store @0x4be0a0.
 *
 * playMp3 @0x4bfb9c (180 B) is a STATIC member: the mangling is identical
 * for static/non-static, but the ONLY caller (VLEDraw::Draw_baoxiansi
 * @0x584390 — the VLEDraw round) sets a0 = the file and NOTHING else — the
 * vendor's codegen (s0 = a0; C1(&temp) via the delay slot; play(&temp, s0,
 * 0) via the delay slot; D1(&temp); return) then reads EXACTLY as
 * { NK2Mp3 temp; return temp.play(file, 0); } with a0 = file. (As a
 * non-static member the flow would be nonsensical — play's a1 would be
 * `this`.)
 *
 * PlayFile @0x4bcc18 (176 B) — a member: { if (!IsMp3OnIdle()) stop();
 * r = playmp3(file); if (r) printf("ERROR: PlayMp3File result is %d\n", r)
 * (fmt @0x5CF360); qApp->processEvents() (tail jr) }. The playmp3(file)
 * a0 = file rides the JALR delay slot (@0x4bcc68 move a0,s1) — VALID
 * because the import slot holds the STUB address (the §9c stub
 * {lw t9,[PLTGOT[0]]; move t7,ra; jalr t9; li t8,IDX} preserves a0-a3 —
 * the callee sees the delay-slot-adjusted args). The same trampoline
 * mechanism makes C1's operator=(m_str, "") and stop()'s operator= delay-
 * slot arg setup valid.
 *
 * The libmadplayer API (InitMp3/DestroyMp3/StopMp3/PauseMp3Play/
 * IsMp3OnIdle — all (void)→int; playmp3(const char*)→int) — the vendor
 * imports them as unmangled C symbols (dynsym); the skeleton's own
 * reconstruction opie-vendor/noah-libs/libmadplayer/mp3wrap.c defines
 * them (the rootfs libmadplayer.so exports all six — -lmadplayer is
 * already in LIBS). The vendor's junk a0/a1 at the call sites = the
 * functions take void (libAbstractLayer's IsMp3OnIdle/InitMp3 confirmed:
 * they read globals, ignoring a0/a1).
 *
 * timerEvent @0x4bdfa4 (1696 B): { if (e->timerId() != m_timerId) {
 * QObject::timerEvent(e) (dynsym[874] — the qualified base call); return; }
 * if (m_list.isEmpty()) { if (!IsMp3OnIdle()) return; killTimer(m_timerId);
 * m_str = ""; m_timerId = 0 (the delay-slot store); } else { if
 * (!IsMp3OnIdle()) return; m_str = m_list.first() — the vendor's count<2/
 * rebuild dance == first()'s detach+read; THEN THE DEAD THICKET (needs
 * play() to have run — nodes != 0): two more COW cycles (4be208/4be310 —
 * the inlined QValueListPrivate copy-ctor — WITH a VENDOR CODEGEN BUG: the
 * QString copy-ctor calls take a0 = 12 (stale li a0,12 — would crash) —
 * proof the path never ran) + QTextCodec::codecForName/fromUnicode +
 * QGArray + qWarning (4be480-4be534) — OMITTED (blueprint §38ej). } }.
 *
 * play @0x4be644 (5464 B) — ENTRY GATE EXACT + body STUBBED (round 8fA
 * §38ek): { if (m_state == 1) → the body; else return m_state }. The body
 * is mode-dispatched on a2 (= mode — play is a MEMBER: a0 = this, a1 =
 * file, a2 = mode): case 1 → 0x4becb4; case 0 → 0x4bed68; case 2 →
 * 0x4be9d4; case 3 → 0x4bef10; default → codecForName("GBK" @0x5CCDF0) +
 * toUnicode (the GBK char*→QString sites) + the list COW rebuild + ...
 * THE UNREACHABILITY PROOF: m_state == 1 is never legitimately set — C1
 * leaves it UNINITIALIZED on InitMp3() success (the beq @0x4bcde8 skips
 * both stores) / stores 2 on failure; stop's wait loop (which stores the
 * StopMp3 result) only runs when m_state == 1 (circular); no other writer,
 * no setter. The body (5300+ B) requires heap coincidence — the early
 * return is the ONLY observable behavior. Body blueprint (call-graph
 * scan): 5× codecForName + 5× toUnicode; QValueList<QString>::append (the
 * 944-B symbol — list build), detach ×5 (0x4bfc50 — COW), operator[] (the
 * 600-B symbol — reads); stop ×2; startTimer ×1 (id → m_timerId);
 * PauseMp3Play ×1; IsMp3OnIdle ×1; new(12)×27/delete×29; QString
 * copy-ctor ×14; deleteSelf ×9; makeSharedNull ×7; anchor "" ×5. → The
 * three QValueList<QString> template symbols are BODY-ONLY — they stay
 * vendor-only (the body decode deferred as unreachable dead code).
 */
class NK2Mp3 : public QObject
{
    Q_OBJECT
public:
    NK2Mp3();                          /* C1 @0x4bccc8 (928 B) */
    ~NK2Mp3();                         /* D1 @0x4bd448 (992 B) / D0 1020 B */

    int play(const char* file, int mode);   /* @0x4be644 (5464 B) — STUB */
    int stop();                             /* @0x4bc980 (664 B) — returns m_state */
    void PlayFile(const char* file);        /* @0x4bcc18 (176 B) */
    static int playMp3(const char* file);   /* @0x4bfb9c (180 B) — STATIC (see the header note) */

protected:
    void timerEvent(QTimerEvent*);    /* @0x4bdfa4 (1696 B) */

private:
    int  m_state;               /* +36 (the first member after the 36-B QObject — see the header note) */
    QValueList<QString> m_list; /* +40 */
    QString m_str;              /* +44 */
    int  m_timerId;             /* +48 */
};

#endif /* NK2MP3_H */
