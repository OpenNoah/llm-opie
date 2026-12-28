// One electron: a dot, a cross or nothing (libAskEdit.so).
#ifndef ELECTRONBOX_H
#define ELECTRONBOX_H

#include "bbox.h"

class ElectronBox : public BBox
{
public:
    ElectronBox(InputHandle *handle);
    bool isElectronBox();
    void click();
    void setStatus(long n);
    QString getMathML();
    void setStatus(const QString &s);
    void paint(QPainter &p);

private:
    long status;             // 144
};

#endif
