#ifndef VLEDRAW_H
#define VLEDRAW_H

#include <qobject.h>
#include <qpixmap.h>

/* VLEDraw — PLACEHOLDER (round 8fB §38el): the VLECanvasView member @+216
 * (the vendor's VLEDraw::C1 @0x567d9c constructs it there; VLEDraw::D1
 * @0x567ecc (144 B) destructs it).
 * sizeof(VLEDraw) = 304 LOCKED by the VLECanvasView layout (+216..+519 — the
 * next known member is +520 = m_timer). The vendor's VLEDraw : QObject (its
 * C1 @0x567d9c calls QObject::QObject(QObject*, char const*) and constructs
 * something @+40 — @0x567dd4).
 *
 * FULL RECONSTRUCTION = the VLEDraw round (53 symbols — Draw_baoxiansi and
 * the drawing family; it is also the caller of NK2Mp3::playMp3
 * (Draw_baoxiansi @0x584390 — 8eZ/§38ej)). This placeholder exists so the
 * VLECanvasView member offsets land; its C1/D1 are name-matched stubs until
 * then (VLEDrawC1Ev/VLEDrawD1Ev are vendor-only now — they match here). */
class VLEDraw : public QObject
{
    Q_OBJECT    /* the 8fz addition — the vendor's VLEDraw HAS Q_OBJECT
                   (the doing() signal — initUI's connect(&m_draw,
                   '2doing()', this, '1doing()') @0x559474; the vendor's
                   VLEDraw::doing @0x5C3C88, 32 B — the moc emitter
                   trampoline). Qt2's Q_OBJECT adds NO instance data (the
                   meta object is static) — the 304-B lock holds. */
public:
    VLEDraw();      /* @0x567d9c — STUB (the round will fill: QObject base +
                       the +40 construction + the rest) */
    ~VLEDraw();     /* @0x567ecc (144 B) — STUB */

    void redraw(QPixmap&); /* @0x588FE8 (688 B) — STUB (8fl — the name-matched
                              stub VLECanvasView::redraw calls; the VLEDraw
                              round will fill it — the 53-symbol drawing
                              family's hub) */
    void redrawFunGraph(QPixmap&); /* @0x56EBC0 (200 B) — STUB (the 8gC:
                              mouseMove's fun_graph-drag target — the
                              VLEDraw round will fill) */

signals:
    void doing();   /* @0x5C3C88 (32 B) — the moc signal emitter (the
                       vendor's trampoline tail-calls the activate with
                       '2doing()'; initUI connects it → VLECanvasView::
                       doing) */

private:
    char m_reserved[268];   /* +36..+303 — the vendor's members (sizeof 304
                               locked: QObject = 36 in this toolchain — 8fB
                               §38el — so 36+268 = 304 → the VLECanvasView
                               m_timer lands @+520 EXACT) */
};

#endif /* VLEDRAW_H */
