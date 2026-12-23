#ifndef DMSLINELABEL1L_H
#define DMSLINELABEL1L_H

#include "dmslinelabelbase.h"

class QCanvas;
class QDataStream;

class DMSLineLabel1L : public DMSLineLabelBase
{
public:
    DMSLineLabel1L(QCanvas *);
    virtual ~DMSLineLabel1L();
    virtual void compute();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
};

#endif
