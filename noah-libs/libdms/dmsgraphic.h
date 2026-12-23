#ifndef DMSGRAPHIC_H
#define DMSGRAPHIC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include <qcolor.h>
#include <qlist.h>
#include <qobject.h>
#include <qstring.h>

class DMSGraphicWidget;
class DMSStatTable;
class QPainter;

class DMSGraphic : public QObject
{
    Q_OBJECT
public:
    DMSGraphic();
    virtual ~DMSGraphic();
    void bigValue(double *, int *, int *, double);
    QString NumberCut(double);
    void HookData(int, int, int, int);
    void TeamData(double *, int, int, double, double, int);
    void setData(double *, int, int);
    double getUnit(double, double, int, int &);
    void EnableData();
    double getABSSum(int, int);
    int getMin(int, int);
    int getMax(int, int);

public slots:
    void RePaint();
    void OnDataChange(int);

public:
    int                     m_36;    // not seen in use
    double                  m_40;
    double                  m_48;
    int                     m_56;
    int                     m_60;
    bool                    m_64;
    bool                    m_65;
    int                     m_68;
    QList<QString>          m_72;
    DMSStatTable *          m_104;
    DMSGraphicWidget *      m_108;
    int                     m_112;
    int                     m_116;
    int                     m_120;
    int                     m_124;
    QList<tag_tableList>    m_128;
    bool                    m_160;    // only written
    QPainter *              m_164;
    QList<QColor>           m_168;
    int                     m_200;
    int                     m_204;
    int                     m_208;
    int                     m_212;
    int                     m_216;
    int                     m_220;
    int                     m_224;
    int                     m_228;
    QString                 m_232;
    int                     m_236;
};

#endif
