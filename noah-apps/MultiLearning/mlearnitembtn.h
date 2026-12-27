// MLEARNItembtn: one subject button of the start window.

#ifndef MLEARNITEMBTN_H
#define MLEARNITEMBTN_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>

struct MLEARNItembtnData {
    QPixmap activePic;
    QPixmap normalPic;
    QPixmap highlight;              // RE: loaded, never drawn
    QWidget *parent;
    bool visible;
    bool active;
    bool enabled;                   // RE: set, never read
    bool pressed;
    QString text;
    int id;
};

class MLEARNItembtn : public QWidget
{
    Q_OBJECT
public:
    MLEARNItembtn(const QString &text, int id, const QString &path, const QString &normal,
                  const QString &active, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    MLEARNItembtn(const QString &text, int id, const QPixmap &normal, const QPixmap &active,
                  QWidget *parent = 0, const char *name = 0, WFlags f = 0);          // not used
    ~MLEARNItembtn();
    QString text();
    void setVisible(bool visible);
    bool isVisible();
    void setPixmapPath(const QString &path, const QString &normal, const QString &active);
    void init_param(const QString &text, int id, QWidget *parent);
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
    MLEARNItembtnData *d;
};

#endif
