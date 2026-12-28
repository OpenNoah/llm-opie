// The calls that draw a formula into a document (libAskEdit.so).
#include "extaskedit.h"
#include "bbox.h"
#include "inputhandle.h"
#include "mathmlimagecreator.h"

#include <qregexp.h>

#include <stddef.h>

void DMSFreeAskEditInfo(DMSAskEditInfo *info)
{
    if (info->handle > 0) {
        delete (InputHandle *)info->handle;
        info->handle = 0;
    }
}

void DMSDrawShap(QPainter &p, DMSAskEditInfo *info)
{
    if (!info->handle)
        return;
    ((InputHandle *)info->handle)->getRoot()->paint(p);
}

void DMSDrawShapEx(QPainter &p, DMSAskEditInfo *info, const QColor &color)
{
    if (!info->handle)
        return;
    ((InputHandle *)info->handle)->getRoot()->paint(p, color);
}

// RE: vendor: the freed handle stays in "old"; the caller has to take the result instead.
DMSAskEditInfo DMSGetAskEditInfo(DMSAskEditInfo *old, QString &mathml)
{
    if (old->handle > 0) {
        ((InputHandle *)old->handle)->~InputHandle();
        operator delete((void *)old->handle);
#ifndef __mips__
        old->handle = 0;
#endif
    }
    DMSAskEditInfo info = { 0, 0, 0 };
    if (!mathml.isNull())
        mathml = MathMLImageCreator::replace(mathml);
    if (mathml.isNull() || mathml.find(QRegExp("<math><mrow>.*</mrow></math>")) == -1)
        return info;
    InputHandle *handle = new InputHandle;
    handle->setScale(2);
    handle->allotMathML_to_child(mathml);
    if (handle->getRoot()) {
        int width = handle->getRoot()->getWidth() + 4;
        int height = handle->getRoot()->getHeight() + 4;
        info.handle = (ptrdiff_t)handle;
        info.width = width;
        info.height = height;
    }
    return info;
}
