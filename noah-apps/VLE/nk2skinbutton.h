#ifndef NK2SKINBUTTON_H
#define NK2SKINBUTTON_H

/* NK2SkinButton — the NK2 framework's skinned titlebar button (three
 * state pixmaps + text label; the WindowDecorationInterface button images
 * come from its pixmap(E_STATE)).
 *
 * PARTIAL DECLARATION (round 3a, 2026-12-16): only the surface NK2Dialog
 * uses. The vendor's full class lives statically in bin/VLE — ~4 KB:
 *   ctor(QWidget*,QPixmap,QPixmap,QPixmap,QString const&,bool,char const*)
 *       @0x43d534 (580 B), drawButton(QPainter*) @0x43dc1c (1564 B),
 *       setIconSet @0x43c5a0, pixmap() @0x43c720, pixmap(E_STATE) @0x43cad0,
 *       text() @0x43c3c0, setText @0x43c404, click(QPoint) @0x43c7c4,
 *       setCaptionButton(bool) @0x43c0e8, setMargin @0x43c0c0,
 *       slotPressed/slotReleased, show/hide, enabledChange, initVar,
 *       signal repaintTitleBar() (32 B emitter @0x5af0e4),
 *       Q_OBJECT metaobject @0x5af040-0x5af390.
 * Base class: the vendor's real base is not yet decoded (Thn36 dtor thunks
 * put it in the QWidget family; drawButton suggests a custom button base).
 * QWidget here is a DOCUMENTED APPROXIMATION. Bodies = stubs (dead behind
 * the integrity gate); full reconstruction = a later round. */

#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qpoint.h>

class NK2SkinButton : public QWidget
{
    /* round 8dY — **Q_OBJECT ADDED** (the same finding as MyToolBar:
     * the vendor's NK2SkinButton has the meta machinery (metaObject/
     * className/initMetaObject/staticMetaObject T symbols) — the
     * skeleton's header lacked the macro (the Q_OBJECT grep hit was a
     * COMMENT) — VTABLE-SAFE (qobjectdefs.h:79-92 — no virtuals).
     * The remaining 13 vendor-only symbols (drawButton/
     * drawButtonLabel/setIconSet/slotPressed/slotReleased/enabled
     * Change/repaintTitleBar/hide/show/initVar/setText/setMargin/
     * pixmap — the stage-2 reconstruction) = FUTURE rounds. */
    Q_OBJECT
public:
    /* Vendor ctor @mangled _ZN13NK2SkinButtonC1EP7QWidgetRK7QPixmapS4_S4_
     * RK7QStringbPKc = (QWidget* parent, QPixmap const&, QPixmap const&,
     * QPixmap const&, QString const& caption, bool, char const* name).
     * ODR MISMATCH (round 6b): the VLFileBrowser::initTitleWidgets call
     * site (@0x4d9e68) writes FOUR stack words {gry-pixmap, caption, 0, 0}
     * and never sets a4-a6 — the call site was compiled against a wider
     * declaration than the definition's; same class as NK2MessageBox's
     * information/warning quirk. The reconstruction calls the documented
     * 7-param form with the intended values. Body PENDING [skeleton]. */
    NK2SkinButton(QWidget* parent, const QPixmap& pm0, const QPixmap& pm1,
                  const QPixmap& pm2, const QString& caption,
                  bool b = false, const char* name = 0);
    /* Values observed at NK2Dialog call sites: pixmap(2) = disabled-state
     * image, pixmap(0)/pixmap(1) = normal/alternate. Semantic names
     * unconfirmed (vendor's three-pixmap ctor order suggests
     * normal/disabled/pressed-ish). */
    enum E_STATE { ES_State0 = 0, ES_State1 = 1, ES_State2 = 2, ES_State3 = 3 };

    void     setCaptionButton(bool);
    QPixmap  pixmap(E_STATE) const;
    QString  text() const;
    void     click(QPoint p);
};

#endif /* NK2SKINBUTTON_H */