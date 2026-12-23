#ifndef NK2TABITEM_H
#define NK2TABITEM_H

/* A header of its own: the vendor has a separate moc unit for NK2TabItem. */

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>

/* ---- NK2TabItem ---- */

struct NK2TabItemPriv
{
    /* the vendor new(48) @0x45e2fc, stored at NK2TabItem+156
     * (0x45e37c). The vendor's QPixmap stride is 16 (the second
     * default-ctor at +16, 0x45e334); ours conforms. */
    QPixmap   pxClicked;  /* +0  — setPixmap: nk2LoadPixmap(clickedName)
                           *       ('nk2tabitem_clk'); setPixmapData's
                           *       FIRST pixmap arg goes to +16, the
                           *       second to +0 (0x45e014-0x45e040) */
    QPixmap   pxNormal;   /* +16 — setPixmap: nk2LoadPixmap(base)
                           *       ('nk2tabitem') */
    QWidget*  parent;     /* +32 — the init_param parent arg (0x45e374) */
    bool      active;     /* +36 — setActive (0x45dff0) */
    bool      pressed;    /* +37 — mousePress = 1 (0x45dfd0),
                           *       mouseRelease clears (0x45df8c) */
    QString   text;       /* +40 — the init_param text (the shared_null
                           *       init 0x45e350-0x45e380 then the
                           *       operator= 0x45e390) */
    int       id;         /* +44 — the init_param id (0x45e3a0) — the
                           *       ONLY consumer = the clicked(int)
                           *       emit (0x45df78) */
};

class NK2TabItem : public QWidget
{
    Q_OBJECT
public:
    NK2TabItem(const QString& text, int id, const QString& base,
               const QString& clickedName, QWidget* parent = 0,
               const char* name = 0, unsigned flags = 0);
        /* vendor @0x45e64c (296 B) — round 8aj: QWidget(parent, name,
         * flags); init_param(text, id, parent); setPixmap(base,
         * clickedName); setFixedWidth(63) @0x45e6f8; setFixedHeight(25)
         * @0x45e710. The vendor also stores a SECOND vtable pointer at
         * +36 = _ZTV10NK2TabItem+416 (0x45e6b0-0x45e6bc) — the MI-style
         * secondary-vtable quirk (the NK2MessageBox family); not
         * reproduced — conforming single inheritance. */
    ~NK2TabItem();
        /* vendor @0x45e8e4 (376 B) — PENDING [skeleton stub] */

    void setActive(bool);
        /* vendor @0x45dfd4 (32 B): priv->active = b; tail
         * QWidget::update() */
    void setPixmapData(const QPixmap& p1, const QPixmap& p2);
        /* vendor @0x45dff4 (112 B): pxClicked = p2; pxNormal = p1;
         * update() */
    void setPixmap(const QString& base, const QString& clickedName);
        /* vendor @0x45e100 (460 B): pxNormal = nk2LoadPixmap(base);
         * pxClicked = nk2LoadPixmap(clickedName); update() */

    void init_param(const QString& text, int id, QWidget* parent);
        /* vendor @0x45e2cc (400 B) — GLOBAL in the vendor symtab */

    /* uncalled in VLO; names ours */
    NK2TabItem(const QString& text, int id, const QPixmap& p1,
               const QPixmap& p2, QWidget* parent, const char* name,
               unsigned flags);
    void setNormalPixmap(const QPixmap&);
    void setClickedPixmap(const QPixmap&);
    void loadNormalPixmap(const QString&);
    void loadClickedPixmap(const QString&);
    QString text() const;

signals:
    void clicked(int);
        /* vendor @0x5b2ea4 (36 B): QObject::activate_signal(this,
         * "clicked(int)" @0x5d35c0, id) — the moc-generated signal.
         * mouseReleaseEvent emits it with priv->id (0x45df78). */

protected:
    void paintEvent(QPaintEvent*);
        /* vendor @0x45ea5c (708 B) — round 8eR (§38eb) IMPLEMENTED:
         * QPainter p; p.begin((QPaintDevice*)(this+36)) (the implicit
         * conversion ✓) → drawPixmap(0, 0, m_priv->active ? pxClicked
         * : pxNormal) — the guard = lbu[priv+36] = **active** (NOT
         * pressed — pressed is @+37!) — the `li v0,-1` @0x45eac4 rides
         * the beqz's DELAY SLOT → BOTH paths get the full-size args
         * (0,0,-1,-1 = the drawPixmap defaults ✓); then QFont("noah",
         * 12, 50, italic=FALSE via the [sp+16] stack arg) + setFont →
         * drawText(0, 0, crect w, h, 36 = AlignCenter, text@priv+40,
         * -1, 0, 0) → end(). (The inlined QString dtor's shared-null
         * check reads the loader-filled QString::shared_null import.)
         * The vtable 452 B = the
         * vendor's (already — the slot existed with the base impl). */
    void mousePressEvent(QMouseEvent*);
        /* vendor @0x45dfb0: priv->pressed = true; tail
         * QWidget::mousePressEvent (probe: [0x647574] = the base) */
    void mouseReleaseEvent(QMouseEvent*);
        /* vendor @0x45df40: if pressed → clicked(priv->id) +
         * pressed = false; then the base tail
         * QWidget::mouseReleaseEvent ([0x64651c]; the old
         * "setFocusProxy artifact" was an off-by-8 slot address) */

private:
    NK2TabItemPriv* m_priv;   /* the vendor +156 */
};

#endif /* NK2TABITEM_H */
