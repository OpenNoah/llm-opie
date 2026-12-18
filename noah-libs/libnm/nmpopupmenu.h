/*
 * NMPopupMenu -- popup menu of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QPopupMenu (moc: two slots, procAboutToShow and
 * procAboutToHide) with a small state block at +0xf4: the display count (-1 = all, 0..9), an
 * item count, and two flags (the first set from the constructor argument, the second the
 * "number the items" switch). Item numbers 1..9 select items from the keyboard.
 *
 * RE open item: the state-block field meanings and the item-iteration helpers are
 * reconstructed from the field accesses. procPolish and drawContents (the numbering) are
 * instruction-identical to the vendor (2026-12-18); dispHeight, adjustMenuString and the
 * key-selection bodies are still approximate (see nmpopupmenu.cpp).
 */
#ifndef NM_POPUP_MENU_H
#define NM_POPUP_MENU_H

#include <qpopupmenu.h>
#include <qstring.h>

struct NMPopupMenuData;

class NMPopupMenu : public QPopupMenu
{
    Q_OBJECT
public:
    NMPopupMenu( QWidget *parent, const char *name, bool flag );
    ~NMPopupMenu();

    void setBackgroundShape( QColor *, QPixmap * );
    void setDisplayCount( int );
    void setImage( const QString &, const QString & );
    void popup( const QPoint &, int );
    void exec( const QPoint &, int );
    QRect contentsRect() const;
    void clearAllItems();
    // NMPopupMenu-own virtuals (vendor slots 118, 119: keep this order).
    virtual QSize sizeHint();
    virtual void resetStyle();

public slots:   // vendor moc table: these four, in this order, all public
    void procAboutToHide();
    void procAboutToShow();
    void polish();
    void procPolish();

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    void drawFrame( QPainter * );
    void drawContents( QPainter * );

private:
    int dispHeight();
    void adjustMenuString();

    NMPopupMenuData *m_data;    // +0xf4
};

#endif // NM_POPUP_MENU_H
