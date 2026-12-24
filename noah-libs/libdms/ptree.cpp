// The tree of Pythagoras: every square carries two smaller ones on top.

#include <math.h>
#include <algorithm>

#include <qbrush.h>
#include <qpen.h>

#include "dmsgeometry.h"
#include "ptree.h"
#include "dmshostinit.h"

int PTree::MAX = 4;
int PTree::Colornum = 360;
QCanvas *PTree::container;
double PTree::angle;
int PTree::count;

PTree::PTree(PTree *p, QCanvas *canvas)
    : QCanvasPolygon(canvas)
{
    parent = p;
    setBrush(QBrush(Qt::black));
    setPen(QPen(Qt::red));
    points = QPointArray(4);
    if (parent)
        depth = parent->depth + 1;
    else
        depth = 0;
    if (depth < MAX) {
        left = new PTree(this, container);
        left->setBrush(QBrush(Qt::red));
        right = new PTree(this, container);
        right->setBrush(QBrush(Qt::green));
    }
    count++;
}

// a: the corner at the bottom right, b: at the bottom left
void PTree::reset(tag_CDMSPOINT a, tag_CDMSPOINT b)
{
    tag_CDMSPOINT r;
    r = GetRotatePoint(b, a, 90);
    QPoint p, q;
    p.setX(dmsPix(r.x));
    p.setY(dmsPix(r.y));
    q.setX(dmsPix(a.x));
    q.setY(dmsPix(a.y));
    FixMe(p, q);
}

void PTree::offset(int dx, int dy)
{
    points.translate(dx, dy);
    setPoints(points);
    ShowChild();
}

void PTree::UpdateByPointC(QPoint c)
{
    FixMe(points[1], c);
    ShowChild();
    canvas()->update();
}

void PTree::ShowChild()
{
    QPoint top = getTopPoint();
    left->FixMe(points[0], top);
    left->show();
    right->FixMe(top, points[3]);
    right->show();
    if (depth < MAX - 1 && right && left) {
        right->ShowChild();
        left->ShowChild();
    }
}

// The square with the base a b. Its colour follows from the direction of its middle.
void PTree::FixMe(QPoint a, QPoint b)
{
    tag_CDMSPOINT p, q, r, s;
    p.x = a.x();
    p.y = a.y();
    q.x = b.x();
    q.y = b.y();
    points.setPoint(1, a);
    points.setPoint(2, b);
    r = GetRotatePoint(q, p, 90);
    points.setPoint(0, dmsPix(r.x), dmsPix(r.y));
    s = GetRotatePoint(p, q, 270);
    points.setPoint(3, dmsPix(s.x), dmsPix(s.y));
    setPoints(points);
    QPoint m((points[0].x() + points[2].x()) / 2, (points[0].y() + points[2].y()) / 2);
    int w = std::max(m.x(), 0);
    int h = std::max(m.y(), 0);
    double part = atan((double)h / (double)w) * 180 / M_PI * Colornum;
    int i = dmsInt(min(Colornum - 1.0, part / 360));
    i = i % (Colornum / 4);
    int n = Colornum / 12;
    int red = i - (int)max(0.0, i - n);
    i = i - red;
    int green = i - (int)max(0.0, i - n);
    i = i - green;
    int blue = i - (int)max(0.0, i - n);
    QColor color(red * 255 / n, green * 255 / n, blue * 255 / n);
    setBrush(QBrush(color));
}

QPoint PTree::getTopPoint()
{
    double k = cos(angle * (M_PI / 180));
    tag_CDMSPOINT p, q, r;
    p.x = points[0].x();
    p.y = points[0].y();
    q.x = points[3].x();
    q.y = points[3].y();
    r = GetRotatePoint(q, p, angle);
    return QPoint(dmsPix(p.x + k * (r.x - p.x)), dmsPix(p.y + k * (r.y - p.y)));
}

void PTree::ShowMe()
{
    show();
    canvas()->update();
}
