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
    double z;       // always 0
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
    tag_TableSelected()
    {
        leftCol = -1;
        topRow = -1;
        rightCol = -1;
        bottomRow = -1;
    }

    int leftCol;
    int topRow;
    int rightCol;
    int bottomRow;
    QList<tag_tableList> columns;
};

struct tag_StatPalette
{
    tag_StatPalette()
    {
        m_0 = 0;
        m_4 = 0;
        m_32 = 10.0;
        m_40 = 10.0;
        m_8 = -1;
        m_24 = 0.0;
        m_12 = 0;
        m_16 = 0;
        m_48 = "x";
        m_52 = "y";
        m_56 = "";
        m_64 = 0.0;
        m_72 = 0.0;
        m_80 = 0.0;
        m_88 = 0.0;
        m_96 = 0.0;
    }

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

// what one of the dialogs for statistics shows (name ours)
struct tag_StatShow
{
    tag_StatShow()
    {
        m_0 = -1;
        m_4 = -1;
        m_8 = -1;
        m_12 = -1;
        m_16 = "";
        m_20 = "";
        m_24 = -1;
        m_28 = -1;
        m_32 = -1;
        m_36 = -1;
        m_40 = "";
        m_48 = 0;
    }

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    QString m_16;
    QString m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    QString m_40;
    QString m_44;
    int m_48;
};

struct tag_ComputeRect
{
    tag_ComputeRect() { m_0 = -1; m_4 = -1; m_1 = true; m_8 = -1; }

    signed char m_0;
    bool m_1;
    int m_4;
    int m_8;
};

struct SortStruct
{
    SortStruct();
    SortStruct(const SortStruct &);
    SortStruct &operator=(const SortStruct &);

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

// voice settings of DMSLoadLib::dmsTTS_PlaySoundAdd, from /Settting/tts.conf
struct tagPlayMode
{
    int volume;
    int speed;
    int tone;
    int language;
    int role;
};

// result of DMSGiacFunction::ComputeStat and its two variants
struct tag_StatResult
{
    tag_StatResult()
    {
        m_0 = "";
        m_4 = "";
        m_8 = "";
        m_12 = "";
        m_16 = "";
        m_20 = "";
        m_24 = 0.0;
#ifndef __mips__
        for (int i = 0; i < 1000; i++)      // vendor: unset without a result
            m_32[i] = 0;
#endif
    }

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
