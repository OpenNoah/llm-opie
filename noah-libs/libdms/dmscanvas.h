#ifndef DMSCANVAS_H
#define DMSCANVAS_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qcanvas.h>
#include <qlist.h>
#include <qpixmap.h>

class DMSBaseAttribute;
class QObject;
class QPainter;
class QScrollView;

class DMSCanvas : public QCanvas
{
    Q_OBJECT
public:
    DMSCanvas(QPixmap, int, int, int, int);
    DMSCanvas(QObject *parent = 0, const char *name = 0);
    DMSCanvas(int, int);
    virtual ~DMSCanvas();

public slots:
    virtual void update();

public:
    void UpdatePixmap();
    void AddUpdateItem(const DMSBaseAttribute *);
    int InList(const DMSBaseAttribute *);
    void RemoveUpdateItem(const DMSBaseAttribute *);
    void CreatePixmap();
    void setSize(int, int);
    QPainter *getDMSPainter();
    QPixmap *getDMSPixmap();

public:
    QList<DMSBaseAttribute> m_132;
    QPixmap *               m_164;
    QPainter *              m_168;
    int                     m_172;
    int                     m_176;
    QScrollView *           m_180;
};

#endif
