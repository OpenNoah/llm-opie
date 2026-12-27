// EZItembtn: one category button of the bar at the top.

#ifndef EZITEMBTN_H
#define EZITEMBTN_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>

struct EZItembtnData {
    QPixmap activePic;
    QPixmap normalPic;
    QWidget *parent;
    bool active;
    bool pressed;
    QString text;
    int id;
};

class EZItembtn : public QWidget
{
    Q_OBJECT
public:
    EZItembtn(const QString &text, int id, const QString &path, const QString &normal,
              const QString &active, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    EZItembtn(const QString &text, int id, const QPixmap &normal, const QPixmap &active,
              QWidget *parent = 0, const char *name = 0, WFlags f = 0);          // not used
    ~EZItembtn();
    void setPixmapPath(const QString &path, const QString &normal, const QString &active);
    void init_param(const QString &text, int id, QWidget *parent);
    QString text();
    // not used
    void setActivePixmapFile(const QString &file);
    void setNormalPixmapFile(const QString &file);
    void setActivePixmap(const QPixmap &pixmap);
    void setNormalPixmap(const QPixmap &pixmap);
    void setPixmapData(const QPixmap &normal, const QPixmap &active);
    void setActive(bool active);

signals:
    void clicked(int id);

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);

private:
    EZItembtnData *d;
};

#endif
