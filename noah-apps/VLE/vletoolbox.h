#ifndef VLETOOLBOX_H
#define VLETOOLBOX_H

/* VLEToolBox: the floating 器件箱 strip on the editor canvas (vendor TU
 * 0x55A880..0x55C3C8, moc code at 0x5C3450). A 29x209 widget painted
 * with the "toolbox" pixmap. The top-left strip (s_titleRect) drags it.
 * Button 0 hides it, and buttons 1..8 pop up a component menu. Picking
 * a menu item emits setKey(OBJECT_CREATE_VALUES[menu][item]), which
 * VLEMainWindow connects to VLECanvasView::setKey. show/hide emit
 * showOrHide() so the 编辑 menu can track the 器件箱 check mark.
 *
 * Object layout (252 B; QWidget ends at +156):
 *   +156 QPixmap m_pix       "toolbox" (normal look and background)
 *   +172 QPixmap m_pixClk    "toolbox_clk" (the pressed look)
 *   +188 QRect   m_rect      the button being drawn pressed
 *   +204 QPoint  m_press     where a title drag started
 *   +212 int     m_state     0 idle, 1 button down, 2 released, 3 dragging
 *   +216 int     m_index     the button pressed (-1 from initUI)
 *   +220 QPopupMenu* m_menu[8]  built on first use
 *
 * Verification: checked against the disassembly only (never run; the
 * integrity gate in main() exits first). */

#include "nk2pub.h"
#include <qwidget.h>
#include <qpixmap.h>
#include "vlecanvasview.h"   /* E_CREATE_KEY */

class QPopupMenu;

class VLEToolBox : public QWidget
{
    Q_OBJECT
public:
    VLEToolBox(QWidget* parent = 0, const char* name = 0);
    ~VLEToolBox();

    /* rodata 0x5D2234: the key each menu item creates. Unused cells are
     * 0; 导线 (menu 7, item 2) is -1, the wire mode of setKey. */
    static const E_CREATE_KEY OBJECT_CREATE_VALUES[8][9];
    /* .data 0x6445C0: the item texts, each row ended by "". */
    static const char* POP_MENU_TEXTS[8][9];

signals:
    void showOrHide();
    void setKey(E_CREATE_KEY);

protected:
    void hideEvent(QHideEvent*);
    void showEvent(QShowEvent*);
    void paintEvent(QPaintEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mousePressEvent(QMouseEvent*);

private:
    void setValue(E_CREATE_KEY);
    int  procPopButtonClicked(long);
    void procButtonClicked(int);
    void initUI();

    QPixmap     m_pix;       /* +156 */
    QPixmap     m_pixClk;    /* +172 */
    QRect       m_rect;      /* +188 */
    QPoint      m_press;     /* +204 */
    int         m_state;     /* +212 */
    int         m_index;     /* +216 */
    QPopupMenu* m_menu[8];   /* +220 */
};

#endif /* VLETOOLBOX_H */
