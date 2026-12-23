#ifndef DMSTRANSLATE_H
#define DMSTRANSLATE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include <qpoint.h>

class DMSArc;
class DMSBaseAttribute;
class DMSCircle;
class DMSEllipseFocusLenght;
class DMSEllipseThreePoint;
class DMSFan;
class DMSFiveConic;
class DMSFunction;
class DMSHyperbolaFocusLenght;
class DMSHyperbolaFocusOnPoint;
class DMSLine;
class DMSParabolaFocusLine;
class DMSParabolaFocusOnLinePoint;
class DMSPoint;
class DMSRegion;
class DMSThreePointsBow;
class DMSVector;

class DMSTranslate
{
public:
    void TranslateItem(DMSBaseAttribute *, DMSBaseAttribute *, DMSBaseAttribute *, int, double,
                       double);
    void Mirror(DMSRegion *, DMSPoint *, DMSRegion *);
    void Mirror(DMSCircle *, DMSLine *, DMSCircle *);
    void Mirror(DMSArc *, DMSLine *, DMSArc *);
    void Mirror(DMSRegion *, DMSLine *, DMSRegion *);
    void Rotate(DMSCircle *, double, DMSPoint *, DMSCircle *);
    void Rotate(DMSArc *, double, DMSPoint *, DMSArc *);
    void Rotate(DMSFan *, double, DMSPoint *, DMSFan *);
    void Rotate(DMSRegion *, double, DMSPoint *, DMSRegion *);
    void Scale(DMSCircle *, double, DMSPoint *, DMSCircle *);
    void Scale(DMSArc *, double, DMSPoint *, DMSArc *);
    void Scale(DMSFan *, double, DMSPoint *, DMSFan *);
    void Scale(DMSRegion *, double, DMSPoint *, DMSRegion *);
    void Move(DMSCircle *, const tag_CDMSPOINT &, DMSCircle *);
    void Move(DMSArc *, const tag_CDMSPOINT &, DMSArc *);
    void Move(DMSFan *, const tag_CDMSPOINT &, DMSFan *);
    void Move(DMSRegion *, const tag_CDMSPOINT &, DMSRegion *);
    int checkMoveable(DMSCircle *);
    int checkMoveable(DMSArc *);
    int checkMoveable(DMSFan *);
    int checkMoveable(DMSRegion *);
    void Mirror(DMSCircle *, DMSPoint *, DMSCircle *);
    void Mirror(DMSArc *, DMSPoint *, DMSArc *);
    void Mirror(DMSFan *, DMSPoint *, DMSFan *);
    void Mirror(DMSHyperbolaFocusLenght *, DMSLine *, DMSHyperbolaFocusLenght *);
    void Rotate(DMSEllipseFocusLenght *, double, DMSPoint *, DMSEllipseFocusLenght *);
    void Rotate(DMSHyperbolaFocusLenght *, double, DMSPoint *, DMSHyperbolaFocusLenght *);
    void Scale(DMSEllipseFocusLenght *, double, DMSPoint *, DMSEllipseFocusLenght *);
    void Scale(DMSHyperbolaFocusLenght *, double, DMSPoint *, DMSHyperbolaFocusLenght *);
    void Move(DMSEllipseFocusLenght *, const tag_CDMSPOINT &, DMSEllipseFocusLenght *);
    void Move(DMSHyperbolaFocusLenght *, const tag_CDMSPOINT &, DMSHyperbolaFocusLenght *);
    void Mirror(DMSEllipseThreePoint *, DMSPoint *, DMSEllipseThreePoint *);
    void Mirror(DMSEllipseFocusLenght *, DMSPoint *, DMSEllipseFocusLenght *);
    void Mirror(DMSParabolaFocusOnLinePoint *, DMSPoint *, DMSParabolaFocusOnLinePoint *);
    void Mirror(DMSParabolaFocusLine *, DMSPoint *, DMSParabolaFocusLine *);
    void Mirror(DMSHyperbolaFocusOnPoint *, DMSPoint *, DMSHyperbolaFocusOnPoint *);
    void Mirror(DMSHyperbolaFocusLenght *, DMSPoint *, DMSHyperbolaFocusLenght *);
    void Mirror(DMSFan *, DMSLine *, DMSFan *);
    void Mirror(DMSEllipseThreePoint *, DMSLine *, DMSEllipseThreePoint *);
    void Mirror(DMSEllipseFocusLenght *, DMSLine *, DMSEllipseFocusLenght *);
    void Mirror(DMSParabolaFocusOnLinePoint *, DMSLine *, DMSParabolaFocusOnLinePoint *);
    void Mirror(DMSParabolaFocusLine *, DMSLine *, DMSParabolaFocusLine *);
    void Mirror(DMSHyperbolaFocusOnPoint *, DMSLine *, DMSHyperbolaFocusOnPoint *);
    void Rotate(DMSEllipseThreePoint *, double, DMSPoint *, DMSEllipseThreePoint *);
    void Rotate(DMSParabolaFocusOnLinePoint *, double, DMSPoint *, DMSParabolaFocusOnLinePoint *);
    void Rotate(DMSParabolaFocusLine *, double, DMSPoint *, DMSParabolaFocusLine *);
    void Rotate(DMSHyperbolaFocusOnPoint *, double, DMSPoint *, DMSHyperbolaFocusOnPoint *);
    void Scale(DMSEllipseThreePoint *, double, DMSPoint *, DMSEllipseThreePoint *);
    void Scale(DMSParabolaFocusOnLinePoint *, double, DMSPoint *, DMSParabolaFocusOnLinePoint *);
    void Scale(DMSParabolaFocusLine *, double, DMSPoint *, DMSParabolaFocusLine *);
    void Scale(DMSHyperbolaFocusOnPoint *, double, DMSPoint *, DMSHyperbolaFocusOnPoint *);
    void Move(DMSEllipseThreePoint *, const tag_CDMSPOINT &, DMSEllipseThreePoint *);
    void Move(DMSParabolaFocusOnLinePoint *, const tag_CDMSPOINT &, DMSParabolaFocusOnLinePoint *);
    void Move(DMSParabolaFocusLine *, const tag_CDMSPOINT &, DMSParabolaFocusLine *);
    void Move(DMSHyperbolaFocusOnPoint *, const tag_CDMSPOINT &, DMSHyperbolaFocusOnPoint *);
    void Mirror(DMSThreePointsBow *, DMSPoint *, DMSThreePointsBow *);
    void Mirror(DMSThreePointsBow *, DMSLine *, DMSThreePointsBow *);
    void Rotate(DMSThreePointsBow *, double, DMSPoint *, DMSThreePointsBow *);
    void Scale(DMSThreePointsBow *, double, DMSPoint *, DMSThreePointsBow *);
    void Move(DMSThreePointsBow *, const tag_CDMSPOINT &, DMSThreePointsBow *);
    void FixItem(DMSLine *, const Tag_CDMSLine &);
    void FixItem(DMSFiveConic *, tag_CDMSPOINT *);
    void FixItem(DMSPoint *, const tag_CDMSPOINT &);
    void Mirror(DMSFiveConic *, DMSLine *, tag_CDMSPOINT *);
    void Rotate(DMSFiveConic *, double, tag_CDMSPOINT *);
    void Rotate(DMSFiveConic *, double, DMSPoint *, tag_CDMSPOINT *);
    void Scale(DMSFiveConic *, double, tag_CDMSPOINT *);
    void Scale(DMSFiveConic *, double, DMSPoint *, tag_CDMSPOINT *);
    void Move(DMSFiveConic *, const tag_CDMSPOINT &, tag_CDMSPOINT *);
    int checkMoveable(DMSFiveConic *);
    void Mirror(DMSFiveConic *, DMSPoint *, tag_CDMSPOINT *);
    void Distance(QPoint, QPoint);
    bool checkMoveable(DMSEllipseThreePoint *);
    bool checkMoveable(DMSEllipseFocusLenght *);
    bool checkMoveable(DMSParabolaFocusOnLinePoint *);
    bool checkMoveable(DMSParabolaFocusLine *);
    bool checkMoveable(DMSHyperbolaFocusOnPoint *);
    bool checkMoveable(DMSHyperbolaFocusLenght *);
    bool checkMoveable(DMSPoint *);
    bool checkMoveable(DMSLine *);
    Tag_CDMSLine GetLineBy2P(DMSPoint *, DMSPoint *);
    tag_CDMSPOINT Move(DMSPoint *, const tag_CDMSPOINT &);
    Tag_CDMSLine Move(DMSLine *, const tag_CDMSPOINT &);
    Tag_CDMSLine Mirror(DMSLine *, DMSPoint *);
    tag_CDMSPOINT Mirror(DMSPoint *, DMSLine *);
    Tag_CDMSLine Mirror(DMSLine *, DMSLine *);
    DMSVector *Rotate(DMSVector *, double);
    DMSLine *Rotate(DMSLine *, double);
    Tag_CDMSLine Rotate(DMSLine *, double, DMSPoint *);
    void FillStruct(DMSLine *, Tag_CDMSLine *);
    tag_CDMSPOINT Mirror(DMSPoint *, DMSPoint *);
    DMSPoint *Rotate(DMSPoint *, double);
    tag_CDMSPOINT Rotate(DMSPoint *, double, DMSPoint *);
    DMSLine *Scale(DMSLine *, double);
    Tag_CDMSLine Scale(DMSLine *, double, DMSPoint *);
    DMSPoint *Scale(DMSPoint *, double);
    tag_CDMSPOINT Scale(DMSPoint *, double, DMSPoint *);
    void FillStruct(DMSPoint *, tag_CDMSPOINT *);
    double GetAngleByPos(double, double);
    void Move(DMSFunction *, Vector);
    void Move(DMSFunction *, Tag_CDMSLine);
    void Struct2QPoint(tag_CDMSPOINT *, QPoint *);
    void QPoint2Struct(QPoint *, tag_CDMSPOINT *);

public:
    int                     m_0;
    int                     m_4;
    int                     m_8;
    int                     m_12;
};

#endif
