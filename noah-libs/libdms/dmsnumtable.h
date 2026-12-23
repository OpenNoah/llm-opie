#ifndef DMSNUMTABLE_H
#define DMSNUMTABLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "myqtable.h"
#include <qrect.h>
#include <qstring.h>

class QWidget;

class DMSNumTable : public MyQTable
{
public:
    DMSNumTable(QWidget *parent = 0, const char *name = 0);
    DMSNumTable(int, int, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSNumTable();
    virtual QWidget *createEditor(int, int, bool) const;
    virtual void adjustColumn(int);
    virtual QRect cellGeometry(int, int) const;
    virtual void endEdit(int, int, bool, bool);
    virtual QWidget *beginEdit(int, int, bool);
    virtual void setText(int, int, const QString &);
    void adjustRow();
    void setComputeType(int, int, tag_ComputeRect);
    void clearRowsCompute();
    void clearColsCompute();
    void cleanRow(int);
    void cleanCol(int);
    void clearComputeType(int, int);

public:
    bool                    m_336;    // only written
};

#endif
