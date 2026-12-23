#ifndef DMSTYPES_H
#define DMSTYPES_H

#include <qlist.h>
#include <qstring.h>
#include <qstringlist.h>

/* Plain structs shared by the units of libdms. The struct names are the vendor's (from its
 * symbols), the member names are ours. */

class QDataStream;
class DMSBaseAttribute;

struct tag_CDMSPOINT
{
    double x;
    double y;
};

struct tag_doublePoint
{
    double x;
    double y;
};

struct Vector
{
    double x;
    double y;
};

// line through (x1, y1) and (x2, y2); a * x + b * y + c = 0
struct Tag_CDMSLine
{
    double x1;
    double y1;
    double x2;
    double y2;
    double a;
    double b;
    double c;
};

// coefficients of a conic, and its kind as found by DMSClassifyConic()
struct tag_CDMSCONIC
{
    double coef[6];
    double m_48;
    double m_56;
    int type;
};

struct tag_CDMSAngle
{
    double m_0[21];
};

struct PointeAttribute
{
    bool m_0;
    int m_4;
};

struct SearchValue
{
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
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
    int m_0;
    int m_4;
    int m_8;
    int m_12;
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
struct tag_StatResult;

#endif
