// The base of all symbols that have a picture or boxes of their own (libAskEdit.so).
#ifndef SYMBOLBOX_H
#define SYMBOLBOX_H

#include "bbox.h"

#include <qpixmap.h>

class SymbolBox : public BBox
{
public:
    SymbolBox(InputHandle *handle);

    void paint(QPainter &p);
    void resize();
    QString getMathML();
    void allotMathML_to_children(QDomNode node);

    virtual void addBox();
    virtual void setSpace();
    virtual void allotMathML_to_child(MathMLParseTemplet templet, QDomNode node, int depth);

    QPixmap loadPixmap(const QString &name, bool selected);
    void drawSelectionPixmap(QPainter &p, const QString &name);
    void drawNormalPixmap(QPainter &p, const QString &name);
};

#endif
