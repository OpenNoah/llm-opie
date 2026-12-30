#include <qbitarray.h>              // not needed
#include "avtnote.h"
#include <qfile.h>
#include <qregion.h>
#include <iostream>
#include <math.h>
#include <stdio.h>

AVTNoteDriver::AVTNoteDriver()
{
    notes.setAutoDelete(TRUE);
    modified = FALSE;
    notes.clear();
}

AVTNoteDriver::~AVTNoteDriver()
{
    notes.clear();
}

void AVTNoteDriver::setDataFileName(const QString &name)
{
    fileName = name;
    if (!QFile::exists(fileName))
        createFile();
    QFile file(fileName);
    if (file.open(IO_ReadOnly)) {
        if (file.size() == 0) {
            printf("rebuild note file\n");
            QString text("");
            text = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n";
            text += QString("<root>\r\n");
            text += QString("</root>\r\n");
            doc.setContent(text);
        } else {
            doc.setContent(&file);
        }
        file.close();
    }
}

void AVTNoteDriver::createFile()
{
    QString text("");
    text = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n";
    text += QString("<root>\r\n");
    text += QString("</root>\r\n");
    QByteArray utf8 = text.utf8();
    QFile file(fileName);
    if (file.open(IO_WriteOnly)) {
        file.writeBlock(utf8.data(), utf8.size() - 1);
        file.close();
    }
}

void AVTNoteDriver::loadNoteList(const QString &flag)
{
    notes.clear();
    noteNode.clear();
    if (!doc.isDocument())
        return;
    QDomNamedNodeMap attrs;
    QDomNode node;
    QDomNodeList list = doc.elementsByTagName("note");
    for (int i = 0; i < (int)list.length(); i++) {
        node = list.item(i);
        attrs = node.attributes();
        if (attrs.namedItem("flag").nodeValue() == flag) {
            noteNode = node;
            break;
        }
    }
    if (noteNode.isNull()) {
        QDomNodeList roots = doc.elementsByTagName("root");
        if (roots.length() == 0 || roots.length() > 1)
            return;
        node = roots.item(0);
        QDomElement note = doc.createElement("note");
        note.setAttribute("flag", flag);
        node.appendChild(note);
        noteNode = note;
    }
    QDomNodeList points;
    list = noteNode.childNodes();
    for (int i = 0; i < (int)list.length(); i++) {
        AVTNote *note = new AVTNote;
        notes.append(note);
        node = list.item(i);
        attrs = node.attributes();
        note->tool = attrs.namedItem("tool").nodeValue().toInt();
        points = node.childNodes();
        note->points.resize(points.length());
        for (int j = 0; j < (int)points.length(); j++) {
            attrs = points.item(j).attributes();
            note->points[j].rx() = attrs.namedItem("x").nodeValue().toInt();
            note->points[j].ry() = attrs.namedItem("y").nodeValue().toInt();
        }
    }
}

void AVTNoteDriver::saveNoteList()
{
    if (modified) {
        modified = FALSE;
        updateToFile();
    }
}

bool AVTNoteDriver::addNote(AVTNote *note)
{
    if (!noteNode.isNull()) {
        QDomNode item;
        QDomElement elem = doc.createElement("item");
        elem.setAttribute("tool", note->tool);
        noteNode.appendChild(elem);
        item = elem;
        for (int i = 0; i < (int)note->points.size(); i++) {
            elem = doc.createElement("p");
            elem.setAttribute("x", note->points[i].x());
            elem.setAttribute("y", note->points[i].y());
            item.appendChild(elem);
        }
        modified = TRUE;
    }
    notes.append(note);
    return TRUE;
}

bool AVTNoteDriver::delNote(AVTNote *note)
{
    if (!noteNode.isNull()) {
        int i = notes.find(note);
        if (i >= 0) {
            QDomNodeList list = noteNode.childNodes();
            noteNode.removeChild(list.item(i));
            modified = TRUE;
        }
    }
    notes.remove(note);
    return TRUE;
}

void AVTNoteDriver::updateToFile()
{
    QByteArray utf8 = doc.toString().utf8();
    QFile file(fileName);
    if (file.open(IO_WriteOnly)) {
        file.writeBlock(utf8.data(), utf8.size() - 1);
        file.close();
    }
}

static inline double distance(const QPoint &a, const QPoint &b)
{
    double dx = b.x() - a.x();
    double dy = b.y() - a.y();
    return sqrt(dx * dx + dy * dy);
}

static inline void enlarge(QRect &r, int w)
{
    r.setLeft(r.left() - w);
    r.setTop(r.top() - w);
    r.setRight(r.right() + w);
    r.setBottom(r.bottom() + w);
}

void AVTNote::resetRect()
{
    int w = tool == TOOL_PEN ? 2 : tool == TOOL_FLU ? 8 : 1;
    if (points.size() == 1) {
        if (tool == TOOL_PEN)
            w *= 2;
        rect.setRect(points[0].x() - w, points[0].y() - w, w * 2, w * 2);
    } else {
        rect = points.boundingRect().normalize();
        enlarge(rect, w);
    }
}

QRect AVTNote::boundingRect()
{
    if (rect.isNull())
        resetRect();
    return rect;
}

/* What the last step of the pen changed */
QRect AVTNote::lastRect()
{
    int n = points.size();
    if (n <= 0)
        return QRect();
    if (n == 1) {
        int w = tool == TOOL_PEN ? 2 : tool == TOOL_FLU ? 8 : 1;
        if (tool == TOOL_PEN)
            w *= 2;
        return QRect(points[0].x() - w, points[0].y() - w, w * 2, w * 2);
    }
    QPointArray last(2);
    last[0] = points[n - 2];
    last[1] = points[n - 1];
    int w = penWidth() / 2;
    QRect r;
    r = last.boundingRect().normalize();
    enlarge(r, w);
    return r;
}

void AVTNote::fillDistList()
{
    dists.clear();
    int n = points.size();
    if (n < 2) {
        dists.append(0);
        return;
    }
    double w, w2;
    if (tool == TOOL_PEN) {
        w = 1.5;
        w2 = 2.25;
    } else if (tool == TOOL_FLU) {
        w = 8;
        w2 = 64;
    } else {
        w = 0.5;
        w2 = 0.25;
    }
    for (int i = 0; i < n - 1; i++) {
        double d = distance(points[i], points[i + 1]);
        dists.append(w + sqrt(w2 + d * d));
    }
}

static inline bool small(const QPointArray &points, int w)
{
    int minx = 0xffff, miny = 0xffff, maxx = -0xffff, maxy = -0xffff;
    for (int i = 0; i < points.size(); i++) {
        if (points[i].x() < minx)
            minx = points[i].x();
        if (points[i].x() > maxx)
            maxx = points[i].x();
        if (points[i].y() < miny)
            miny = points[i].y();
        if (points[i].y() > maxy)
            maxy = points[i].y();
    }
    return maxx - minx < w && maxy - miny < w;
}

/* Is the point on the stroke: in the ellipse around two of its points */
bool AVTNote::contains(const QPoint &p)
{
    if (!boundingRect().contains(p))
        return FALSE;
    int n = points.size();
    if (n == 1)
        return TRUE;
    int w = penWidth();
    if (small(points, w)) {
        QPoint c = boundingRect().center();
        int r;
        if (tool == TOOL_PEN)
            r = 2;
        else if (tool == TOOL_FLU)
            r = 8;
        else
            r = 1;
        if (tool == TOOL_PEN)
            r *= 2;
        return QRect(c.x() - r, c.y() - r, r * 2, r * 2).contains(p);
    }
    if (dists.isEmpty())
        fillDistList();
    double d0 = distance(p, points[0]);
    for (int i = 0; i < n - 1; i++) {
        double d1 = distance(p, points[i + 1]);
        double d = d0 + d1 - dists[i];
        if (d <= -0.01 || !(d >= 0.01))
            return TRUE;
        d0 = d1;
    }
    return FALSE;
}

/* Leaves out the points in the middle of a horizontal or vertical line */
void AVTNote::optimize()
{
    int n = points.size();
    if (n <= 2)
        return;
    QValueList<int> middle;
    for (int i = 0; i < n - 2; i++) {
        if (points[i].x() == points[i + 1].x() && points[i].x() == points[i + 2].x()
            && ((points[i].y() < points[i + 1].y() && points[i + 1].y() < points[i + 2].y())
                || (points[i].y() >= points[i + 1].y() && points[i + 1].y() >= points[i + 2].y())))
            middle.append(i + 1);
        if ( points[i].y() == points[i + 1].y() ) {
            if ( points[i].y() == points[i + 2].y() && ((points[i].x() < points[i + 1].x() && points[i + 1].x() < points[i + 2].x())
                || (points[i].x() >= points[i + 1].x() && points[i + 1].x() >= points[i + 2].x())) )
                middle.append(i + 1);
        }
    }
    int m = middle.count();
    if (m > 0) {
        QPointArray old;
        old = points.copy();
        points.resize(n - m);
        int k = 0;
        for (int i = 0; i < n; i++) {
            if (middle.find(i) == middle.end())
                points.setPoint(k++, old[i]);
        }
    }
}
