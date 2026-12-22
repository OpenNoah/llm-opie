/*
 * nmmainfunwidget.h: the start screen's menu of four picture buttons,
 * 240 bytes.
 */
#ifndef NMMAINFUNWIDGET_H
#define NMMAINFUNWIDGET_H

#include <qwidget.h>
#include "nmcommondefs.h"

class QPixmap;
class QPainter;

class NMMainfunWidget : public QWidget
{
    Q_OBJECT
public:
    NMMainfunWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMMainfunWidget();
    void setFunction(E_MainfunFlag flag, int index, const QString &text,
                     const char *icon, const char *iconOn);

signals:
    void clicked(int);

protected:
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    int m_ids[4];                       /* +0x9c: set by setFunction, never read */
    QString m_texts[4];                 /* +0xac */
    QPixmap *m_icons[4];                /* +0xbc */
    QPixmap *m_iconsOn[4];              /* +0xcc */
    QSize m_itemSize;                   /* +0xdc: 114 x 25 */
    QPoint m_origin;                    /* +0xe4: (43, 5), item 0's top left */
    int m_pressed;                      /* +0xec: -1 none */
};

#endif
