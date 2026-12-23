#ifndef DMSTYPES_H
#define DMSTYPES_H

#include "dmsgeotypes.h"
#include <qlist.h>
#include <qstring.h>
#include <qstringlist.h>

/* Plain structs shared by the units of libdms. The struct names are the vendor's (from its
 * symbols), the member names are ours. */

class QDataStream;
class DMSBaseAttribute;

struct tag_doublePoint          // DMSZLine
{
    double x;
    double y;
    double angle;
};

struct Vector
{
    double x;
    double y;
};

// the angle of a DMSAngle object, see DMSAngle::setAngleStruct()
struct tag_CDMSAngle
{
    Tag_CDMSLine line1;     // from a point of the first side to the vertex
    Tag_CDMSLine line2;     // from the vertex to a point of the second side
    int type;               // the mark, see DMSAngle::drawShape()
};

// the shape of a point: (2 * size - 1) squared bytes, 1 where a pixel is drawn
struct PointeAttribute
{
    unsigned char size;
    unsigned char *pixels;
};

class DMSLink;
class DMSMPoint;

// How one point of an iterated figure follows from others (DMSGroup). Lines use m_0 and m_4 only.
struct SearchValue
{
    int m_0;            // index of the object, -1 for none
    int m_4;            // index of the center or axis
    int m_8;            // index of the image
    DMSLink *m_12;      // one of the two is set
    DMSMPoint *m_16;
};

// one row header of the statistics table
struct tag_RowInfo
{
    int row;
    QString label;
};

// one column of the statistics table
struct tag_tableList
{
    int col;
    QString label;
    QStringList values;
};

// selected cells of the statistics table and their columns
struct tag_TableSelected
{
    int topRow;
    int leftCol;
    int bottomRow;
    int rightCol;
    QList<tag_tableList> columns;
};

struct tag_StatPalette
{
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    double m_24;
    double m_32;
    double m_40;
    QString m_48;
    QString m_52;
    QString m_56;
    double m_64;
    double m_72;
    double m_80;
    double m_88;
    double m_96;
    double m_104[1000];
    double m_8104[1000];
    QString m_16104;
    QString m_16108;
    QString m_16112;
};

struct tag_StatInfo
{
    unsigned char m_0;      // DMSVariables::m_412: 0 a value, 1 infinite, 2 undefined
    double m_8;
};

struct tag_ComputeRect
{
    int m_0;
    int m_4;
    int m_8;
};

struct SortStruct
{
    int m_0;
    QString m_4;
    QString m_8;
};

// one inequality: a * x + b * y + c, each coefficient with the text the user typed
struct DMSCoffList
{
    void load(QDataStream &);
    void save(QDataStream &);

    double m_0;
    QString m_8;
    double m_16;
    QString m_24;
    double m_32;
    QString m_40;
    int m_44;
};

struct tagPlayMode;
// result of DMSGiacFunction::ComputeStat and its two variants
struct tag_StatResult
{
    QString m_0;
    QString m_4;
    QString m_8;
    QString m_12;
    QString m_16;
    QString m_20;
    double m_24;
    double m_32[1000];
};

#endif
