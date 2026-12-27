// MLEARNItembtn (see mlearnitembtn.h).

#include <qpainter.h>
#include "mlearnitembtn.h"

MLEARNItembtn::MLEARNItembtn(const QString &text, int id, const QString &path, const QString &normal,
                             const QString &active, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    init_param(text, id, parent);
    setPixmapPath(path, normal, active);
}

void MLEARNItembtn::init_param(const QString &text, int id, QWidget *parent)
{
    d = new MLEARNItembtnData;
    d->visible = TRUE;
    d->highlight = QPixmap(QString("/opt/QtPalmtop/pics/np1000/MultiLearning/subject_highlight.png"));
    d->parent = parent;
    d->active = FALSE;
    d->enabled = TRUE;
    d->pressed = FALSE;
    d->text = text;
    setFixedWidth(78);
    setFixedHeight(63);
    d->id = id;
}

MLEARNItembtn::~MLEARNItembtn()
{
    delete d;
}

void MLEARNItembtn::setPixmapPath(const QString &path, const QString &normal, const QString &active)
{
    d->normalPic.load(path + normal);
    d->activePic.load(path + active);
    update();
}

void MLEARNItembtn::setPixmapData(const QPixmap &normal, const QPixmap &active)
{
    d->activePic = active;
    d->normalPic = normal;
    update();
}

QString MLEARNItembtn::text()
{
    return d->text;
}

void MLEARNItembtn::setActivePixmapFile(const QString &file)
{
    d->activePic.load(file);
    update();
}

void MLEARNItembtn::setNormalPixmapFile(const QString &file)
{
    d->normalPic.load(file);
    update();
}

void MLEARNItembtn::setActivePixmap(const QPixmap &pixmap)
{
    d->activePic = pixmap;
    update();
}

void MLEARNItembtn::setNormalPixmap(const QPixmap &pixmap)
{
    d->normalPic = pixmap;
    update();
}

void MLEARNItembtn::setActive(bool active)
{
    d->active = active;
    update();
}

void MLEARNItembtn::setVisible(bool visible)
{
    d->visible = visible;
    update();
}

MLEARNItembtn::MLEARNItembtn(const QString &text, int id, const QPixmap &normal, const QPixmap &active,
                             QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    init_param(text, id, parent);
    setPixmapData(normal, active);
}

void MLEARNItembtn::mousePressEvent(QMouseEvent *e)
{
    d->pressed = TRUE;
    QWidget::mousePressEvent(e);
}

void MLEARNItembtn::mouseReleaseEvent(QMouseEvent *e)
{
    if (d->pressed) {
        emit clicked(d->id);
        d->pressed = FALSE;
    }
    QWidget::mouseReleaseEvent(e);
}

void MLEARNItembtn::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    if (d->visible) {
        if (d->active)
            p.drawPixmap(0, 0, d->activePic);
        else
            p.drawPixmap(0, 0, d->normalPic);
    }
    p.end();
}

bool MLEARNItembtn::isVisible()
{
    return d->visible;
}
