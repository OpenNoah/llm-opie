#ifndef VLMTOOLBOX_H
#define VLMTOOLBOX_H

/* VLMToolBox: the floating 器件箱 strip on the editor canvas (vendor unit
 * 0x5be1f0..0x5bfd18, moc code at 0x631a80). VLE's VLEToolBox (notes 16)
 * with six menus: a 29x163 widget painted with the "toolbox" pixmap. The
 * top-left strip (s_titleRect) drags it. Button 0 hides it, and buttons
 * 1..6 pop up an object menu. Picking item r of menu i emits
 * setKey(OBJECT_CREATE_VALUES[i][r], 0, i == 0 ? r + 1 : -1), which
 * VLMMainWindow connects to VLMCanvasView::setKey. show/hide emit
 * showOrHide() so the 编辑 menu can track the 器件箱 check mark.
 *
 * Object layout (244 B; QWidget ends at +156):
 *   +156 QPixmap m_pix       "toolbox" (normal look and background)
 *   +172 QPixmap m_pixClk    "toolbox_clk" (the pressed look)
 *   +188 QRect   m_rect      the button being drawn pressed
 *   +204 QPoint  m_press     where a title drag started
 *   +212 int     m_state     0 idle, 1 button down, 2 released, 3 dragging
 *   +216 int     m_index     the button pressed (-1 from initUI)
 *   +220 QPopupMenu* m_menu[6]  built on first use
 */

#include <qwidget.h>
#include <qpixmap.h>

class QPopupMenu;

class VLMToolBox : public QWidget
{
    Q_OBJECT
public:
    VLMToolBox(QWidget* parent = 0, const char* name = 0);
    ~VLMToolBox();

    /* rodata 0x6607c4: the object kind each menu item creates, each
     * row ended by -1. */
    static const int OBJECT_CREATE_VALUES[6][8];
    /* .data 0x6da4b0: the item texts, each row ended by "". */
    static const char* POP_MENU_TEXTS[6][8];

signals:
    void showOrHide();
    void setKey(int, int, int);

protected:
    void hideEvent(QHideEvent*);
    void showEvent(QShowEvent*);
    void paintEvent(QPaintEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mousePressEvent(QMouseEvent*);

private:
    void setValue(int, int, int);
    int  procPopButtonClicked(long);
    void procButtonClicked(int);
    void initUI();

    QPixmap     m_pix;       /* +156 */
    QPixmap     m_pixClk;    /* +172 */
    QRect       m_rect;      /* +188 */
    QPoint      m_press;     /* +204 */
    int         m_state;     /* +212 */
    int         m_index;     /* +216 */
    QPopupMenu* m_menu[6];   /* +220 */
};

#endif /* VLMTOOLBOX_H */
