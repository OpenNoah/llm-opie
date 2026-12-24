#ifndef SELECTEDRECTANGLETOOL_H
#define SELECTEDRECTANGLETOOL_H

// np1501: selects a rectangle, which can be copied and cut

#include "shapetool.h"

#include <qpen.h>
#include <qrect.h>

class QPixmap;

class SelectedRectangleTool : public ShapeTool
{
public:
    SelectedRectangleTool(DrawPad* drawPad, DrawPadCanvas* drawPadCanvas);
    ~SelectedRectangleTool();

    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);

    QString getNameString() { return QString("SelectedRectangleTool"); }

    void initNewPage();
    void savePasteToOldPixmap();
    void clearSelectedRect();

protected:
    void drawFinalShape(QPainter& p);
    void drawTemporaryShape(QPainter& p);

private:
    void drawPixmap(QPixmap* pixmap);
    void drawOldPixmap(QPixmap* pixmap);

    QPen m_pen;
    bool m_pressed;
    bool m_moved;
    bool m_selected;
    bool m_dragging; // never set

public:
    QRect m_rect;

private:
    QPixmap* m_pPixmap; // never set
    QPixmap* m_pOldPixmap; // the page without the rectangle
    int m_width;
    int m_height;
};

#endif // SELECTEDRECTANGLETOOL_H
