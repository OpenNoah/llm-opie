#ifndef VLOTOOLBOX_H
#define VLOTOOLBOX_H

/* VLOToolBox: the floating 器件箱 strip (vendor TU 0x550630..0x552160,
 * static initialiser 0x55140C, moc code at 0x5627B0). VLE's VLEToolBox
 * with five menus: a 29x137 QWidget the pen drags by its title strip;
 * the top button hides it, the other five pop up the utensil menus and
 * emit setKey(type) for the canvas.
 *
 * Object layout (240 B; QWidget ends at +156):
 *   +156 QPixmap m_pix       "toolbox"
 *   +172 QPixmap m_pixClk    "toolbox_clk" (the pressed buttons)
 *   +188 QRect   m_rect      the pressed button
 *   +204 QPoint  m_press     where a drag started
 *   +212 int     m_state     0 idle, 1 button down, 2 button done, 3 drag
 *   +216 int     m_index     the pressed button (0 hide, 1..5 menus)
 *   +220 QPopupMenu* m_menu[5] */

#include <qwidget.h>
#include <qpixmap.h>
#include "vlodefs.h"
#include "nk2pub.h"

class QPopupMenu;
class QPaintEvent;
class QMouseEvent;
class QShowEvent;
class QHideEvent;

class VLOToolBox : public QWidget
{
    Q_OBJECT
public:
    VLOToolBox(QWidget* parent = 0, const char* name = 0);
    ~VLOToolBox();

    /* .rodata 0x56B2A4: the type each menu item creates (unused cells 0). */
    static const UTENSIL_TYPE OBJECT_CREATE_VALUES[5][6];
    /* .data 0x5D4130: the item texts, each row ended by "". */
    static const char* POP_MENU_TEXTS[5][6];
    /* .data 0x5D41A8: the item icons (pics/.../popup/<n>). */
    static const char* POP_MENU_ICONS[5][6];

signals:
    void showOrHide();
    void setKey(UTENSIL_TYPE);

protected:
    void hideEvent(QHideEvent* e);
    void showEvent(QShowEvent* e);
    void paintEvent(QPaintEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mousePressEvent(QMouseEvent* e);

private:
    void setValue(UTENSIL_TYPE t);
    int  procPopButtonClicked(long i);
    void procButtonClicked(int i);
    void initUI();

    QPixmap     m_pix;       /* +156 */
    QPixmap     m_pixClk;    /* +172 */
    QRect       m_rect;      /* +188 */
    QPoint      m_press;     /* +204 */
    long        m_state;     /* +212 */
    int         m_index;     /* +216 */
    QPopupMenu* m_menu[5];   /* +220 */
};

#endif /* VLOTOOLBOX_H */
