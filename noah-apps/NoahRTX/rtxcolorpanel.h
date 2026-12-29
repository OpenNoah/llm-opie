// Thirty colours to choose from
#ifndef RTXCOLORPANEL_H
#define RTXCOLORPANEL_H

#include <qimage.h>
#include <qlabel.h>
#include <qlist.h>
#include <qwidget.h>

class RTXColorLabel : public QLabel
{
    Q_OBJECT
public:
    RTXColorLabel(int color, QWidget *parent = 0, const char *name = 0);
    ~RTXColorLabel();

    int color();
    void setColor(int color);
    void setClickable(bool on) { m_clickable = on; }
    void setBasemapNormal(QImage &img);
    void setBasemapClick(QImage &img);
    void setDown(bool on);

signals:
    void clicked();

protected:
    void drawContents(QPainter *p);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QImage *m_normal;
    QImage *m_click;
    bool m_down;
    int m_color;                // 0xrrggbb
    bool m_clickable;
};

class RTXColorPanel : public QWidget
{
    Q_OBJECT
public:
    RTXColorPanel(QWidget *parent = 0, const char *name = 0);
    ~RTXColorPanel();

    RTXColorLabel *current();

signals:
    void color(int color);

protected:
    void resizeEvent(QResizeEvent *e);

private slots:
    void procItemClicked();

private:
    void layout();

    QList<RTXColorLabel> m_items;
    RTXColorLabel *m_current;   // vendor: never set
};

#endif
