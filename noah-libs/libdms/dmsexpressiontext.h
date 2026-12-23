#ifndef DMSEXPRESSIONTEXT_H
#define DMSEXPRESSIONTEXT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qcanvas.h>
#include <qstring.h>

class DMSBaseAttribute;
class QPainter;

class DMSExpressionText : public QCanvasText
{
public:
    DMSExpressionText(QCanvas *);
    virtual ~DMSExpressionText();
    virtual int rtti() const { return 2819; }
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
