/* vlmtablabelitem.cpp: vlmTabLabelItem: one entry of a dialog's left-hand page list, see vlmtablabelitem.h. */

#include "vlmtablabelitem.h"
#include <qfont.h>
#include <qlabel.h>

/* @0x493350 */
void vlmTabLabelItem::mouseReleaseEvent(QMouseEvent* a1)
{
    labelPlace(m_i228);
}

/* @0x4933c4 */
vlmTabLabelItem::~vlmTabLabelItem()
{
}

/* @0x493414 */
vlmTabLabelItem::vlmTabLabelItem(QString text, int w, int h, int place, int size, QWidget* parent, char* name)
    : QLabel(parent, name)
{
    QString s;
    QFont f(font());
    f.setPointSize(size);
    setFont(f);
    setFixedSize(w, h);
    s = " " + text;
    setText(s);
    m_i228 = place;
}
