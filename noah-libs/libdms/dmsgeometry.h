#ifndef DMSGEOMETRY_H
#define DMSGEOMETRY_H

#include "dmsgeotypes.h"

/* The C functions of the geometry units of libdms. All names are the vendor's, spelling included;
 * most functions are a pair: X() only calls _X(). Structs are passed and returned by value.
 *
 * Functions that return a pointer allocate the result with malloc() and return 0 if there is
 * none; the caller frees it. */

#ifdef __cplusplus
extern "C" {
#endif

// vectors, angles, rotation
double _ArcToAngle(double);
double ArcToAngle(double);
double _AngleToArc(double);
double AngleToArc(double);
tag_CDMSPOINT PointMoveByVector(tag_CDMSPOINT, Tag_CDMSLine);
Tag_CDMSLine LineMoveByVector(Tag_CDMSLine, Tag_CDMSLine);
tag_CDMSCIRCLE CircleMoveByVector(tag_CDMSCIRCLE, Tag_CDMSLine);
Tag_CDMSLine VectorMoveToPoint(Tag_CDMSLine, tag_CDMSPOINT);
void ConicFivePointMoveByVector(tag_CDMSPOINT *, Tag_CDMSLine, tag_CDMSPOINT *);
tag_CDMSCONIC _ConicMoveByVector(tag_CDMSCONIC, Tag_CDMSLine);
tag_CDMSCONIC ConicMoveByVector(tag_CDMSCONIC, Tag_CDMSLine);
tag_CDMSPOLYGON PolygonMoveByVector(tag_CDMSPOLYGON, Tag_CDMSLine);
char *_ConvertDoubleToStr(double);
int _IsVariable(char *, int);
char *FounctionMoveByVector(char *, Tag_CDMSLine);
tag_CDMSANGLEVALUE _AngleSpinFormAngle(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSANGLEVALUE AngleSpinFormAngle(tag_CDMSPOINT, tag_CDMSPOINT, double);
Tag_CDMSLine _AngleSpinFormLine(tag_CDMSPOINT, tag_CDMSPOINT, double);
Tag_CDMSLine AngleSpinFormLine(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOINT _AngleSpinFormPoint(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOINT AngleSpinFormPoint(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSANGLEVALUE _TreePointAngle(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
void PolygonAngle(tag_CDMSPOLYGON, tag_CDMSANGLEVALUE *);
tag_CDMSANGLEVALUE XAxisWithPoint(tag_CDMSPOINT);
int RayLineArcWithXAxis(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, double *, double *);
int TwoLineAngularNBisector(Tag_CDMSLine, Tag_CDMSLine, Tag_CDMSLine *, int);
int AngularNBisector(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, Tag_CDMSLine *, int);
Tag_CDMSLine _AngularBisector(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
int TwoLineAngularBisector(Tag_CDMSLine, Tag_CDMSLine, Tag_CDMSLine *);
Tag_CDMSLine AngularBisector(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSANGLEVALUE TreePointAngle(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
int _TwoVectorAngle(Tag_CDMSLine, Tag_CDMSLine, tag_CDMSANGLEVALUE *);
int XAxisWithVector(Tag_CDMSLine, tag_CDMSANGLEVALUE *);
int TwoVectorAngle(Tag_CDMSLine, Tag_CDMSLine, tag_CDMSANGLEVALUE *);
int _TwoLineAngle(Tag_CDMSLine, Tag_CDMSLine, tag_CDMSANGLEVALUE *);
int TwoLineAngle(Tag_CDMSLine, Tag_CDMSLine, tag_CDMSANGLEVALUE *);
tag_CDMSPOINT _GetPointMirrorPoint(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT _GetLineMirrorPoint(tag_CDMSPOINT, Tag_CDMSLine);
Tag_CDMSLine _GetLineMirrorLine(Tag_CDMSLine, Tag_CDMSLine);
tag_CDMSPOINT GetPointMirrorPoint(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT GetLineMirrorPoint(tag_CDMSPOINT, Tag_CDMSLine);
Tag_CDMSLine GetLineMirrorLine(Tag_CDMSLine, Tag_CDMSLine);
double max(double, double);
double min(double, double);
tag_CDMSPOINT *GetRotateConic(tag_CDMSPOINT *, tag_CDMSPOINT, double);
tag_CDMSPOLYGON GetRotatePolygon(tag_CDMSPOLYGON, tag_CDMSPOINT, double);
tag_CDMSPOINT _GetRotatePoint(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOINT GetRotatePoint(tag_CDMSPOINT, tag_CDMSPOINT, double);
Tag_CDMSLine _GetRotateLine(Tag_CDMSLine, tag_CDMSPOINT, double);
Tag_CDMSLine GetRotateLine(Tag_CDMSLine, tag_CDMSPOINT, double);

// circles
double GetCircleRadius(tag_CDMSCIRCLE);
int PointCircleMakeCircle(tag_CDMSPOINT, tag_CDMSCIRCLE, tag_CDMSCIRCLE *);
int PointCircleMakeOutCircle(tag_CDMSPOINT, tag_CDMSCIRCLE, tag_CDMSCIRCLE *);
int PointCircleMakeInnerCircle(tag_CDMSPOINT, tag_CDMSCIRCLE, tag_CDMSCIRCLE *);
tag_CDMSCIRCLE CenterPSegmentCircle(tag_CDMSPOINT, Tag_CDMSLine);
tag_CDMSCIRCLE CenterPointPointCircle(tag_CDMSPOINT, tag_CDMSPOINT);
int _PointCircleMakeTangent(tag_CDMSPOINT, tag_CDMSCIRCLE, Tag_CDMSLine *);
int TwoCircleMakeTangent(tag_CDMSCIRCLE, tag_CDMSCIRCLE, Tag_CDMSLine *);
int TwoCircleMakeOutTangent(tag_CDMSCIRCLE, tag_CDMSCIRCLE, Tag_CDMSLine *);
int TwoCircleMakeInnerTangent(tag_CDMSCIRCLE, tag_CDMSCIRCLE, Tag_CDMSLine *);
int PointCircleMakeTangent(tag_CDMSPOINT, tag_CDMSCIRCLE, Tag_CDMSLine *);
int TangentPointToConic(tag_CDMSCONIC, tag_CDMSPOINT, Tag_CDMSLine *);
int TangentConicPointToConic(tag_CDMSCONIC, tag_CDMSPOINT, Tag_CDMSLine *);
tag_CDMSCIRCLE *_TreePointCircle(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSCIRCLE *TreePointCircle(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
double *CenterPiontAndTwoPointMakeArc(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT *CenterPiontAndTwoPointMakeArcPiont(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSCIRCLE TowPathPointCircle(tag_CDMSPOINT, tag_CDMSPOINT);

// conics
tag_CDMSPOINTLIST GetTowLine(void);
int KernelIsEqual(double, double);
int KernelIsZero(double);
tag_CDMSCONIC _Matrix_of_parabolic(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSCONIC Matrix_of_parabolic(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, int *);
tag_CDMSCONIC SymplifyCoeffOfConic(tag_CDMSCONIC);
double GeoVec2DLength(double, double);
void GetCircleParametersEquation(tag_CDMSCONIC, double *, tag_CDMSPOINT *);
tag_CDMSPOINTLIST GetPointOnStandardEllipseConic(tag_CDMSCONIC);
void ConvertToOrignalPointCoordinate(tag_CDMSPOINTLIST *, double, tag_CDMSPOINT);
tag_CDMSPOINTLIST GetPointOnStandardParabolaConic(tag_CDMSCONIC, double, tag_CDMSPOINT,
                                                  tag_CDMSPOINT *, int);
void GetIntersectOfConicWithScreen(tag_CDMSCONIC, double, double, double, double, tag_CDMSPOINT *,
                                   int *);
tag_CDMSCONIC _Matrix_of_hyperbolic(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSCONIC Hyperbolic_3_points(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, int *);
tag_CDMSCONIC Matrix_of_hyperbolic(tag_CDMSPOINT, tag_CDMSPOINT, double, int *);
tag_CDMSCONIC _Matrix_of_ellipse(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSCONIC Ellipse_3_points(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, int *);
tag_CDMSCONIC Matrix_of_ellipse(tag_CDMSPOINT, tag_CDMSPOINT, double, int *);
void DMSClassifyConic(tag_CDMSCONIC *);
tag_CDMSCONIC FivePointcomputeConic(tag_CDMSPOINT *);
void ConvertNoCenterConicToStandardConic(double *, double *, double *,
                                         tag_CDMSPOINT *);
void ConvertCenterConicToStandardConic(double *, double *, double *, tag_CDMSPOINT *);
int _ConvertConicToStandardConic(tag_CDMSCONIC *, double *, double *, tag_CDMSPOINT *);
tag_CDMSPOINT _GetCenterPointOfConic(tag_CDMSCONIC);
Tag_CDMSLine PerpendicularDiameterOfConic(tag_CDMSCONIC, Tag_CDMSLine);
Tag_CDMSLine ParallDiameterOfConic(tag_CDMSCONIC, Tag_CDMSLine);
tag_CDMSPOINT GetCenterPointOfConic(tag_CDMSCONIC);
tag_CDMSPOINT *GetPointOnEllipse(tag_CDMSCONIC, int);
void GetFocusOfEllipse(tag_CDMSCONIC, tag_CDMSPOINT *);
double GetEccentricityEOfEllipse(tag_CDMSCONIC);
void GetAlignmentLineOfEllipse(tag_CDMSCONIC, Tag_CDMSLine *);
double GetShortAxisOfEllipse(tag_CDMSCONIC);
double GetLongAxisOfEllipse(tag_CDMSCONIC);
void GetAsymptoteLineOfHyperbolic(tag_CDMSCONIC, Tag_CDMSLine *);
void GetFocusOfHyperbolic(tag_CDMSCONIC, tag_CDMSPOINT *);
Tag_CDMSLine GetAlignmentLineOfparabolic(tag_CDMSCONIC);
tag_CDMSPOINT GetFocusOfparabolic(tag_CDMSCONIC);
void GetParabolaParametersEquation(tag_CDMSCONIC, tag_CDMSPOINT *, Tag_CDMSLine *, tag_CDMSPOINT *,
                                   int *);
void GetHyperbolaParametersEquation(tag_CDMSCONIC, double *, double *, tag_CDMSPOINT *,
                                    Tag_CDMSLine *, tag_CDMSPOINT *, int *);
void GetEllipseParametersEquation(tag_CDMSCONIC, double *, double *, tag_CDMSPOINT *,
                                  tag_CDMSPOINT *, int *);
int ConvertConicToStandardConic(tag_CDMSCONIC *, double *, double *, tag_CDMSPOINT *);
tag_CDMSPOINTLIST GetPointOnStandardHyperbolicConic(tag_CDMSCONIC, double, tag_CDMSPOINT,
                                                    tag_CDMSPOINT *, int);
tag_CDMSPOINTLIST GetPointOnConic(tag_CDMSCONIC *);

// lines
Tag_CDMSLine _Coefficient(Tag_CDMSLine);
Tag_CDMSLine LineToPoints(Tag_CDMSLine);
Tag_CDMSLine _Coefficient_two(tag_CDMSPOINT, tag_CDMSPOINT);
double _Slope(Tag_CDMSLine);
Tag_CDMSLine _Vector(tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine _VectorPoint(tag_CDMSPOINT);
Tag_CDMSLine _Direction(Tag_CDMSLine);
Tag_CDMSLine _PerpendicularVector(Tag_CDMSLine);
Tag_CDMSLine _PerpendicularVectorPoint(tag_CDMSPOINT);
tag_CDMSPOINT _SegmentLength(tag_CDMSPOINT, double);
Tag_CDMSLine _CoefficientLine(Tag_CDMSLine);
Tag_CDMSLine _CoefficientPoint_two(tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine _Perpendicular(tag_CDMSPOINT, Tag_CDMSLine);
int _PointOn(tag_CDMSPOINT, Tag_CDMSLine);
Tag_CDMSLine _Line(tag_CDMSPOINT, Tag_CDMSLine);
Tag_CDMSLine Coefficient(Tag_CDMSLine);
Tag_CDMSLine Coefficient_two(tag_CDMSPOINT, tag_CDMSPOINT);
double Slope(Tag_CDMSLine);
Tag_CDMSLine CoefficientLine(Tag_CDMSLine);
Tag_CDMSLine CoefficientPoint_two(tag_CDMSPOINT, tag_CDMSPOINT);
int PointOn(tag_CDMSPOINT, Tag_CDMSLine);
void Line_two(Tag_CDMSLine, tag_CDMSPOINT *, tag_CDMSPOINT *);
void Ray(Tag_CDMSLine, tag_CDMSPOINT *);
Tag_CDMSLine PerpendicularSegment(tag_CDMSPOINT, Tag_CDMSLine);
Tag_CDMSLine Perpendicular(tag_CDMSPOINT, Tag_CDMSLine);
void Linevector(Tag_CDMSLine, tag_CDMSPOINT *, tag_CDMSPOINT *);
Tag_CDMSLine _UnitPerpendicularVector(Tag_CDMSLine);
Tag_CDMSLine _UnitVector(Tag_CDMSLine);
Tag_CDMSLine PerpendicularBisector(Tag_CDMSLine);
Tag_CDMSLine PerpendicularBisector_two(tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine Line(tag_CDMSPOINT, Tag_CDMSLine);
void _Line_two(Tag_CDMSLine, tag_CDMSPOINT *, tag_CDMSPOINT *);
double _Linedistance(Tag_CDMSLine, Tag_CDMSLine);
double Linedistance(Tag_CDMSLine, Tag_CDMSLine);
double _Linelength(Tag_CDMSLine);
double Linelength(Tag_CDMSLine);
Tag_CDMSLine ParallelSegment(tag_CDMSPOINT, Tag_CDMSLine);
double _LinePointdistance(Tag_CDMSLine, tag_CDMSPOINT);
double LinePointdistance(Tag_CDMSLine, tag_CDMSPOINT);
double _PointPointdistance(tag_CDMSPOINT, tag_CDMSPOINT);
double PointPointdistance(tag_CDMSPOINT, tag_CDMSPOINT);
void PerpendicularVector(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT *, tag_CDMSPOINT *,
                         tag_CDMSPOINT *);
void Parallelvector(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT *, tag_CDMSPOINT *,
                    tag_CDMSPOINT *);
void RayParallelvector(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT *,
                       tag_CDMSPOINT *, tag_CDMSPOINT *, tag_CDMSPOINT *);
double _Segment(tag_CDMSPOINT, tag_CDMSPOINT);
double Segment(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT _CTwoPointMidPoint(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT CTwoPointMidPoint(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT CSegmentMidPoint(Tag_CDMSLine);
int _CompareTwoPoint(tag_CDMSPOINT, tag_CDMSPOINT);
int CompareTwoPoint(tag_CDMSPOINT, tag_CDMSPOINT);
int _CompareTwoDoubleData(double, double);
int CompareTwoDoubleData(double, double);
int _PointOnLine(tag_CDMSPOINT, Tag_CDMSLine);
int PointOnLine(tag_CDMSPOINT, Tag_CDMSLine);

// intersections (from GeoGebra's GeoConic and AlgoIntersect...)
int isContinuous(void);
int _isZero(double);
void intersectingLines(double *, Tag_CDMSLine *);
void doubleLine(Tag_CDMSLine *);
void parallelLines(double *, Tag_CDMSLine *);
int ccccheckDefined(double *);
Tag_CDMSLine _GetLineTwoPoints(Tag_CDMSLine);
tag_CDMSPOINT *_IntersectLines(Tag_CDMSLine, Tag_CDMSLine, int *);
tag_CDMSPOINT *IntersectLines(Tag_CDMSLine, Tag_CDMSLine, int *);
tag_CDMSPOINT *CSegmentRatioPoint(Tag_CDMSLine, double);
tag_CDMSPOINT *_CTwoPointRatioPoint(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOINT *CTwoPointRatioPoint(tag_CDMSPOINT, tag_CDMSPOINT, double);
int compositor(tag_CDMSPOINT *, int);
int rooty(tag_CDMSCONIC, double, double *);
int _PointOnConic(tag_CDMSPOINT, tag_CDMSCONIC);
int PointOnConic(tag_CDMSPOINT, tag_CDMSCONIC);
double length(double, double);
void setEigenvectors(void);
int handleSzero(double *, Tag_CDMSLine *);
int classifyParabolicConic(double *, Tag_CDMSLine *);
void setParabolicEigenvectors(void);
int _solveQuadratic(double, double, double, double *);
int classifyMidpointConic(double *, Tag_CDMSLine *);
int _classifyConic(double *, Tag_CDMSLine *);
tag_CDMSPOINT *_IntersectCircles(tag_CDMSCIRCLE, tag_CDMSCIRCLE);
tag_CDMSPOINT *IntersectCircles(tag_CDMSCIRCLE, tag_CDMSCIRCLE);
tag_CDMSPOINT *_IntersectLineCircle(Tag_CDMSLine, tag_CDMSCIRCLE);
tag_CDMSPOINT *TangentPointCircle(Tag_CDMSLine, tag_CDMSCIRCLE);
tag_CDMSPOINT *IntersectLineCircle(Tag_CDMSLine, tag_CDMSCIRCLE);
double pow_value(double, double);
int solvecubic(double, double, double, double, double *);
tag_CDMSPOINT *_IntersectLineConic(Tag_CDMSLine, tag_CDMSCONIC);
int IntersectConicsWithEqualSubmatrixS(tag_CDMSCONIC, tag_CDMSCONIC, tag_CDMSPOINT *);
int _IntersectConics(tag_CDMSCONIC, tag_CDMSCONIC, tag_CDMSPOINT *);
int IntersectCircleConic(tag_CDMSCIRCLE, tag_CDMSCONIC, tag_CDMSPOINT *);
int IntersectConics(tag_CDMSCONIC, tag_CDMSCONIC, tag_CDMSPOINT *);
tag_CDMSPOINT *IntersectLineConic(Tag_CDMSLine, tag_CDMSCONIC);
tag_CDMSPOINT *TangentPoint(Tag_CDMSLine, tag_CDMSCONIC);
tag_CDMSPOINT PolarToDirector(tag_CDMSPOINT);
tag_CDMSPOINT DirectorToPolar(tag_CDMSPOINT);
double _ThreePointRatio(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
double ThreePointRatio(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT _TangentIntersectLineConic(Tag_CDMSLine, tag_CDMSCONIC);
tag_CDMSPOINT TangentIntersectLineConic(Tag_CDMSLine, tag_CDMSCONIC);
tag_CDMSPOINT TangentIntersectLineCircle(Tag_CDMSLine, tag_CDMSCIRCLE);

// transformations and polygons
tag_CDMSPOINT FocusOfPolygon(tag_CDMSPOLYGON);
tag_CDMSPOINT FocusOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT DilatePoint(tag_CDMSPOINT, double, tag_CDMSPOINT);
Tag_CDMSLine DilateLine(Tag_CDMSLine, double, tag_CDMSPOINT);
void DilateConic(tag_CDMSPOINT *, tag_CDMSPOINT *, int, double, tag_CDMSPOINT);
tag_CDMSPOINT PointMirrorPoint(tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine LineMirrorPoint(Tag_CDMSLine, tag_CDMSPOINT);
void ConicMirrorPoint(tag_CDMSPOINT *, tag_CDMSPOINT *, int, tag_CDMSPOINT);
int SimilarTriangle(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT,
                    tag_CDMSPOINT *);
tag_CDMSPOLYGON *PolygonMirrorPoint(tag_CDMSPOLYGON, tag_CDMSPOINT);
tag_CDMSPOLYGON *DilatePolygon(tag_CDMSPOLYGON, double, tag_CDMSPOINT);
tag_CDMSPOLYGON *_NPointFormPolygon(tag_CDMSPOINT *, int);
tag_CDMSPOLYGON *_FourPointFormQuadrilateral(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT,
                                             tag_CDMSPOINT);
tag_CDMSPOLYGON *FourPointFormQuadrilateral(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT,
                                            tag_CDMSPOINT);
tag_CDMSPOLYGON *ThreePointFormTriangle(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT _PointMirrorLine(tag_CDMSPOINT, Tag_CDMSLine);
tag_CDMSPOLYGON *PolygonMirrorLine(tag_CDMSPOLYGON, Tag_CDMSLine);
void ConicMirrorLine(tag_CDMSPOINT *, tag_CDMSPOINT *, int, Tag_CDMSLine);
Tag_CDMSLine LineMirrorLine(Tag_CDMSLine, Tag_CDMSLine);
tag_CDMSPOINT PointMirrorLine(tag_CDMSPOINT, Tag_CDMSLine);
tag_CDMSPOLYGON *CenterAndTopPointFormPolygon(tag_CDMSPOINT, tag_CDMSPOINT, int);
tag_CDMSPOLYGON *ThreePointFormRhombu(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOLYGON *TwoAdjacentPointFormPolygon(tag_CDMSPOINT, tag_CDMSPOINT, int);
tag_CDMSPOLYGON *_TwoPointFormRectangular(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOLYGON *TwoPointFormSquare(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOLYGON *TwoPointFormRectangular(tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOLYGON *ThreePointFormIsoscelesTrapezoid(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOLYGON *TwoPointFormIsoscelesTrapezoid(tag_CDMSPOINT, tag_CDMSPOINT, double, double);
tag_CDMSPOLYGON *ThreePointFormTrapezoidal(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, double);
tag_CDMSPOLYGON *ThreePointFormRectangularTrapezoid(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOLYGON *_ThreePointFormParallelogram(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOLYGON *TwoPointFormParallelogram(tag_CDMSPOINT, tag_CDMSPOINT, double, double);
tag_CDMSPOLYGON *ThreePointFormParallelogram(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT *PedalOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT *OrthocenterOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT *_InOrthocenterOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT *InOrthocenterOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSCIRCLE *InnerCircleOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT *OutCircumcenterOfTreePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOLYGON *_TwoPointTwoAngleFormTriangle(tag_CDMSPOINT, tag_CDMSPOINT, double, double);
tag_CDMSPOLYGON *TwoPointTwoAngleFormTriangle(tag_CDMSPOINT, tag_CDMSPOINT, double, double);
tag_CDMSPOINT *TwoPointTwoAngleFormTrianglePoint(tag_CDMSPOINT, tag_CDMSPOINT, double, double);

// screen coordinates, text
void _XYtoScreenXY(double *, double *);
void XYtoScreenXY(double *, double *);
void _ScreenXYtoXY(double *, double *);
void ScreenXYtoXY(double *, double *);
double _XtoScreenX(double);
double XtoScreenX(double);
double _YtoScreenY(double);
double YtoScreenY(double);
double _ScreenXtoX(double);
double ScreenXtoX(double);
double _ScreenYtoY(double);
double ScreenYtoY(double);
char *AddBracketToString(char **, char *);
char *ChangeMinusstring(char **, char *);
int GetDiskFreeSize(char *);

// areas, vectors, statistics
double DetArea(tag_CDMSPOINT, tag_CDMSPOINT);
double CalcPolygonArea(tag_CDMSPOLYGON *);
tag_CDMSPOINT CalcCentroid(tag_CDMSPOLYGON *);
double CalcCircleCircum(tag_CDMSCIRCLE *);
double CalcCircleArea(tag_CDMSCIRCLE *);
double distance(tag_CDMSPOINT, tag_CDMSPOINT);
double CalcPolygonCircum(tag_CDMSPOLYGON *);
tag_CDMSPOINT VectorCordinate(tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine VectorSumFromSamePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine VectorDifFromSamePoint(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine VectorSum(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine VectorDif(tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine VectorAdd(tag_CDMSPOINT, tag_CDMSPOINT);
Tag_CDMSLine VectorMinus(tag_CDMSPOINT, tag_CDMSPOINT);
double _ConvertDegreeToArg(double);
double ConvertDegreeToArg(double);
void _VectorLengthArg(tag_CDMSPOINT, tag_CDMSPOINT, double *, double *);
tag_CDMSPOINT *Evolution(tag_CDMSPOINT, int);
Tag_CDMSLine VectorPower(tag_CDMSPOINT, int);
void VectorCosangle(tag_CDMSPOINT, tag_CDMSPOINT *);
Tag_CDMSLine VectorSquare(tag_CDMSPOINT);
Tag_CDMSLine VectorDivision(tag_CDMSPOINT, tag_CDMSPOINT, int *);
Tag_CDMSLine VectorMultiply(tag_CDMSPOINT, tag_CDMSPOINT);
double _VectorArg(tag_CDMSPOINT, tag_CDMSPOINT);
double VectorArg(tag_CDMSPOINT, tag_CDMSPOINT);
double _VectorLength(tag_CDMSPOINT, tag_CDMSPOINT);
double VectorLength(tag_CDMSPOINT, tag_CDMSPOINT);
tag_CDMSPOINT VectorPolar(tag_CDMSPOINT, tag_CDMSPOINT);
void VectorLengthArg(tag_CDMSPOINT, tag_CDMSPOINT, double *, double *);
double *CalculatePlural(double *, int, int *);
double CalculateArithmeticAverage(double *, int, int);

#ifdef __cplusplus
}
#endif

#endif
