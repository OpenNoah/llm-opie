#ifndef MOVEIMAGE_H
#define MOVEIMAGE_H

#include <qpixmap.h>
#include <qwidget.h>

/* A picture that is moved with the pen if it is larger than the window */
class MoveImage : public QWidget
{
    Q_OBJECT
public:
    MoveImage(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MoveImage();

    void setPixmap(const QPixmap &pm);

signals:
    void DoubleClicked();

protected:
    void paintEvent(QPaintEvent *);
#ifdef NOAH_HOST_PORT
    void resizeEvent(QResizeEvent *);
#endif
    void mousePressEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void mouseDoubleClickEvent(QMouseEvent *);

private:
    void movePixmap(QPoint &to);

    QPixmap pixmap;
    QPoint *press;
    QPoint *pos;
};

#endif
