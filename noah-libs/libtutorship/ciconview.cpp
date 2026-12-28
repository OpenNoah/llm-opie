// CIconView: an icon view that reports the keys for its pictures (libtutorship.so).
#include "ciconview.h"

void CIconView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        emit signal_return();
        return;
    }
    if (e->key() == Key_Enter)
        emit signal_enter(currentItem());
    QIconView::keyPressEvent(e);
}
