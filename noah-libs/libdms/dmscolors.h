#ifndef DMSCOLORS_H
#define DMSCOLORS_H

/* Default colours of the objects, and the directory of the pictures. As in dmspublic.h the vendor's header defines them as
 * statics, each source has its own copy. The names are ours, after the class whose constructor uses the colour. */

#include <qcolor.h>
#include <qstring.h>

static const QString s_dmsPicPath = "./pics/dms/";

static QColor s_colorFocus(Qt::blue);
static QColor s_colorPoint(Qt::red);
static QColor s_colorConstrainPoint(Qt::green);
static QColor s_colorMPoint(Qt::black);
static QColor s_colorZLine(255, 128, 0);
static QColor s_colorRay(128, 0, 255);
static QColor s_colorLine(Qt::darkGreen);
static QColor s_colorLengthSegment(0, 255, 255);
static QColor s_colorPerSegment(135, 206, 250);
static QColor s_colorTangentLine(139, 101, 8);
static QColor s_colorParallelLine(105, 105, 105);
static QColor s_colorTangentTwoCircle(0, 128, 255);
static QColor s_colorTangentTwoCircle2(128, 255, 255);
static QColor s_color13(255, 0, 0);    // not used
static QColor s_color14(255, 0, 0);    // not used
static QColor s_colorTwoLine(255, 128, 0);
static QColor s_colorTangentLine2(75, 77, 47);
static QColor s_colorTangentLine3(0, 0, 221);
static QColor s_colorCircle(Qt::magenta);
static QColor s_colorArc(128, 128, 255);
static QColor s_colorFan(141, 215, 106);
static QColor s_colorTangentCircle(255, 128, 192);
static QColor s_colorTangentCircle2(0, 128, 255);
static QColor s_colorConic(153, 50, 204);
static QColor s_colorEllipse(64, 128, 255);
static QColor s_colorParabola(0, 64, 0);
static QColor s_colorParabolaFocusLine(0, 0, 128);
static QColor s_color27(0, 128, 125);    // not used
static QColor s_color28(64, 0, 64);    // not used
static QColor s_colorPolygon(0, 128, 255);
static QColor s_color30(0, 128, 255);    // not used
static QColor s_color31(0, 128, 192);    // not used
static QColor s_color32(0, 62, 91);    // not used
static QColor s_color33(128, 255, 255);    // not used
static QColor s_color34(128, 0, 0);    // not used
static QColor s_color35(128, 64, 0);    // not used
static QColor s_color36(0, 128, 0);    // not used
static QColor s_color37(0, 0, 160);    // not used
static QColor s_color38(128, 128, 64);    // not used
static QColor s_color39(77, 77, 38);    // not used
static QColor s_colorDMS4P(85, 103, 12);
static QColor s_color41(145, 149, 233);    // not used
static QColor s_colorRegion(243, 160, 139);
static QColor s_colorAngle(0, 128, 128);
static QColor s_colorParallelVector(240, 150, 130);
static QColor s_colorVector(20, 75, 33);
static QColor s_colorVectorAddMinus(0, 255, 0);
static QColor s_colorVectorOP(224, 84, 119);
static QColor s_colorVectorOP2(52, 169, 203);
static QColor s_color49(128, 56, 41);    // not used

#endif
