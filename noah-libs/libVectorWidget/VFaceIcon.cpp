#include "VFaceIcon.h"

#include <qpixmap.h>
#include <qpainter.h>

class VFaceIconPrivate
{
    public:
    VFaceIconPrivate() : face(0), times(0) {}
    ~VFaceIconPrivate()
    {
        if (face)
            delete face;
        if (times)
            delete times;
        for (int i = 0; i < 10; i++)
            if (digits[i])
                delete digits[i];
    }

    QPixmap *face;
    QPixmap *times;
    QPixmap *digits[10];
};

VFaceIcon::VFaceIcon(QString face, bool green, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), d(0), m_num(0)
{
    d = new VFaceIconPrivate;
    d->face = new QPixmap(face);
    d->times = new QPixmap(QString(green ? "/opt/QtPalmtop/pics/np1000/pocketlistening/pl_exercise_deco_greenx.png" : "/opt/QtPalmtop/pics/np1000/pocketlistening/pl_exercise_deco_redx.png"));
    for (int i = 0; i < 10; i++)
        d->digits[i] = new QPixmap(QString(green ? "/opt/QtPalmtop/pics/np1000/pocketlistening/pl_text_num_g%1.png"
                : "/opt/QtPalmtop/pics/np1000/pocketlistening/pl_text_num_r%1.png").arg(i));
}

void VFaceIcon::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap buf(r.size());
    if (parentWidget())
        buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
    else
        buf.fill(Qt::white);
    QPainter p(&buf);
    p.translate(-r.x(), -r.y());
    int w = d->face->width();
    int total = width();
    if (m_num < 6 && total >= m_num * (w + 8)) {
        for (int i = 0; i < m_num; i++)
            p.drawPixmap(i * (w + 8), 0, *d->face);
    } else {
        p.drawPixmap(0, 0, *d->face);
        p.drawPixmap(w + 8, 0, *d->times);
        QString s = QString("%1").arg(m_num);
        for (int i = 0; i < s.length(); i++) {
            int n = s.at(i).latin1() - '0';
            p.drawPixmap(w + d->times->width() + 16 + i * (d->digits[n]->width() + 2), 0, *d->digits[n]);
        }
    }
    p.end();
    bitBlt(this, r.x(), r.y(), &buf);
}

VFaceIcon::VFaceIcon(QString face, QString times, QString digits, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), d(0), m_num(0)
{
    d = new VFaceIconPrivate;
    d->face = new QPixmap(face);
    d->times = new QPixmap(times);
    for (int i = 0; i < 10; i++)
        d->digits[i] = new QPixmap(digits.arg(i));
}

VFaceIcon::~VFaceIcon()
{
    delete d;
}

void VFaceIcon::setNum(int num)
{
    if (m_num != num) {
        m_num = num;
        update();
    }
}

int VFaceIcon::getNum()
{
    return m_num;
}
