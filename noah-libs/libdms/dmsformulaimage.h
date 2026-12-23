#ifndef DMSFORMULAIMAGE_H
#define DMSFORMULAIMAGE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qcanvas.h>
#include <qstring.h>

class DMSBaseAttribute;
class QImage;
class QPainter;

class DMSFormulaImage : public QCanvasRectangle
{
public:
    DMSFormulaImage(QCanvas *);
    virtual ~DMSFormulaImage();
    virtual void drawShape(QPainter &);
    virtual int rtti() const;
    void setFormulaString(const QString &);
    void setItem(DMSBaseAttribute *);
    void movePos();
    void move(int, int);
    DMSBaseAttribute *getItem();
    void ModPos(int, int);

public:
    QString                 m_60;
    int                     m_64;
    int                     m_68;
    DMSBaseAttribute *      m_72;
    QImage *                m_76;
    int                     m_80;
    int                     m_84;    // not seen in use
};

#endif
