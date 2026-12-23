#ifndef DMSIMAGEDATA_H
#define DMSIMAGEDATA_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include <qlist.h>
#include <qobject.h>

class QCanvas;

class DMSImageData : public QObject
{
public:
    DMSImageData(QCanvas *, int);
    virtual ~DMSImageData();
    void DrawImage();
    void drawLine(int, int);

public:
    QList<tag_CDMSPOINT>    m_36;
    QCanvas *               m_68;
    DMSImageData *          m_72;
    int                     m_76;
};

#endif
