#ifndef VLPTOOLBOX_H
#define VLPTOOLBOX_H

/* VLPToolBox: the floating 器件箱 strip (vendor TU 0x56E8C0..0x570380,
 * static initialiser 0x56F698, moc code at 0x584F50). VLE's VLEToolBox
 * with four menus: a 29x113 QWidget the pen drags by its title strip;
 * the top button hides it, the other four pop up the utensil menus and
 * emit setKey(type) for the canvas.
 *
 * Object layout (236 B; QWidget ends at +156):
 *   +156 QPixmap m_pix       "toolbox"
 *   +172 QPixmap m_pixClk    "toolbox_clk" (the pressed buttons)
 *   +188 QRect   m_rect      the pressed button
 *   +204 QPoint  m_press     where a drag started
 *   +212 int     m_state     0 idle, 1 button down, 2 button done, 3 drag
 *   +216 int     m_index     the pressed button (0 hide, 1..4 menus)
 *   +220 QPopupMenu* m_menu[4] */

#include <qwidget.h>
#include <qpixmap.h>
#include "vlpdefs.h"
#include "nk2pub.h"

class QPopupMenu;
class QPaintEvent;
class QMouseEvent;
class QShowEvent;
class QHideEvent;

class VLPToolBox : public QWidget
{
    Q_OBJECT
public:
    VLPToolBox(QWidget* parent = 0, const char* name = 0);
    ~VLPToolBox();

    /* .rodata 0x58E244: the type each menu item creates (unused cells 0). */
    static const UTENSIL_TYPE OBJECT_CREATE_VALUES[4][10];
    /* .data 0x5FDE00: the item texts, each row ended by "". */
    static const char* POP_MENU_TEXTS[4][10];
    /* .data 0x5FDEA0: the item icons (pics/.../popup/<n>). */
    static const char* POP_MENU_ICONS[4][10];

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
    QPopupMenu* m_menu[4];   /* +220 */
};

#endif /* VLPTOOLBOX_H */
