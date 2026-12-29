// The transformations of the drawing: turn about a point, scale from a point, move, mirror at a point or a line.
//
// The functions with a pointer to the image at the end write it (with FixItem()), the others return the new
// coordinates. "from" is the object, "to" its image.

#include "dmsnames.h"

#include <math.h>

#include "dmstranslate.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsellipse.h"
#include "dmsfiveconic.h"
#include "dmsfunction.h"
#include "dmsfunctionconic.h"
#include "dmshyperbola.h"
#include "dmsline.h"
#include "dmsparabola.h"
#include "dmspoint.h"
#include "dmsradiusarc.h"
#include "dmsradiusfan.h"
#include "dmsregion.h"
#include "dmsthreearc.h"
#include "dmsthreecircle.h"
#include "dmsthreefan.h"
#include "dmsthreepointsbow.h"
#include "dmsvector.h"
#include "dmshostinit.h"

// Moves "to", the image of "from". kind is the kind of the object * 1000 + the kind of the center or axis * 10 +
// what to do: 0 mirror at the point "center", 1 turn (by a degrees about it), 2 scale (by a), 3 move (by a, b),
// 4 mirror at the line "center".
void DMSTranslate::TranslateItem(DMSBaseAttribute *from, DMSBaseAttribute *center, DMSBaseAttribute *to, int kind,
                                 double a, double b)
{
    DMSTranslate translate;

    qDebug("model=%d", kind);
    if (a > 999999 || a < -999999)
        return;
    int mode = kind % 10;
    if (mode == 3 && (b > 999999 || b < -999999))
        return;
    int object = kind / 1000 * 1000;
    tag_CDMSPOINT point;
    tag_CDMSPOINT by;
    Tag_CDMSLine line HOST_ZERO;
    tag_CDMSPOINT points[5];

    switch (object / 1000) {
    case 10: {
        DMSPoint *item = (DMSPoint *)from;
        switch (mode) {
        case 0:
            point = translate.Mirror(item, (DMSPoint *)center);
            break;
        case 1:
            point = translate.Rotate(item, a, (DMSPoint *)center);
            break;
        case 2:
            point = translate.Scale(item, a, (DMSPoint *)center);
            break;
        case 3:
            by.x = a;
            by.y = b;
            point = translate.Move(item, by);
            break;
        case 4:
            point = translate.Mirror(item, (DMSLine *)center);
            break;
        }
        translate.FixItem((DMSPoint *)to, point);
        break;
    }
    case 20: {
        DMSLine *item = (DMSLine *)from;
        switch (mode) {
        case 0:
            line = translate.Mirror(item, (DMSPoint *)center);
            break;
        case 1:
            line = translate.Rotate(item, a, (DMSPoint *)center);
            break;
        case 2:
            line = translate.Scale(item, a, (DMSPoint *)center);
            break;
        case 3:
            by.x = a;
            by.y = b;
            line = translate.Move(item, by);
            break;
        case 4:
            line = translate.Mirror(item, (DMSLine *)center);
            break;
        }
        translate.FixItem((DMSLine *)to, line);
        break;
    }
    case 30: {
        if (((DMSCircle *)from)->rtti() == 1044 && !((DMSThreeCircle *)from)->m_496) {
            DMSCircle *circle = (DMSCircle *)to;
            circle->setRadius(0);
            if (circle->getCenter()) {
                circle->getCenter()->setExist(false);
                circle->getCenter()->setDmsHide(false);
            }
            return;
        }
        DMSCircle *item = (DMSCircle *)from;
        DMSCircle *image = (DMSCircle *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 40: {
        DMSArc *item = (DMSArc *)from;
        DMSArc *image = (DMSArc *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 50: {
        DMSFan *item = (DMSFan *)from;
        DMSFan *image = (DMSFan *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 60: {
        DMSFiveConic *item = (DMSFiveConic *)from;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, points);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, points);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, points);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, points);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, points);
            translate.FixItem((DMSFiveConic *)to, points);    // and again below
            break;
        }
        translate.FixItem((DMSFiveConic *)to, points);
        break;
    }
    case 61: {
        DMSEllipseThreePoint *item = (DMSEllipseThreePoint *)from;
        DMSEllipseThreePoint *image = (DMSEllipseThreePoint *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 62: {
        DMSEllipseFocusLenght *item = (DMSEllipseFocusLenght *)from;
        DMSEllipseFocusLenght *image = (DMSEllipseFocusLenght *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 63: {
        DMSParabolaFocusOnLinePoint *item = (DMSParabolaFocusOnLinePoint *)from;
        DMSParabolaFocusOnLinePoint *image = (DMSParabolaFocusOnLinePoint *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 64: {
        DMSParabolaFocusLine *item = (DMSParabolaFocusLine *)from;
        DMSParabolaFocusLine *image = (DMSParabolaFocusLine *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 65: {
        DMSHyperbolaFocusOnPoint *item = (DMSHyperbolaFocusOnPoint *)from;
        DMSHyperbolaFocusOnPoint *image = (DMSHyperbolaFocusOnPoint *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 66: {
        DMSHyperbolaFocusLenght *item = (DMSHyperbolaFocusLenght *)from;
        DMSHyperbolaFocusLenght *image = (DMSHyperbolaFocusLenght *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 67:
        switch (mode) {
        case 0:
            ((DMSFunctionConic *)to)->setFunctionConicStr(((DMSFunctionConic *)from)->m_1892);
            ((DMSFunctionConic *)to)->functionSymmetry(2);
            break;
        case 3: {
            double zoom = DmsZoom;
            ((DMSFunctionConic *)to)->setFunctionConicStr(((DMSFunctionConic *)from)->m_1892);
            Vector v;
            v.x = a / zoom;
            v.y = b / -zoom;
            v.z = 0;
            ((DMSFunctionConic *)to)->functionMove(v);
            break;
        }
        case 4: {
            int y = dmsInt(floor(ScreenYtoY(((DMSLine *)center)->m_368->m_376)));
            qDebug("re->getStartPoint()->getY()=%d", y);
            ((DMSFunctionConic *)to)->setFunctionConicStr(((DMSFunctionConic *)from)->m_1892);
            ((DMSFunctionConic *)to)->functionSymmetry(y == 0);
            break;
        }
        }
        break;
    case 68:
        switch (mode) {
        case 0:
            ((DMSFunction *)to)->setExpress(((DMSFunction *)from)->GetExpress());
            ((DMSFunction *)to)->functionSymmetry(2);
            break;
        case 3: {
            double zoom = DmsZoom;
            ((DMSFunction *)to)->setExpress(((DMSFunction *)from)->GetExpress());
            by.x = a / zoom;
            by.y = b / -zoom;
            ((DMSFunction *)to)->functionMove(by);
            break;
        }
        case 4: {
            int y = dmsInt(floor(ScreenYtoY(((DMSLine *)center)->m_368->m_376)));
            qDebug("re->getStartPoint()->getY()=%d", y);
            ((DMSFunction *)to)->setExpress(((DMSFunction *)from)->GetExpress());
            ((DMSFunction *)to)->functionSymmetry(y == 0);
            break;
        }
        }
        break;
    case 69: {
        DMSThreePointsBow *item = (DMSThreePointsBow *)from;
        DMSThreePointsBow *image = (DMSThreePointsBow *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        break;
    }
    case 70: {
        DMSRegion *item = (DMSRegion *)from;
        DMSRegion *image = (DMSRegion *)to;
        switch (mode) {
        case 0:
            translate.Mirror(item, (DMSPoint *)center, image);
            break;
        case 1:
            translate.Rotate(item, a, (DMSPoint *)center, image);
            break;
        case 2:
            translate.Scale(item, a, (DMSPoint *)center, image);
            break;
        case 3:
            by.x = a;
            by.y = b;
            translate.Move(item, by, image);
            break;
        case 4:
            translate.Mirror(item, (DMSLine *)center, image);
            break;
        }
        image->drawregion();
        break;
    }
    }
    to->compute();
}

void DMSTranslate::Mirror(DMSRegion *from, DMSPoint *center, DMSRegion *to)
{
    for (int i = 0; i < (int)to->points().count(); i++)
        FixItem(to->points().at(i), Mirror(from->points().at(i), center));
}

void DMSTranslate::Mirror(DMSCircle *from, DMSLine *axis, DMSCircle *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Mirror(points.at(i), axis));
    to->setRadius(from->m_384);
}

// The image of an arc runs the other way round. The arc itself is mirrored, its first and last point change places,
// the angles are computed, and then it is put back.
void DMSTranslate::Mirror(DMSArc *from, DMSLine *axis, DMSArc *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    tag_CDMSPOINT p1, p2, p3, p4;       // the points of the object as they were
    switch (from->rtti()) {
    case 1060: {
        DMSThreeArc *arc = (DMSThreeArc *)from;
        FillStruct(from->getCenter(), &p1);
        FillStruct(arc->m_412, &p2);
        FillStruct(arc->m_416, &p3);
        FillStruct(arc->m_460, &p4);
        for (int i = 0; i < (int)points.count(); i++)
            FixItem(points.at(i), Mirror(points.at(i), axis));
        from->compute();
        if (from != to) {
            to->m_368 = from->m_368;
            to->m_372 = from->m_372;
            FixItem(from->getCenter(), p1);
            FixItem(arc->m_412, p2);
            FixItem(arc->m_416, p3);
            FixItem(arc->m_460, p4);
            for (int i = 0; i < (int)images.count(); i++)
                FixItem(images.at(i), Mirror(points.at(i), axis));
            from->compute();
        }
        break;
    }
    case 1059: {
        FillStruct(from->m_412, &p4);
        FillStruct(from->m_416, &p3);
        FillStruct(from->getCenter(), &p2);
        for (int i = 0; i < (int)points.count(); i++)
            FixItem(points.at(i), Mirror(points.at(i), axis));
        from->SwapFirstAndSecondPoints();
        from->compute();
        if (from != to) {
            to->m_368 = from->m_368;
            to->m_372 = from->m_372;
            from->SwapFirstAndSecondPoints();
            FixItem(from->m_412, p4);
            FixItem(from->m_416, p3);
            FixItem(from->getCenter(), p2);
            for (int i = 0; i < (int)images.count(); i++)
                FixItem(images.at(i), Mirror(points.at(i), axis));
            from->compute();
        }
        break;
    }
    case 1058: {
        FillStruct(from->m_412, &p2);
        FillStruct(from->m_416, &p3);
        FillStruct(from->getCenter(), &p4);
        for (int i = 0; i < (int)points.count(); i++)
            FixItem(points.at(i), Mirror(points.at(i), axis));
        from->SwapFirstAndSecondPoints();
        from->compute();
        if (from != to) {
            to->m_368 = from->m_368;
            to->m_372 = from->m_372;
            from->SwapFirstAndSecondPoints();
            FixItem(from->m_412, p2);
            FixItem(from->m_416, p3);
            FixItem(from->getCenter(), p4);
            for (int i = 0; i < (int)images.count(); i++)
                FixItem(images.at(i), Mirror(points.at(i), axis));
            from->compute();
        }
        break;
    }
    }
    to->setAngles(to->m_368 * 16, to->m_372 * 16);
    to->m_400 = from->m_400;
}

void DMSTranslate::Mirror(DMSRegion *from, DMSLine *axis, DMSRegion *to)
{
    for (int i = 0; i < (int)to->points().count(); i++)
        FixItem(to->points().at(i), Mirror(from->points().at(i), axis));
}

void DMSTranslate::Rotate(DMSCircle *from, double angle, DMSPoint *center, DMSCircle *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Rotate(points.at(i), angle, center));
    to->setRadius(from->m_384);
}

void DMSTranslate::Rotate(DMSArc *from, double angle, DMSPoint *center, DMSArc *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Rotate(points.at(i), angle, center));
    double start = from->m_368 + angle;
    to->m_368 = dmsInt(start > 0 ? start : start + 360);
    to->m_372 = from->m_372;
    to->setAngles(to->m_368 * 16, to->m_372 * 16);
    to->m_400 = from->m_400;
}

void DMSTranslate::Rotate(DMSFan *from, double angle, DMSPoint *center, DMSFan *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Rotate(points.at(i), angle, center));
    double start = from->m_448 + angle;
    to->m_448 = dmsInt(start > 0 ? start : start + 360);
    to->m_452 = from->m_452;
    to->setAngles(to->m_448 * 16, to->m_452 * 16);
    to->setRadius(from->m_384);
}

void DMSTranslate::Rotate(DMSRegion *from, double angle, DMSPoint *center, DMSRegion *to)
{
    for (int i = 0; i < (int)to->points().count(); i++)
        FixItem(to->points().at(i), Rotate(from->points().at(i), angle, center));
}

void DMSTranslate::Scale(DMSCircle *from, double factor, DMSPoint *center, DMSCircle *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Scale(points.at(i), factor, center));
    to->setRadius(from->m_384 * factor);
}

void DMSTranslate::Scale(DMSArc *from, double factor, DMSPoint *center, DMSArc *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Scale(points.at(i), factor, center));
    to->m_368 = from->m_368;
    to->m_372 = from->m_372;
    to->setAngles(to->m_368 * 16, to->m_372 * 16);
    to->m_400 = from->m_400 * factor;
}

void DMSTranslate::Scale(DMSFan *from, double factor, DMSPoint *center, DMSFan *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Scale(points.at(i), factor, center));
    to->m_448 = from->m_448;
    to->m_452 = from->m_452;
    to->setAngles(to->m_448 * 16, to->m_452 * 16);
    to->setRadius(from->m_384 * factor);
}

void DMSTranslate::Scale(DMSRegion *from, double factor, DMSPoint *center, DMSRegion *to)
{
    for (int i = 0; i < (int)to->points().count(); i++)
        FixItem(to->points().at(i), Scale(from->points().at(i), factor, center));
}

void DMSTranslate::Move(DMSCircle *from, const tag_CDMSPOINT &by, DMSCircle *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Move(points.at(i), by));
    to->setRadius(from->m_384);
}

void DMSTranslate::Move(DMSArc *from, const tag_CDMSPOINT &by, DMSArc *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Move(points.at(i), by));
    to->m_368 = from->m_368;
    to->m_372 = from->m_372;
    to->setAngles(to->m_368 * 16, to->m_372 * 16);
    to->m_400 = from->m_400;
}

void DMSTranslate::Move(DMSFan *from, const tag_CDMSPOINT &by, DMSFan *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Move(points.at(i), by));
    // the angles of the image itself stay as they are, ComputePoint() sets them
    to->setAngles(from->m_448 * 16, from->m_452 * 16);
    to->setRadius(from->m_384);
}

void DMSTranslate::Move(DMSRegion *from, const tag_CDMSPOINT &by, DMSRegion *to)
{
    for (int i = 0; i < (int)to->points().count(); i++)
        FixItem(to->points().at(i), Move(from->points().at(i), by));
}

// Whether an object can be dragged: all points that make it can.
//
bool DMSTranslate::checkMoveable(DMSCircle *item)
{
    QList<DMSPoint> points;
    item->getHandlePoint(points);
    if (item->rtti() == 1043)
        points.remove(item->getCenter());
    for (int i = 0; i < (int)points.count(); i++) {
        if (!checkMoveable(points.at(i)))
            return 0;
    }
    return 1;
}

bool DMSTranslate::checkMoveable(DMSArc *item)
{
    QList<DMSPoint> points;
    item->getHandlePoint(points);
    if (item->rtti() == 1060)
        points.remove(item->getCenter());
    for (int i = 0; i < (int)points.count(); i++) {
        if (!checkMoveable(points.at(i)))
            return 0;
    }
    return 1;
}

bool DMSTranslate::checkMoveable(DMSFan *item)
{
    QList<DMSPoint> points;
    item->getHandlePoint(points);
    for (int i = 0; i < (int)points.count(); i++) {
        if (!checkMoveable(points.at(i)))
            return 0;
    }
    return 1;
}

bool DMSTranslate::checkMoveable(DMSRegion *item)
{
    for (int i = 0; i < (int)item->points().count(); i++) {
        if (!checkMoveable(item->points().at(i)))
            return 0;
    }
    return 1;
}

void DMSTranslate::Mirror(DMSCircle *from, DMSPoint *center, DMSCircle *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Mirror(points.at(i), center));
    to->setRadius(from->m_384);
}

void DMSTranslate::Mirror(DMSArc *from, DMSPoint *center, DMSArc *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Mirror(points.at(i), center));
    to->m_372 = from->m_372;
    to->m_368 = from->m_368 + 180;
    to->setAngles(to->m_368 * 16, to->m_372 * 16);
    to->m_400 = from->m_400;
}

void DMSTranslate::Mirror(DMSFan *from, DMSPoint *center, DMSFan *to)
{
    QList<DMSPoint> points;
    from->getHandlePoint(points);
    QList<DMSPoint> images;
    to->getHandlePoint(images);
    for (int i = 0; i < (int)images.count(); i++)
        FixItem(images.at(i), Mirror(points.at(i), center));
    to->m_452 = from->m_452;
    to->m_448 = from->m_448 + 180;
    to->setAngles(to->m_448 * 16, to->m_452 * 16);
    to->setRadius(from->m_384);
}

void DMSTranslate::Mirror(DMSHyperbolaFocusLenght *from, DMSLine *axis, DMSHyperbolaFocusLenght *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, axis));
    FixItem(to->m_1884, Mirror(from->m_1884, axis));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Rotate(DMSEllipseFocusLenght *from, double angle, DMSPoint *center, DMSEllipseFocusLenght *to)
{
    FixItem(to->m_1880, Rotate(from->m_1880, angle, center));
    FixItem(to->m_1884, Rotate(from->m_1884, angle, center));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Rotate(DMSHyperbolaFocusLenght *from, double angle, DMSPoint *center, DMSHyperbolaFocusLenght *to)
{
    FixItem(to->m_1880, Rotate(from->m_1880, angle, center));
    FixItem(to->m_1884, Rotate(from->m_1884, angle, center));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Scale(DMSEllipseFocusLenght *from, double factor, DMSPoint *center, DMSEllipseFocusLenght *to)
{
    FixItem(to->m_1880, Scale(from->m_1880, factor, center));
    FixItem(to->m_1884, Scale(from->m_1884, factor, center));
    to->setLenght(QString::number(from->m_1888 * factor));
}

void DMSTranslate::Scale(DMSHyperbolaFocusLenght *from, double factor, DMSPoint *center, DMSHyperbolaFocusLenght *to)
{
    FixItem(to->m_1880, Scale(from->m_1880, factor, center));
    FixItem(to->m_1884, Scale(from->m_1884, factor, center));
    to->setLenght(QString::number(from->m_1888 * factor));
}

void DMSTranslate::Move(DMSEllipseFocusLenght *from, const tag_CDMSPOINT &by, DMSEllipseFocusLenght *to)
{
    FixItem(to->m_1880, Move(from->m_1880, by));
    FixItem(to->m_1884, Move(from->m_1884, by));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Move(DMSHyperbolaFocusLenght *from, const tag_CDMSPOINT &by, DMSHyperbolaFocusLenght *to)
{
    FixItem(to->m_1880, Move(from->m_1880, by));
    FixItem(to->m_1884, Move(from->m_1884, by));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Mirror(DMSEllipseThreePoint *from, DMSPoint *center, DMSEllipseThreePoint *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, center));
    FixItem(to->m_1884, Mirror(from->m_1884, center));
    FixItem(to->m_1888, Mirror(from->m_1888, center));
}

void DMSTranslate::Mirror(DMSEllipseFocusLenght *from, DMSPoint *center, DMSEllipseFocusLenght *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, center));
    FixItem(to->m_1884, Mirror(from->m_1884, center));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Mirror(DMSParabolaFocusOnLinePoint *from, DMSPoint *center, DMSParabolaFocusOnLinePoint *to)
{
    FixItem(to->m_764, Mirror(from->m_764, center));
    FixItem(to->m_768, Mirror(from->m_768, center));
    FixItem(to->m_772, Mirror(from->m_772, center));
}

void DMSTranslate::Mirror(DMSParabolaFocusLine *from, DMSPoint *center, DMSParabolaFocusLine *to)
{
    FixItem(to->m_764, Mirror(from->m_764, center));
    FixItem(to->m_768, Mirror(from->m_768, center));
}

void DMSTranslate::Mirror(DMSHyperbolaFocusOnPoint *from, DMSPoint *center, DMSHyperbolaFocusOnPoint *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, center));
    FixItem(to->m_1884, Mirror(from->m_1884, center));
    FixItem(to->m_1888, Mirror(from->m_1888, center));
}

void DMSTranslate::Mirror(DMSHyperbolaFocusLenght *from, DMSPoint *center, DMSHyperbolaFocusLenght *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, center));
    FixItem(to->m_1884, Mirror(from->m_1884, center));
    to->setLenght(QString::number(from->m_1888));
}

// As for the arcs.
void DMSTranslate::Mirror(DMSFan *from, DMSLine *axis, DMSFan *to)
{
    tag_CDMSPOINT p1, p2, p3, p4;       // the points of the object as they were
    switch (from->rtti()) {
    case 1075: {
        DMSThreeFan *fan = (DMSThreeFan *)from;
        FillStruct(fan->m_464, &p1);
        FillStruct(fan->m_468, &p4);
        FillStruct(fan->m_472, &p3);
        FillStruct(from->getCenter(), &p2);
        FixItem(fan->m_464, Mirror(fan->m_464, axis));
        FixItem(fan->m_468, Mirror(fan->m_468, axis));
        FixItem(fan->m_472, Mirror(fan->m_472, axis));
        FixItem(from->getCenter(), Mirror(from->getCenter(), axis));
        from->compute();
        if (from != to) {
            to->m_448 = from->m_448;
            to->m_452 = from->m_452;
            to->setAngles(to->m_448 * 16, to->m_452 * 16);
            FixItem(fan->m_464, p1);
            FixItem(fan->m_468, p4);
            FixItem(fan->m_472, p3);
            FixItem(from->getCenter(), p2);
            FixItem(to->getCenter(), Mirror(from->getCenter(), axis));
            from->compute();
        }
        break;
    }
    case 1074: {
        DMSRadiusFan *fan = (DMSRadiusFan *)from;
        FillStruct(fan->m_472, &p2);
        FillStruct(fan->m_476, &p3);
        FillStruct(from->getCenter(), &p4);
        FixItem(fan->m_472, Mirror(fan->m_472, axis));
        FixItem(fan->m_476, Mirror(fan->m_476, axis));
        FixItem(from->getCenter(), Mirror(from->getCenter(), axis));
        fan->SwapStartAndEndPoints();
        from->compute();
        if (from != to) {
            to->m_448 = from->m_448;
            to->m_452 = from->m_452;
            to->setAngles(from->m_448 * 16, to->m_452 * 16);
            fan->SwapStartAndEndPoints();
            FixItem(fan->m_472, p2);
            FixItem(fan->m_476, p3);
            FixItem(from->getCenter(), p4);
            FixItem(to->getCenter(), Mirror(from->getCenter(), axis));
            from->compute();
        }
        break;
    }
    }
    to->setRadius(from->m_384);
}

void DMSTranslate::Mirror(DMSEllipseThreePoint *from, DMSLine *axis, DMSEllipseThreePoint *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, axis));
    FixItem(to->m_1884, Mirror(from->m_1884, axis));
    FixItem(to->m_1888, Mirror(from->m_1888, axis));
}

void DMSTranslate::Mirror(DMSEllipseFocusLenght *from, DMSLine *axis, DMSEllipseFocusLenght *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, axis));
    FixItem(to->m_1884, Mirror(from->m_1884, axis));
    to->setLenght(QString::number(from->m_1888));
}

void DMSTranslate::Mirror(DMSParabolaFocusOnLinePoint *from, DMSLine *axis, DMSParabolaFocusOnLinePoint *to)
{
    FixItem(to->m_764, Mirror(from->m_764, axis));
    FixItem(to->m_768, Mirror(from->m_768, axis));
    FixItem(to->m_772, Mirror(from->m_772, axis));
}

void DMSTranslate::Mirror(DMSParabolaFocusLine *from, DMSLine *axis, DMSParabolaFocusLine *to)
{
    FixItem(to->m_764, Mirror(from->m_764, axis));
    FixItem(to->m_768, Mirror(from->m_768, axis));
}

void DMSTranslate::Mirror(DMSHyperbolaFocusOnPoint *from, DMSLine *axis, DMSHyperbolaFocusOnPoint *to)
{
    FixItem(to->m_1880, Mirror(from->m_1880, axis));
    FixItem(to->m_1884, Mirror(from->m_1884, axis));
    FixItem(to->m_1888, Mirror(from->m_1888, axis));
}

void DMSTranslate::Rotate(DMSEllipseThreePoint *from, double angle, DMSPoint *center, DMSEllipseThreePoint *to)
{
    FixItem(to->m_1880, Rotate(from->m_1880, angle, center));
    FixItem(to->m_1884, Rotate(from->m_1884, angle, center));
    FixItem(to->m_1888, Rotate(from->m_1888, angle, center));
}

void DMSTranslate::Rotate(DMSParabolaFocusOnLinePoint *from, double angle, DMSPoint *center, DMSParabolaFocusOnLinePoint *to)
{
    FixItem(to->m_764, Rotate(from->m_764, angle, center));
    FixItem(to->m_768, Rotate(from->m_768, angle, center));
    FixItem(to->m_772, Rotate(from->m_772, angle, center));
}

void DMSTranslate::Rotate(DMSParabolaFocusLine *from, double angle, DMSPoint *center, DMSParabolaFocusLine *to)
{
    FixItem(to->m_764, Rotate(from->m_764, angle, center));
    FixItem(to->m_768, Rotate(from->m_768, angle, center));
}

void DMSTranslate::Rotate(DMSHyperbolaFocusOnPoint *from, double angle, DMSPoint *center, DMSHyperbolaFocusOnPoint *to)
{
    FixItem(to->m_1880, Rotate(from->m_1880, angle, center));
    FixItem(to->m_1884, Rotate(from->m_1884, angle, center));
    FixItem(to->m_1888, Rotate(from->m_1888, angle, center));
}

void DMSTranslate::Scale(DMSEllipseThreePoint *from, double factor, DMSPoint *center, DMSEllipseThreePoint *to)
{
    FixItem(to->m_1880, Scale(from->m_1880, factor, center));
    FixItem(to->m_1884, Scale(from->m_1884, factor, center));
    FixItem(to->m_1888, Scale(from->m_1888, factor, center));
}

void DMSTranslate::Scale(DMSParabolaFocusOnLinePoint *from, double factor, DMSPoint *center, DMSParabolaFocusOnLinePoint *to)
{
    FixItem(to->m_764, Scale(from->m_764, factor, center));
    FixItem(to->m_768, Scale(from->m_768, factor, center));
    FixItem(to->m_772, Scale(from->m_772, factor, center));
}

void DMSTranslate::Scale(DMSParabolaFocusLine *from, double factor, DMSPoint *center, DMSParabolaFocusLine *to)
{
    FixItem(to->m_764, Scale(from->m_764, factor, center));
    FixItem(to->m_768, Scale(from->m_768, factor, center));
}

void DMSTranslate::Scale(DMSHyperbolaFocusOnPoint *from, double factor, DMSPoint *center, DMSHyperbolaFocusOnPoint *to)
{
    FixItem(to->m_1880, Scale(from->m_1880, factor, center));
    FixItem(to->m_1884, Scale(from->m_1884, factor, center));
    FixItem(to->m_1888, Scale(from->m_1888, factor, center));
}

void DMSTranslate::Move(DMSEllipseThreePoint *from, const tag_CDMSPOINT &by, DMSEllipseThreePoint *to)
{
    FixItem(to->m_1880, Move(from->m_1880, by));
    FixItem(to->m_1884, Move(from->m_1884, by));
    FixItem(to->m_1888, Move(from->m_1888, by));
}

void DMSTranslate::Move(DMSParabolaFocusOnLinePoint *from, const tag_CDMSPOINT &by, DMSParabolaFocusOnLinePoint *to)
{
    FixItem(to->m_764, Move(from->m_764, by));
    FixItem(to->m_768, Move(from->m_768, by));
    FixItem(to->m_772, Move(from->m_772, by));
}

void DMSTranslate::Move(DMSParabolaFocusLine *from, const tag_CDMSPOINT &by, DMSParabolaFocusLine *to)
{
    FixItem(to->m_764, Move(from->m_764, by));
    FixItem(to->m_768, Move(from->m_768, by));
}

void DMSTranslate::Move(DMSHyperbolaFocusOnPoint *from, const tag_CDMSPOINT &by, DMSHyperbolaFocusOnPoint *to)
{
    FixItem(to->m_1880, Move(from->m_1880, by));
    FixItem(to->m_1884, Move(from->m_1884, by));
    FixItem(to->m_1888, Move(from->m_1888, by));
}

void DMSTranslate::Mirror(DMSThreePointsBow *from, DMSPoint *center, DMSThreePointsBow *to)
{
    FixItem(to->m_380, Mirror(from->m_380, center));
    FixItem(to->m_384, Mirror(from->m_384, center));
    FixItem(to->m_388, Mirror(from->m_388, center));
}

void DMSTranslate::Mirror(DMSThreePointsBow *from, DMSLine *axis, DMSThreePointsBow *to)
{
    FixItem(to->m_380, Mirror(from->m_380, axis));
    FixItem(to->m_384, Mirror(from->m_384, axis));
    FixItem(to->m_388, Mirror(from->m_388, axis));
}

void DMSTranslate::Rotate(DMSThreePointsBow *from, double angle, DMSPoint *center, DMSThreePointsBow *to)
{
    FixItem(to->m_380, Rotate(from->m_380, angle, center));
    FixItem(to->m_384, Rotate(from->m_384, angle, center));
    FixItem(to->m_388, Rotate(from->m_388, angle, center));
}

void DMSTranslate::Scale(DMSThreePointsBow *from, double factor, DMSPoint *center, DMSThreePointsBow *to)
{
    FixItem(to->m_380, Scale(from->m_380, factor, center));
    FixItem(to->m_384, Scale(from->m_384, factor, center));
    FixItem(to->m_388, Scale(from->m_388, factor, center));
}

void DMSTranslate::Move(DMSThreePointsBow *from, const tag_CDMSPOINT &by, DMSThreePointsBow *to)
{
    FixItem(to->m_380, Move(from->m_380, by));
    FixItem(to->m_384, Move(from->m_384, by));
    FixItem(to->m_388, Move(from->m_388, by));
}

void DMSTranslate::FixItem(DMSLine *item, const Tag_CDMSLine &line)
{
    if (item->m_368 && item->m_372) {
        tag_CDMSPOINT p1;
        tag_CDMSPOINT p2;
        p1.x = line.x1;
        p1.y = line.y1;
        p2.x = line.x2;
        p2.y = line.y2;
        FixItem(item->m_368, p1);
        FixItem(item->m_372, p2);
    } else {
        item->m_416 = line.x1;
        item->m_424 = line.y1;
        item->m_432 = line.x2;
        item->m_440 = line.y2;
    }
}

void DMSTranslate::FixItem(DMSFiveConic *item, tag_CDMSPOINT *points)
{
    for (int i = 0; i < 5; i++)
        FixItem(item->m_360.at(i), points[i]);
}

// While several objects are moved together (Tran_Check_ReCord) a point they share moves only once.
void DMSTranslate::FixItem(DMSPoint *item, const tag_CDMSPOINT &point)
{
    if (Tran_Check_ReCord) {
        for (int i = 0; i < (int)RootList.count(); i++) {
            if (item == RootList.at(i)) {
                qDebug((item->dmsName() + " had been translated before this.").latin1());
                return;
            }
        }
        RootList.append(item);
    }
    item->setXY(point.x, point.y, true);
}

void DMSTranslate::Mirror(DMSFiveConic *from, DMSLine *axis, tag_CDMSPOINT *points)
{
    for (int i = 0; i < 5; i++)
        points[i] = Mirror(from->m_360.at(i), axis);
}

void DMSTranslate::Rotate(DMSFiveConic *from, double angle, tag_CDMSPOINT *points)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    Rotate(from, angle, origin, points);
    delete origin;
}

void DMSTranslate::Rotate(DMSFiveConic *from, double angle, DMSPoint *center, tag_CDMSPOINT *points)
{
    for (int i = 0; i < 5; i++)
        points[i] = Rotate(from->m_360.at(i), angle, center);
}

void DMSTranslate::Scale(DMSFiveConic *from, double factor, tag_CDMSPOINT *points)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    Scale(from, factor, origin, points);
    delete origin;
}

void DMSTranslate::Scale(DMSFiveConic *from, double factor, DMSPoint *center, tag_CDMSPOINT *points)
{
    for (int i = 0; i < 5; i++)
        points[i] = Scale(from->m_360.at(i), factor, center);
}

void DMSTranslate::Move(DMSFiveConic *from, const tag_CDMSPOINT &by, tag_CDMSPOINT *points)
{
    for (int i = 0; i < 5; i++)
        points[i] = Move(from->m_360.at(i), by);
}

bool DMSTranslate::checkMoveable(DMSFiveConic *item)
{
    for (int i = 0; i < 5; i++) {
        if (!checkMoveable(item->m_360.at(i)))
            return 0;
    }
    return 1;
}

void DMSTranslate::Mirror(DMSFiveConic *from, DMSPoint *center, tag_CDMSPOINT *points)
{
    for (int i = 0; i < 5; i++)
        points[i] = Mirror(from->m_360.at(i), center);
}

double DMSTranslate::Distance(QPoint p1, QPoint p2)
{
    int dx = p1.x() - p2.x();
    int dy = p1.y() - p2.y();
    return sqrt(dx * dx + dy * dy);
}

Tag_CDMSLine DMSTranslate::Mirror(DMSLine *from, DMSPoint *center)
{
    Tag_CDMSLine line HOST_ZERO;
    FillStruct(from, &line);
    tag_CDMSPOINT c;
    FillStruct(center, &c);
    tag_CDMSPOINT p1;
    p1.x = line.x1;
    p1.y = line.y1;
    tag_CDMSPOINT p2;
    p2.x = line.x2;
    p2.y = line.y2;
    p1 = GetPointMirrorPoint(p1, c);
    p2 = GetPointMirrorPoint(p2, c);
    Tag_CDMSLine image HOST_ZERO;
    image.x1 = p1.x;
    image.y1 = p1.y;
    image.x2 = p2.x;
    image.y2 = p2.y;
    return image;
}

tag_CDMSPOINT DMSTranslate::Mirror(DMSPoint *from, DMSLine *axis)
{
    tag_CDMSPOINT point;
    FillStruct(from, &point);
    Tag_CDMSLine line HOST_ZERO;
    FillStruct(axis, &line);
    tag_CDMSPOINT image;
    image = GetLineMirrorPoint(point, line);
    return image;
}

Tag_CDMSLine DMSTranslate::Mirror(DMSLine *from, DMSLine *axis)
{
    Tag_CDMSLine line HOST_ZERO;
    FillStruct(from, &line);
    Tag_CDMSLine mirror HOST_ZERO;
    FillStruct(axis, &mirror);
    Tag_CDMSLine image HOST_ZERO;
    image = GetLineMirrorLine(line, mirror);
    return image;
}

Tag_CDMSLine DMSTranslate::Rotate(DMSVector *from, double angle)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    Tag_CDMSLine line = Rotate((DMSLine *)from, angle, origin);
    delete origin;
    return line;
}

Tag_CDMSLine DMSTranslate::Rotate(DMSLine *from, double angle)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    Tag_CDMSLine line = Rotate(from, angle, origin);
    delete origin;
    return line;
}

Tag_CDMSLine DMSTranslate::Rotate(DMSLine *from, double angle, DMSPoint *center)
{
    tag_CDMSPOINT c;
    FillStruct(center, &c);
    Tag_CDMSLine line HOST_ZERO;
    FillStruct(from, &line);
    Tag_CDMSLine image HOST_ZERO;
    image = GetRotateLine(line, c, angle);
    return image;
}

tag_CDMSPOINT DMSTranslate::Mirror(DMSPoint *from, DMSPoint *center)
{
    tag_CDMSPOINT point;
    FillStruct(from, &point);
    tag_CDMSPOINT c;
    FillStruct(center, &c);
    tag_CDMSPOINT image;
    image = GetPointMirrorPoint(point, c);
    return image;
}

tag_CDMSPOINT DMSTranslate::Rotate(DMSPoint *from, double angle)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    tag_CDMSPOINT point;
    point = Rotate(from, angle, origin);
    delete origin;
    return point;
}

tag_CDMSPOINT DMSTranslate::Rotate(DMSPoint *from, double angle, DMSPoint *center)
{
    tag_CDMSPOINT point;
    tag_CDMSPOINT c;
    FillStruct(center, &c);
    FillStruct(from, &point);
    tag_CDMSPOINT image;
    image = GetRotatePoint(point, c, angle);
    return image;
}

Tag_CDMSLine DMSTranslate::Scale(DMSLine *from, double factor)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    Tag_CDMSLine line = Scale(from, factor, origin);
    delete origin;
    return line;
}

tag_CDMSPOINT DMSTranslate::Scale(DMSPoint *from, double factor)
{
    DMSPoint *origin = new DMSPoint(0);
    origin->setXY(0, 0, true);
    tag_CDMSPOINT point = Scale(from, factor, origin);
    delete origin;
    return point;
}

// The angle of the direction (x, y) in degrees, 0 to 360.
// vendor: 0/0 for the point (0, 0)
double DMSTranslate::GetAngleByPos(double x, double y)
{
    double angle = asin(y / sqrt(x * x + y * y)) * 180 / M_PI;
    if (x < 0)
        angle = 180 - angle;
    if (angle < 0)
        angle += 360;
    return angle;
}

void DMSTranslate::Struct2QPoint(tag_CDMSPOINT *from, QPoint *to)
{
    to->setX(dmsInt(from->x));
    to->setY(dmsInt(from->y));
}

// Does nothing in the vendor's program either.
void DMSTranslate::Move(DMSFunction *, Tag_CDMSLine)
{
}

void DMSTranslate::Move(DMSFunction *from, Vector by)
{
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = 0;
    line.y1 = 0;
    line.x2 = by.x;
    line.y2 = by.y;
    Move(from, line);
}

void DMSTranslate::FillStruct(DMSPoint *item, tag_CDMSPOINT *point)
{
    point->x = item->m_368;
    point->y = item->m_376;
}

tag_CDMSPOINT DMSTranslate::Scale(DMSPoint *from, double factor, DMSPoint *center)
{
    tag_CDMSPOINT point;
    FillStruct(from, &point);
    tag_CDMSPOINT c;
    FillStruct(center, &c);
    tag_CDMSPOINT image;
    image.x = c.x + (point.x - c.x) * factor;
    image.y = c.y + (point.y - c.y) * factor;
    return image;
}

Tag_CDMSLine DMSTranslate::Scale(DMSLine *from, double factor, DMSPoint *center)
{
    Tag_CDMSLine line HOST_ZERO;
    tag_CDMSPOINT point;
    point = Scale(from->m_368, factor, center);
    line.x1 = point.x;
    line.y1 = point.y;
    point = Scale(from->m_372, factor, center);
    line.x2 = point.x;
    line.y2 = point.y;
    return line;
}

// The coordinates of a line; those kept in the line itself if it has no end points.
void DMSTranslate::FillStruct(DMSLine *item, Tag_CDMSLine *line)
{
    if (item->m_368 && item->m_372) {
        line->x1 = item->m_368->m_368;
        line->y1 = item->m_368->m_376;
        line->x2 = item->m_372->m_368;
        line->y2 = item->m_372->m_376;
    } else {
        line->x1 = item->m_416;
        line->y1 = item->m_424;
        line->x2 = item->m_432;
        line->y2 = item->m_440;
    }
}

Tag_CDMSLine DMSTranslate::Move(DMSLine *from, const tag_CDMSPOINT &by)
{
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = from->m_368->m_368 + by.x;
    line.y1 = from->m_368->m_376 + by.y;
    line.x2 = from->m_372->m_368 + by.x;
    line.y2 = from->m_372->m_376 + by.y;
    return line;
}

tag_CDMSPOINT DMSTranslate::Move(DMSPoint *from, const tag_CDMSPOINT &by)
{
    tag_CDMSPOINT point;
    point.x = from->m_368 + by.x;
    point.y = from->m_376 + by.y;
    return point;
}

Tag_CDMSLine DMSTranslate::GetLineBy2P(DMSPoint *p1, DMSPoint *p2)
{
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = p1->m_368;
    line.y1 = p1->m_376;
    line.x2 = p2->m_368;
    line.y2 = p2->m_376;
    return line;
}

bool DMSTranslate::checkMoveable(DMSLine *item)
{
    return item->m_368->m_412 && item->m_372->m_412;
}

bool DMSTranslate::checkMoveable(DMSPoint *item)
{
    return item->m_412;
}

bool DMSTranslate::checkMoveable(DMSHyperbolaFocusLenght *item)
{
    return checkMoveable(item->m_1880) && checkMoveable(item->m_1884);
}

bool DMSTranslate::checkMoveable(DMSHyperbolaFocusOnPoint *item)
{
    return checkMoveable(item->m_1880) && checkMoveable(item->m_1884) && checkMoveable(item->m_1888);
}

bool DMSTranslate::checkMoveable(DMSParabolaFocusLine *item)
{
    return checkMoveable(item->m_764) && checkMoveable(item->m_768);
}

bool DMSTranslate::checkMoveable(DMSParabolaFocusOnLinePoint *item)
{
    return checkMoveable(item->m_764) && checkMoveable(item->m_768) && checkMoveable(item->m_772);
}

bool DMSTranslate::checkMoveable(DMSEllipseFocusLenght *item)
{
    return checkMoveable(item->m_1880) && checkMoveable(item->m_1884);
}

bool DMSTranslate::checkMoveable(DMSEllipseThreePoint *item)
{
    return checkMoveable(item->m_1880) && checkMoveable(item->m_1884) && checkMoveable(item->m_1888);
}

void DMSTranslate::QPoint2Struct(QPoint *from, tag_CDMSPOINT *to)
{
    to->x = from->x();
    to->y = from->y();
}
