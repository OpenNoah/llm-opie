#ifndef VLCTOOLBOX_H
#define VLCTOOLBOX_H

/* VLCToolBox: the floating 器件箱 strip on the canvas (244 B), a 29x163 widget. Its title strip
 * drags it, button 0 hides it, buttons 1..6 open the menus. Picking an item emits
 * setKey(OBJECT_KEY[menu][item], OBJECT_MODE[menu][item]), which goes to VLCCanvasView::setKey. */

#include "vlcdefs.h"
#include "vlcpub.h"
#include <qwidget.h>
#include <qpixmap.h>

class QPopupMenu;

class VLCToolBox : public QWidget
{
    Q_OBJECT
public:
    VLCToolBox(QWidget* parent = 0, const char* name = 0);
    ~VLCToolBox();

    static const int OBJECT_KEY[6][18];
    static const int OBJECT_MODE[6][18];
    static const int SUB_MENU_ITEM_NUM[6][11];
    /* the item texts, each row ended by "" */
    static const char* POP_MENU_TEXTS[6][11];

signals:
    void showOrHide();
    void setKey(E_CREATE_KEY, OBJECT_MODEL_NO);

protected:
    void hideEvent(QHideEvent*);
    void showEvent(QShowEvent*);
    void paintEvent(QPaintEvent*);
    void mouseMoveEvent(QMouseEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mousePressEvent(QMouseEvent*);

private:
    void setValue(E_CREATE_KEY, OBJECT_MODEL_NO);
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

#endif /* VLCTOOLBOX_H */
