#ifndef DMSLINELABEL_H
#define DMSLINELABEL_H

#include "dmslinelabelbase.h"

class QCanvas;
class QDataStream;

class DMSLineLabel : public DMSLineLabelBase
{
public:
    DMSLineLabel(QCanvas *);
    virtual ~DMSLineLabel();
    virtual void compute();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
};

#endif
