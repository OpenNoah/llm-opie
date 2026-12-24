#ifndef STAMPTOOL_H
#define STAMPTOOL_H

// np1501: puts a picture on the page, which can be moved until the next tool is chosen

#include "shapetool.h"

#include <qrect.h>

class QPixmap;

class StampTool : public ShapeTool
{
    Q_OBJECT

public:
    StampTool(const QString& name, DrawPad* drawPad, DrawPadCanvas* drawPadCanvas);
    ~StampTool();

    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);

    QString getNameString() { return QString("StampTool"); }

    void clearSelectedRect();
    void drawFinalStamp();
    void saveStampToPixmap();

public slots:
    void addTimerNumber();

protected:
    void drawFinalShape(QPainter& p);
    void drawTemporaryShape(QPainter& p);

private:
    void drawStamp();
    void drawPixmap(QPixmap* pixmap);

    QString m_name;
    bool m_pressed;
    bool m_active;
    bool m_moved;
    QRect m_rect;
    QPixmap* m_pPixmap;
    QPixmap* m_pFramePixmap; // the same with a frame, while it is moved
    QPixmap* m_pOldPixmap; // the page without the stamp
    int m_unused;
    int m_timerNumber; // never set
};

#endif // STAMPTOOL_H
