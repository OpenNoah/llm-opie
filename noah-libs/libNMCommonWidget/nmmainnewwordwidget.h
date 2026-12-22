/*
 * nmmainnewwordwidget.h: a title and two text items on a background
 * picture (the new-word start screen), 188 bytes.
 */
#ifndef NMMAINNEWWORDWIDGET_H
#define NMMAINNEWWORDWIDGET_H

#include <qwidget.h>
#include "nmcommondefs.h"

class QPainter;

class NMMainNewwordWidget : public QWidget
{
    Q_OBJECT
public:
    NMMainNewwordWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMMainNewwordWidget();
    void setTitle(const QString &title);
    void setFunction(E_MainNewwordFlag flag, int id, const QString &text);

signals:
    void clicked(int id);

protected:
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    int m_ids[2];                       /* +0x9c: emitted by clicked */
    QString m_texts[2];                 /* +0xa4 */
    QSize m_itemSize;                   /* +0xac: 96 x 24 */
    QPoint m_origin;                    /* +0xb4: (24, 96), item 0's text baseline */
};

#endif
