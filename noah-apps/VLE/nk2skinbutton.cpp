/* NK2SkinButton — stub bodies (see nk2skinbutton.h). Documented
 * placeholders for the vendor's ~4 KB implementation; dead behind the
 * integrity gate. */

#include "nk2skinbutton.h"

/* Vendor ctor — PENDING [skeleton]: the state-block init (the +0xb0-style
 * member block per the libnm pattern) lands with the NK2SkinButton round.
 * The QWidget base carries parent/name. */
NK2SkinButton::NK2SkinButton(QWidget* parent, const QPixmap&, const QPixmap&,
                             const QPixmap&, const QString&, bool,
                             const char* name)
    : QWidget(parent, name)
{
}

void NK2SkinButton::setCaptionButton(bool)
{
}

QPixmap NK2SkinButton::pixmap(E_STATE) const
{
    return QPixmap();
}

QString NK2SkinButton::text() const
{
    return QString::null;
}

void NK2SkinButton::click(QPoint)
{
}

/* round 8dY — the .moc include (the MOCGROUPS addition — the
 * vendor exports the meta machinery (metaObject/className/
 * initMetaObject/staticMetaObject) for this class — the Q_OBJECT
 * was present but the moc never ran (the class was missing from
 * MOCGROUPS + the include) — the house pattern: the include at
 * the cpp tail (ctextedit.cpp:1029). */
#include "nk2skinbutton.moc"
