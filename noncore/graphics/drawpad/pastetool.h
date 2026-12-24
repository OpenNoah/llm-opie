#ifndef PASTETOOL_H
#define PASTETOOL_H

// np1501: puts the picture of the clipboard on the page

#include "shapetool.h"

#include <qrect.h>

class QPixmap;

class PasteTool : public ShapeTool
{
public:
    PasteTool(const QPixmap& pixmap, DrawPad* drawPad, DrawPadCanvas* drawPadCanvas);
    ~PasteTool();

    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);

    QString getNameString() { return QString("PasteTool"); }

    void setPasteToolPixmap(QPixmap& pixmap);
    void initBakPixmap();

protected:
    void drawFinalShape(QPainter& p);
    void drawTemporaryShape(QPainter& p);

private:
    void drawStamp();
    void drawPixmap(const QPixmap* pixmap);

    bool m_pressed;

public:
    bool m_active; // cleared by a click beside the picture

private:
    bool m_moved;
    QRect m_rect;
    QPixmap* m_pPixmap;
    QPixmap* m_pFramePixmap; // the same with a frame, while it is moved
    QPixmap* m_pOldPixmap; // the page without the picture
    bool m_draw;
};

#endif // PASTETOOL_H
