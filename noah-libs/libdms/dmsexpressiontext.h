#ifndef DMSEXPRESSIONTEXT_H
#define DMSEXPRESSIONTEXT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qstring.h>
#include <string.h>

class DMSBaseAttribute;
class QPainter;

class DMSExpressionText : public QCanvasText
{
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    DMSExpressionText(QCanvas *);
    virtual ~DMSExpressionText();
    virtual int rtti() const;
    virtual void draw(QPainter &);
    void setText(QString &);
    void movePos();
    void move(int, int);
    DMSBaseAttribute *getItem();
    void setItem(DMSBaseAttribute *);
    void ModPos(int, int);

public:
    int                     m_80;
    int                     m_84;
    DMSBaseAttribute *      m_88;
    QString                 m_92;
};

#endif
